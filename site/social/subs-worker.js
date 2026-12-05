// Speech to text for the social editor, in a worker so the page stays responsive.
//
// Game clips are loud (gunfire, music) and Whisper's word timing breaks on them: the text comes out right but every word lands
// on one spot. So: a speech detector (Silero VAD) first finds where someone is actually talking, the talking pieces are glued
// together without the noise in batches of up to 12 s, and Whisper reads each batch once. On clean speech its word times are
// exact and map straight back to the clip. If a batch still comes back without usable times, its words are spread over the
// talking frames of that batch.
//
// Whisper base (multilingual) through transformers.js, WebAssembly 8-bit. Models (~80 MB) download once and are cached.
import { pipeline, env } from 'https://cdn.jsdelivr.net/npm/@huggingface/transformers@3.0.2';
import * as ort from 'https://cdn.jsdelivr.net/npm/onnxruntime-web@1.19.2/dist/ort.wasm.min.mjs';

env.allowLocalModels = false;
ort.env.wasm.wasmPaths = 'https://cdn.jsdelivr.net/npm/onnxruntime-web@1.19.2/dist/';
const MODEL = 'onnx-community/whisper-base_timestamped';
const VAD_MODEL = 'https://cdn.jsdelivr.net/npm/@ricky0123/vad-web@0.0.22/dist/silero_vad_v5.onnx';
const SR = 16000, HOP = 512, FR = HOP / SR; // VAD frame = 32 ms
let asr = null, vad = null;
const device = 'wasm';

async function load() {
  if (asr) return asr;
  // WebAssembly, 8-bit: on test PCs it read faster than WebGPU (the 30 s encoder pass dominates) and downloads far less
  asr = await pipeline('automatic-speech-recognition', MODEL, {
    device,
    dtype: { encoder_model: 'q8', decoder_model_merged: 'q8' },
    progress_callback: (p) => { if (p.status === 'progress' && p.total) self.postMessage({ type: 'progress', file: p.file, loaded: p.loaded, total: p.total }); },
  });
  vad = await ort.InferenceSession.create(VAD_MODEL);
  self.postMessage({ type: 'ready', device });
  return asr;
}

