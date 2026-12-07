// Twelve Weeks social editor: the timeline plan (what plays when) and the audio mix. Pure functions of the editor state, used by the
// preview and the export alike.

export const SR = 48000;
export const END_LEN = 2.6, END_MIN = 1.5, END_MAX = 10;
// end card length in seconds (st.endLen, set on the timeline or in the Look box)
export const endLenOf = (st) => Math.min(END_MAX, Math.max(END_MIN, st.endLen ?? END_LEN));
const DUCK_END = 0.35; // clip sound under the end card
const DUCK_VO = 0.62; // clip sound and music under the voiceover (same depth as the music under the clip)

// Where the voiceover plays: st.vo = { audio, in, out, at } (at = output time of its first played sample). It never makes the video
// longer; whatever runs past the end is cut. -> { t0, t1, src0, v } in output time, or null.
function voPlace(st, T) {
  const v = st.vo;
  if (!v || !v.audio || !(T > 0)) return null;
  const t0 = Math.max(0, v.at), src0 = v.in + (t0 - v.at), t1 = Math.min(T, v.at + (v.out - v.in));
  return t1 > t0 + 0.05 ? { t0, t1, src0, v } : null;
}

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
  if (st.endCard && segs.length && segs[segs.length - 1].kind === 'clip') {
    // The end card starts st.endOffset seconds from the end of the last clip (dragged on the timeline): before the end = over the
    // clip while it keeps playing (its sound ducked), 0 = after it. It shows for st.endLen seconds, or longer when it starts
    // earlier than that before the clip's end (it always runs to the end of the video); past the clip's end it holds the clip's
    // last frame.
    const last = segs[segs.length - 1], len = last.t1 - last.t0, lastEnd = t, want = endLenOf(st);
    const off = Math.min(0, Math.max(-(len - 0.3), st.endOffset ?? -want));
    const endAt = lastEnd + off, T = Math.max(lastEnd, endAt + want);
    if (T > lastEnd + 1e-3) segs.push({ kind: 'end', t0: lastEnd, t1: T });
    return { segs, T, endAt, lastEnd, endOver: endAt < lastEnd - 1e-3, vo: voPlace(st, T) };
  }
  if (st.endCard && segs.length) {
    segs.push({ kind: 'end', t0: t, t1: t + endLenOf(st) });
    t += endLenOf(st);
  }
  return { segs, T: t, endAt: st.endCard && segs.length ? t - endLenOf(st) : t, vo: voPlace(st, t) };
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
  const vo = plan.vo;
  if (!vo || !vo.v.words || !vo.v.words.length) return out;
  // Voiceover lines come first: game-audio words said while the voiceover talks are left out.
  const a = vo.src0, b = vo.src0 + (vo.t1 - vo.t0), off = vo.t0 - vo.src0, mine = [];
  for (const w of vo.v.words) {
    if (w.t1 <= a || w.t0 >= b || !w.text.trim()) continue;
    mine.push({ text: w.text.trim(), t0: Math.max(w.t0, a) + off, t1: Math.min(w.t1, b) + off, ref: w, off, vo: true,
      br: w.br, gs: w.gs == null ? null : w.gs + off, ge: w.ge == null ? null : w.ge + off });
  }
  const talk = []; // voiceover phrases (words less than 0.8 s apart)
  for (const w of mine) {
    const l = talk[talk.length - 1];
    if (l && w.t0 - l[1] < 0.8) l[1] = Math.max(l[1], w.t1); else talk.push([w.t0, w.t1]);
  }
  const free = out.filter((w) => !talk.some(([p, q]) => w.t1 > p - 0.2 && w.t0 < q + 0.2));
  return free.concat(mine).sort((x, y) => x.t0 - y.t0);
}

export async function decodeAudio(arrayBuffer) {
  const ac = new OfflineAudioContext(2, SR, SR);
  try {
    return await ac.decodeAudioData(arrayBuffer.slice(0));
  } catch (e) {
    return null; // clip without sound
  }
}

