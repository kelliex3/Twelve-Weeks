// Twelve Weeks social editor: the timeline plan (what plays when) and the audio mix. Pure functions of the editor state, used by the
// preview and the export alike.
import { END_FADE } from './compose.js'; // the end card starts fading in this long before the last clip ends

export const SR = 48000;
export const END_LEN = 2.6;

const beatsOf = (track, offset) => (track && track.beats && track.beats.length ? track.beats.map((b) => b - offset).filter((b) => b > 0.05) : []);

function snap(t, beats, minT) {
  if (!beats.length) return t;
  let best = t, d = 1e9;
  for (const b of beats) {
    if (b < minT) continue;
    const e = Math.abs(b - t);
    if (e < d) { d = e; best = b; }
    if (b > t + 2) break;
  }
  return best;
}

// One plan: segs = [{kind: 'clip'|'title'|'card'|'end', t0, t1, clip, src0, flash, text, count}], T = total length (s).
export function buildPlan(st, track) {
  const segs = [];
  const clips = st.clips.filter((c) => c.ready);
  const beats = st.beatSync ? beatsOf(track, st.musicOffset) : [];
  let t = 0;
  if (st.template === 'notes') {
    const lines = st.notes.split('\n').map((s) => s.trim().replace(/^[-*•]\s*/, '')).filter(Boolean).slice(0, 12);
    const bg = clips[0] || null;
    const t1 = snap(2.4, beats, 1.6);
    segs.push({ kind: 'title', t0: 0, t1, clip: bg, src0: bg ? bg.in : 0, text: st.notesTitle || 'UPDATE' });
    t = t1;
    lines.forEach((ln, i) => {
      const want = t + Math.min(4.2, 1.5 + ln.length * 0.05);
      const e = snap(want, beats, t + 1.2);
      segs.push({ kind: 'card', t0: t, t1: e, clip: bg, src0: bg ? bg.in : 0, text: ln, count: String(i + 1).padStart(2, '0') + ' / ' + String(lines.length).padStart(2, '0') });
      t = e;
    });
  } else {
    const use = st.template === 'clip' ? clips.slice(0, 1) : clips;
    use.forEach((c, i) => {
      const len = Math.max(0.2, c.out - c.in);
      let e = t + len;
      if (st.template === 'montage' && beats.length) e = Math.min(t + len, snap(e, beats, t + 0.5));
      segs.push({ kind: 'clip', t0: t, t1: e, clip: c, src0: c.in, flash: st.template === 'montage' && i > 0 });
      t = e;
    });
  }
  if (st.endCard && segs.length) {
    segs.push({ kind: 'end', t0: t, t1: t + END_LEN });
    t += END_LEN;
  }
  return { segs, T: t, endAt: st.endCard && segs.length ? t - END_LEN : t };
}

export function segAt(plan, t) {
  for (const s of plan.segs) if (t >= s.t0 && t < s.t1) return s;
  return plan.segs[plan.segs.length - 1] || null;
}

// Source time of a clip segment at output time t (cards loop their background clip).
export function srcTime(seg, t) {
  const c = seg.clip;
  if (!c) return 0;
  if (seg.kind === 'clip') return seg.src0 + (t - seg.t0);
  const len = Math.max(0.5, c.out - c.in);
  return c.in + ((t % len) + len) % len;
}

// Subtitle words (source time, per clip) -> output time, only inside the played part of each clip segment.
export function planWords(plan) {
  const out = [];
  for (const s of plan.segs) {
    if (s.kind !== 'clip' || !s.clip.words) continue;
    const a = s.src0, b = s.src0 + (s.t1 - s.t0);
    const off = s.t0 - a; // source time + off = output time
    for (const w of s.clip.words) {
      if (w.t1 <= a || w.t0 >= b || !w.text.trim()) continue;
      // ref = the clip's own word, so the caption editor can change it; br / gs / ge = hand-made group break, show start, show end
      out.push({ text: w.text.trim(), t0: Math.max(w.t0, a) + off, t1: Math.min(w.t1, b) + off, ref: w, off,
        br: w.br, gs: w.gs == null ? null : w.gs + off, ge: w.ge == null ? null : w.ge + off });
    }
  }
  return out;
}

export async function decodeAudio(arrayBuffer) {
  const ac = new OfflineAudioContext(2, SR, SR);
  try {
    return await ac.decodeAudioData(arrayBuffer.slice(0));
  } catch (e) {
    return null; // clip without sound
  }
}

