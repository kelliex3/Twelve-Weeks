// Speech to text for the social editor, in a worker so the page stays responsive.
//
// Game clips are loud (gunfire, music) and Whisper's word timing breaks on them: the text comes out right but every word lands
// on one spot. So: a speech detector (Silero VAD) first finds where someone is actually talking, then Whisper reads each of
// those pieces on its own. On a short clean piece its word times are exact. If a piece still comes back without usable times,
// its words are spread over the talking parts of that piece only, so a word is never more than a piece away from its spot.
//
// Whisper base (multilingual) through transformers.js: WebGPU when the browser has it, else WebAssembly. Models (~100 MB)
// download once and are cached by the browser.
import { pipeline, env } from 'https://cdn.jsdelivr.net/npm/@huggingface/transformers@3.0.2';
import * as ort from 'https://cdn.jsdelivr.net/npm/onnxruntime-web@1.19.2/dist/ort.wasm.min.mjs';

env.allowLocalModels = false;
ort.env.wasm.wasmPaths = 'https://cdn.jsdelivr.net/npm/onnxruntime-web@1.19.2/dist/';
const MODEL = 'onnx-community/whisper-base_timestamped';
const VAD_MODEL = 'https://cdn.jsdelivr.net/npm/@ricky0123/vad-web@0.0.22/dist/silero_vad_v5.onnx';
const SR = 16000, HOP = 512, FR = HOP / SR; // VAD frame = 32 ms
let asr = null, vad = null, device = 'wasm';

async function load() {
  if (asr) return asr;
  let f16 = false;
  try {
    const ad = navigator.gpu && (await navigator.gpu.requestAdapter());
    if (ad) { device = 'webgpu'; f16 = ad.features.has('shader-f16'); }
  } catch (e) { device = 'wasm'; }
  const opts = {
    device,
    // the 4-bit decoder mishears more; half precision where the card has it
    dtype: device === 'webgpu' ? { encoder_model: 'fp32', decoder_model_merged: f16 ? 'fp16' : 'q4' } : { encoder_model: 'q8', decoder_model_merged: 'q8' },
    progress_callback: (p) => { if (p.status === 'progress' && p.total) self.postMessage({ type: 'progress', file: p.file, loaded: p.loaded, total: p.total }); },
  };
  try {
    asr = await pipeline('automatic-speech-recognition', MODEL, opts);
  } catch (e) {
    if (device !== 'webgpu') throw e;
    device = 'wasm';
    asr = await pipeline('automatic-speech-recognition', MODEL, { ...opts, device, dtype: { encoder_model: 'q8', decoder_model_merged: 'q8' } });
  }
  vad = await ort.InferenceSession.create(VAD_MODEL);
  self.postMessage({ type: 'ready', device });
  return asr;
}

// speech probability per 32 ms frame
async function speechProb(audio) {
  let state = new ort.Tensor('float32', new Float32Array(256), [2, 1, 128]);
  const sr = new ort.Tensor('int64', BigInt64Array.from([BigInt(SR)]), []);
  const out = new Float32Array(Math.floor(audio.length / HOP));
  for (let i = 0; i < out.length; i++) {
    const r = await vad.run({ input: new ort.Tensor('float32', audio.slice(i * HOP, (i + 1) * HOP), [1, HOP]), state, sr });
    out[i] = r.output.data[0];
    state = r.stateN;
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

self.onmessage = async (e) => {
  const { id, audio, language, task } = e.data;
  try {
    const m = await load();
    self.postMessage({ type: 'working', id });
    const dur = audio.length / SR;
    const prob = await speechProb(audio);
    const list = pieces(prob, dur);
    const base = { language: language === 'auto' ? null : language, task };
    const words = [];
    let exact = 0;
    for (const [a, b] of list) {
      const part = audio.slice(Math.floor(a * SR), Math.ceil(b * SR));
      // translated words do not line up with the sound, so translation always uses the spread
      const out = await m(part, { ...base, return_timestamps: task === 'translate' ? false : 'word' });
      const chunks = clean(out.chunks || []);
      if (task !== 'translate' && sane(chunks, b - a)) {
        exact++;
        for (const c of chunks) words.push({ text: c.text.trim(), t0: a + c.timestamp[0], t1: a + (c.timestamp[1] ?? c.timestamp[0] + 0.3) });
      } else {
        words.push(...spread(stripNotes(out.text || chunks.map((c) => c.text).join(' ')), a, b, prob));
      }
    }
    const timing = !list.length ? 'none' : exact === list.length ? 'exact' : exact ? 'mixed' : 'estimated';
    self.postMessage({ type: 'done', id, words: words.filter((w) => w.text), device, timing });
  } catch (err) {
    self.postMessage({ type: 'error', id, message: String((err && err.message) || err) });
  }
};