// Whisper can get stuck repeating one token ("M M M M ..."): keep a word at most 3 times in a row
function unloop(chunks) {
  const out = [];
  let run = 0;
  for (const c of chunks) {
    const w = c.text.trim().toLowerCase().replace(/[^\p{L}\p{N}']/gu, '');
    const prev = out.length ? out[out.length - 1].text.trim().toLowerCase().replace(/[^\p{L}\p{N}']/gu, '') : null;
    run = w && w === prev ? run + 1 : 0;
    if (run < 3) out.push(c);
  }
  return out;
}

// speech probability per 32 ms frame
async function speechProb(audio, id) {
  let state = new ort.Tensor('float32', new Float32Array(256), [2, 1, 128]);
  const sr = new ort.Tensor('int64', BigInt64Array.from([BigInt(SR)]), []);
  const out = new Float32Array(Math.floor(audio.length / HOP));
  for (let i = 0; i < out.length; i++) {
    const r = await vad.run({ input: new ort.Tensor('float32', audio.slice(i * HOP, (i + 1) * HOP), [1, HOP]), state, sr });
    out[i] = r.output.data[0];
    state = r.stateN;
    if (i % 300 === 0) self.postMessage({ type: 'step', id, text: `Finding speech ${Math.round(100 * i / out.length)}%` });
  }
  return out;
}

// talking pieces [a, b] in seconds: start over 0.5, end under 0.35, short gaps joined, a little room on both sides
function pieces(prob, dur) {
  const raw = [];
  let on = -1, low = 0;
  for (let i = 0; i < prob.length; i++) {
    if (on < 0) { if (prob[i] > 0.5) { on = i; low = 0; } continue; }
    if (prob[i] < 0.35) { if (++low > 8) { raw.push([on, i - low + 1]); on = -1; } } else low = 0;
  }
  if (on >= 0) raw.push([on, prob.length]);
  const joined = [];
  for (const [a, b] of raw.map(([a, b]) => [a * FR, b * FR]).filter(([a, b]) => b - a >= 0.2)) {
    const last = joined[joined.length - 1];
    if (last && a - last[1] < 0.6 && b - last[0] < 25) last[1] = b; else joined.push([a, b]);
  }
  return joined.map(([a, b]) => [Math.max(0, a - 0.3), Math.min(dur, b + 0.3)]);
}

// drop sound descriptions the model writes for non-speech: [Music], (laughs), *gunshots*
function clean(chunks) {
  const out = [];
  let inside = false;
  for (const c of chunks) {
    const t = c.text.trim();
    const opens = /^[[(*]/.test(t), closes = /[\])*][.,!?]*$/.test(t);
    if (inside) { inside = !closes; continue; }
    if (opens) { inside = !(closes && t.length > 1); continue; }
    out.push(c);
  }
  return out;
}
const stripNotes = (s) => s.replace(/\[[^\]]*\]|\([^)]*\)|\*[^*]*\*/g, ' ');

// usable = inside the piece, not all on one spot, mostly in order
function sane(chunks, dur) {
  if (!chunks.length) return false;
  const ts = chunks.map((c) => c.timestamp[0]);
  if (ts.some((x) => x == null || x < -0.3 || x > dur + 0.3)) return false;
  if (chunks.length > 2 && new Set(ts.map((x) => x.toFixed(2))).size < Math.ceil(chunks.length / 2)) return false;
  let back = 0;
  for (let i = 1; i < ts.length; i++) if (ts[i] < ts[i - 1] - 0.05) back++;
  return back <= chunks.length / 5;
}

// Across a glued gap Whisper sometimes pins the first words of a piece to the end of the one before ("oh my" 10 s early).
// A word that sits on no speech, with a long jump to the next word, belongs right before that next word: move it there.
function slid(words, prob) {
  const talk = (a, b) => { for (let i = Math.floor(a / FR); i <= Math.min(prob.length - 1, Math.ceil(b / FR)); i++) if (prob[i] > 0.4) return true; return false; };
  for (let i = words.length - 2; i >= 0; i--) {
    const w = words[i], nx = words[i + 1];
    if (nx.t0 - w.t1 > 1.2 && !talk(w.t0, w.t1)) {
      const d = Math.min(0.4, Math.max(0.12, w.t1 - w.t0));
      w.t1 = nx.t0; w.t0 = nx.t0 - d;
    }
  }
}

// words spread over the talking frames between a and b (seconds), by length
function spread(text, a, b, prob) {
  const ws = text.trim().split(/\s+/).filter(Boolean);
  if (!ws.length) return [];
  let fr = [];
  for (let i = Math.floor(a / FR); i < Math.min(prob.length, Math.ceil(b / FR)); i++) if (prob[i] > 0.4) fr.push(i);
  if (fr.length < ws.length) { fr = []; for (let i = Math.floor(a / FR); i < Math.ceil(b / FR); i++) fr.push(i); }
  const total = ws.reduce((n, w) => n + w.length + 1, 0);
  let acc = 0;
  return ws.map((w) => {
    const i0 = fr[Math.min(fr.length - 1, Math.floor(fr.length * acc / total))];
    acc += w.length + 1;
    const i1 = fr[Math.min(fr.length - 1, Math.max(0, Math.ceil(fr.length * acc / total) - 1))];
    return { text: w, t0: i0 * FR, t1: Math.max(i0 + 4, i1 + 1) * FR };
  });
}

// one job at a time: the speech model sessions cannot run two at once ("Session already started"), so later jobs wait their turn
let queue = Promise.resolve();
self.onmessage = (e) => { queue = queue.then(() => job(e)); };
async function job(e) {
  const { id, audio, language, task } = e.data;
  try {
    const m = await load();
    self.postMessage({ type: 'working', id });
    const dur = audio.length / SR;
    const prob = await speechProb(audio, id);
    const list = pieces(prob, dur);
    const base = { language: language === 'auto' ? null : language, task };
    // Whisper always works on a 30 s window, so one call per piece is slow. Glue the talking pieces (noise cut out, a short
    // silence between them) into batches of up to 12 s (longer ones drift), read each batch once and map the times back to the clip.
    const GAP = Math.round(0.25 * SR), groups = [];
    for (const [a, b] of list) {
      const len = Math.ceil(b * SR) - Math.floor(a * SR);
      let g = groups[groups.length - 1];
      if (!g || g.len + GAP + len > 12 * SR) { g = { parts: [], len: 0 }; groups.push(g); }
      if (g.parts.length) g.len += GAP;
      g.parts.push({ a, b, at: g.len, len });
      g.len += len;
    }
    const words = [];
    let exact = 0;
    for (const [n, g] of groups.entries()) {
      self.postMessage({ type: 'step', id, text: `Reading speech ${n + 1} / ${groups.length}` });
      const buf = new Float32Array(g.len);
      for (const p of g.parts) buf.set(audio.subarray(Math.floor(p.a * SR), Math.floor(p.a * SR) + p.len), p.at);
      // batch time -> clip time: inside a piece keep the offset, in a gap snap to the nearest piece edge
      const back = (t) => {
        const x = t * SR;
        for (let i = 0; i < g.parts.length; i++) {
          const p = g.parts[i], next = g.parts[i + 1];
          if (x < p.at) return p.a; // before the first piece
          if (x <= p.at + p.len) return p.a + (x - p.at) / SR;
          if (next && x < next.at) return x - (p.at + p.len) < next.at - x ? p.b : next.a; // in a gap: the nearer edge
        }
        const p = g.parts[g.parts.length - 1];
        return p.b;
      };
      // translated words do not line up with the sound, so translation always uses the spread
      // token cap from the amount of speech (fast talkers ~4 tokens/s): a model stuck repeating stops early, unloop() trims the rest
      const out = await m(buf, { ...base, return_timestamps: task === 'translate' ? false : 'word',
        max_new_tokens: Math.min(440, Math.ceil(6 * g.len / SR) + 12) });
      const chunks = unloop(clean(out.chunks || []));
      if (task !== 'translate' && sane(chunks, g.len / SR)) {
        exact++;
        for (const c of chunks) {
          const t0 = back(c.timestamp[0]);
          words.push({ text: c.text.trim(), t0, t1: Math.max(t0 + 0.08, back(c.timestamp[1] ?? c.timestamp[0] + 0.3)) });
        }
      } else {
        const text = unloop(stripNotes(out.text || chunks.map((c) => c.text).join(' ')).split(/\s+/).map((t) => ({ text: t }))).map((c) => c.text).join(' ');
        words.push(...spread(text, g.parts[0].a, g.parts[g.parts.length - 1].b, prob));
      }
    }
    slid(words, prob);
    const timing = !groups.length ? 'none' : exact === groups.length ? 'exact' : exact ? 'mixed' : 'estimated';
    self.postMessage({ type: 'done', id, words: words.filter((w) => w.text), device, timing });
  } catch (err) {
    self.postMessage({ type: 'error', id, message: String((err && err.message) || err) });
  }
}