// Loudness of the clips over output time (50 ms steps), 0..1 after normalising to the loud part: drives the music ducking.
function clipEnvelope(plan, step) {
  const n = Math.ceil(plan.T / step) + 1;
  const env = new Float32Array(n);
  for (let i = 0; i < n; i++) {
    const t = i * step;
    const s = segAt(plan, t);
    if (!s || s.kind !== 'clip' || !s.clip.audio || t >= s.t1) continue;
    const buf = s.clip.audio, sr = buf.sampleRate;
    const st = Math.floor(srcTime(s, t) * sr), len = Math.floor(step * sr);
    let sum = 0, cnt = 0;
    for (let c = 0; c < Math.min(2, buf.numberOfChannels); c++) {
      const d = buf.getChannelData(c);
      for (let k = st; k < Math.min(d.length, st + len); k += 4) { sum += d[k] * d[k]; cnt++; }
    }
    env[i] = cnt ? Math.sqrt(sum / cnt) : 0;
  }
  const sorted = Array.from(env).filter((x) => x > 0.002).sort((a, b) => a - b);
  const ref = sorted.length ? sorted[Math.floor(sorted.length * 0.85)] : 1;
  let y = 0;
  for (let i = 0; i < n; i++) {
    const x = Math.min(1, env[i] / (ref || 1));
    y = x > y ? y + (x - y) * 0.6 : y + (x - y) * 0.08; // fast attack, slow release
    env[i] = y;
  }
  return env;
}

// The whole soundtrack as one buffer: clip sound + music bed (ducked under the clip). The music plays on under the end card
// and fades out with it; the last clip's sound fades out while the end card fades in.
export async function mixAudio(st, plan, music) {
  const len = Math.max(1, Math.ceil(plan.T * SR));
  const ac = new OfflineAudioContext(2, len, SR);
  const master = ac.createGain();
  master.connect(ac.destination);
  if (st.template !== 'notes' || st.notesClipSound) {
    for (const s of plan.segs) {
      if (s.kind !== 'clip' || !s.clip.audio) continue;
      const src = ac.createBufferSource();
      src.buffer = s.clip.audio;
      const g = ac.createGain();
      const d = s.t1 - s.t0, f = 0.012;
      const fo = st.endCard && Math.abs(s.t1 - plan.endAt) < 1e-3 ? Math.min(END_FADE, d / 2) : f;
      g.gain.setValueAtTime(0, s.t0);
      g.gain.linearRampToValueAtTime(st.clipVol, s.t0 + f);
      g.gain.setValueAtTime(st.clipVol, s.t0 + d - fo);
      g.gain.linearRampToValueAtTime(0, s.t0 + d);
      src.connect(g).connect(master);
      src.start(s.t0, s.src0, d);
    }
  }
  if (music && st.musicOn) {
    const src = ac.createBufferSource();
    src.buffer = music;
    src.loop = plan.T + st.musicOffset > music.duration;
    const g = ac.createGain();
    const step = 0.05;
    const env = st.duck && st.template !== 'notes' ? clipEnvelope(plan, step) : null;
    const end = plan.T;
    const curve = new Float32Array(Math.ceil(end / step) + 1);
    for (let i = 0; i < curve.length; i++) {
      const t = i * step;
      let v = st.musicVol * (env ? 1 - 0.62 * env[Math.min(env.length - 1, i)] : 1);
      v *= Math.min(1, t / 0.4); // short fade in
      const fo = end - t;
      const fl = st.endCard ? 1.6 : 0.9; // slower fade under the end card
      if (fo < fl) v *= Math.max(0, fo / fl);
      curve[i] = Math.max(0, v);
    }
    g.gain.setValueCurveAtTime(curve, 0, Math.max(step, end));
    src.connect(g).connect(master);
    src.start(0, st.musicOffset % music.duration);
    src.stop(end + 0.05);
  }
  return ac.startRendering();
}

// 16 kHz mono of one clip's sound, for the speech model.
export async function speech16k(buf, a, b) {
  const len = Math.max(1, Math.ceil((b - a) * 16000));
  const ac = new OfflineAudioContext(1, len, 16000);
  const src = ac.createBufferSource();
  src.buffer = buf;
  src.connect(ac.destination);
  src.start(0, a, b - a);
  const r = await ac.startRendering();
  return r.getChannelData(0);
}