// Loudness 0..1 over output time from per-step RMS values: normalised to the loud part, fast attack, slow release.
function smoothEnv(env) {
  const sorted = Array.from(env).filter((x) => x > 0.002).sort((a, b) => a - b);
  const ref = sorted.length ? sorted[Math.floor(sorted.length * 0.85)] : 1;
  let y = 0;
  for (let i = 0; i < env.length; i++) {
    const x = Math.min(1, env[i] / (ref || 1));
    y = x > y ? y + (x - y) * 0.6 : y + (x - y) * 0.08;
    env[i] = y;
  }
  return env;
}
function rms(buf, from, len) {
  let sum = 0, cnt = 0;
  for (let c = 0; c < Math.min(2, buf.numberOfChannels); c++) {
    const d = buf.getChannelData(c);
    for (let k = Math.max(0, from); k < Math.min(d.length, from + len); k += 4) { sum += d[k] * d[k]; cnt++; }
  }
  return cnt ? Math.sqrt(sum / cnt) : 0;
}
// Loudness of the voiceover over output time (same steps as clipEnvelope): drives the ducking under it.
function voEnvelope(plan, step) {
  const vo = plan.vo, n = Math.ceil(plan.T / step) + 1, env = new Float32Array(n);
  const buf = vo.v.audio, sr = buf.sampleRate;
  for (let i = 0; i < n; i++) {
    const t = i * step;
    if (t < vo.t0 || t >= vo.t1) continue;
    env[i] = rms(buf, Math.floor((vo.src0 + t - vo.t0) * sr), Math.floor(step * sr));
  }
  smoothEnv(env);
  // hold 0.6 s (a breath between words should not let the game sound jump up) and start 0.1 s early
  const hold = Math.round(0.6 / step), pre = Math.round(0.1 / step), out = new Float32Array(n);
  for (let i = 0; i < n; i++) { let m = 0; for (let k = Math.max(0, i - hold); k <= Math.min(n - 1, i + pre); k++) m = Math.max(m, env[k]); out[i] = m; }
  return out;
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

// The whole soundtrack as one buffer: clip sound + music bed (ducked under the clip) + the voiceover (clip and music ducked under it). Under the end card the clip sound drops to
// about a third (never silent) and the music comes up, then both fade out with the card.
export async function mixAudio(st, plan, music) {
  const len = Math.max(1, Math.ceil(plan.T * SR));
  const ac = new OfflineAudioContext(2, len, SR);
  const master = ac.createGain();
  master.connect(ac.destination);
  const step = 0.05;
  const voEnv = plan.vo && st.voDuck !== false ? voEnvelope(plan, step) : null;
  const voDuck = (i) => (voEnv ? 1 - DUCK_VO * voEnv[Math.min(voEnv.length - 1, i)] : 1);
  // all clip sound goes through one bus, lowered under the voiceover
  const clipBus = ac.createGain();
  clipBus.connect(master);
  if (voEnv) {
    const c = new Float32Array(Math.ceil(plan.T / step) + 1);
    for (let i = 0; i < c.length; i++) c[i] = voDuck(i);
    clipBus.gain.setValueCurveAtTime(c, 0, Math.max(step, plan.T));
  }
  if (st.template !== 'notes' || st.notesClipSound) {
    for (const s of plan.segs) {
      if (s.kind !== 'clip' || !s.clip.audio) continue;
      const src = ac.createBufferSource();
      src.buffer = s.clip.audio;
      const g = ac.createGain();
      const d = s.t1 - s.t0, f = 0.012;
      g.gain.setValueAtTime(0, s.t0);
      g.gain.linearRampToValueAtTime(st.clipVol, s.t0 + f);
      if (plan.endOver && plan.endAt > s.t0 && plan.endAt < s.t1) {
        g.gain.setValueAtTime(st.clipVol, plan.endAt);
        g.gain.linearRampToValueAtTime(st.clipVol * DUCK_END, Math.min(s.t1 - 0.2, plan.endAt + 0.8));
        g.gain.setValueAtTime(st.clipVol * DUCK_END, s.t1 - 0.15);
      } else g.gain.setValueAtTime(st.clipVol, s.t0 + d - f);
      g.gain.linearRampToValueAtTime(0, s.t0 + d);
      src.connect(g).connect(clipBus);
      src.start(s.t0, s.src0, d);
    }
  }
  if (music && st.musicOn) {
    const src = ac.createBufferSource();
    src.buffer = music;
    src.loop = plan.T + st.musicOffset > music.duration;
    const g = ac.createGain();
    const env = st.duck && st.template !== 'notes' ? clipEnvelope(plan, step) : null;
    const end = plan.T;
    const curve = new Float32Array(Math.ceil(end / step) + 1);
    for (let i = 0; i < curve.length; i++) {
      const t = i * step;
      const under = plan.endOver ? Math.min(1, Math.max(0, (t - plan.endAt) / 0.8)) : 0; // clip ducked under the end card: music comes up
      let v = st.musicVol * (env ? 1 - 0.62 * env[Math.min(env.length - 1, i)] * (1 - under) : 1);
      v *= voDuck(i);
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
  if (plan.vo) {
    // the team's own recording (voiceover) on top, short fades so a cut never clicks
    const vo = plan.vo, src = ac.createBufferSource(), g = ac.createGain(), vol = st.voVol ?? 1, d = vo.t1 - vo.t0, f = Math.min(0.02, d / 4);
    src.buffer = vo.v.audio;
    g.gain.setValueAtTime(0, vo.t0);
    g.gain.linearRampToValueAtTime(vol, vo.t0 + f);
    g.gain.setValueAtTime(vol, vo.t1 - f);
    g.gain.linearRampToValueAtTime(0, vo.t1);
    src.connect(g).connect(master);
    src.start(vo.t0, vo.src0, d);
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
