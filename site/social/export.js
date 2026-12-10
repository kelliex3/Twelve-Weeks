// Twelve Weeks social editor: export to MP4 in the browser (WebCodecs H.264 + AAC/Opus, muxed with mp4-muxer). Clip frames come
// from playing each clip once (requestVideoFrameCallback), at normal speed or slower if this PC cannot draw every frame in time.
import { Muxer, ArrayBufferTarget } from 'https://cdn.jsdelivr.net/npm/mp4-muxer@5.1.3/+esm';
import { drawFrame, SIZES } from './compose.js';
import { segAt, srcTime, SR } from './engine.js';

export function exportSupported() {
  return typeof VideoEncoder !== 'undefined' && typeof AudioEncoder !== 'undefined' && typeof VideoFrame !== 'undefined';
}

// Encoder setups, best first. Each export is checked (frame count, frame order, stream header) and a setup that made a broken
// file is skipped on the retry:
// - some graphics card encoders silently drop frames (an export came out with every other frame missing);
// - the Windows Media Foundation encoder writes B-frames (frames out of order) that mp4-muxer cannot store, adds frames and
//   writes a corrupt header (a doubled SPS byte): phones and Discord could not play or save those files.
// Baseline H.264 never uses B-frames, so it comes before High on the graphics card.
const HIGH = ['avc1.640034', 'avc1.640033', 'avc1.4d0034', 'avc1.4d0033'], BASE = ['avc1.42e034', 'avc1.42e033', 'avc1.42e02a'];
const SETUPS = [['prefer-software', HIGH], ['prefer-software', BASE], ['prefer-hardware', BASE], ['no-preference', BASE], ['prefer-hardware', HIGH]];
async function pickVideo(W, H, fps, skip = []) {
  const bitrate = Math.round(W * H * fps * 0.2); // ~12 Mbps at 1080x1920/30, ~25 at 60
  for (const [hw, codecs] of SETUPS) {
    const key = hw + ' ' + codecs[0];
    if (skip.includes(key)) continue;
    for (const codec of codecs) {
      const cfg = { codec, width: W, height: H, bitrate, framerate: fps, hardwareAcceleration: hw, avc: { format: 'avc' }, latencyMode: 'quality' };
      try { if ((await VideoEncoder.isConfigSupported(cfg)).supported) return { cfg, key }; } catch (e) { /* next */ }
    }
  }
  throw new Error(skip.length ? 'Every video encoder in this browser made a broken file. Try Chrome on another PC.' : 'This browser cannot encode H.264 video. Use Chrome or Edge on a PC.');
}

const u8 = (x) => (x instanceof ArrayBuffer ? new Uint8Array(x) : new Uint8Array(x.buffer, x.byteOffset, x.byteLength));
// avcC (the H.264 stream header) built from the SPS/PPS the encoder put in the key frame itself (4-byte NAL lengths)
function avcFromFrame(d) {
  let sps = null, pps = null;
  for (let p = 0; p + 4 < d.length;) {
    const L = ((d[p] << 24) | (d[p + 1] << 16) | (d[p + 2] << 8) | d[p + 3]) >>> 0;
    if (!L || p + 4 + L > d.length) break;
    const n = d.subarray(p + 4, p + 4 + L), type = n[0] & 31;
    if (type === 7 && !sps) sps = n; else if (type === 8 && !pps) pps = n;
    p += 4 + L;
  }
  if (!sps || !pps || sps.length < 4) return null;
  const ext = [100, 110, 122, 144].includes(sps[1]) ? [0xfd, 0xf8, 0xf8, 0x00] : []; // 4:2:0, 8 bit
  const out = new Uint8Array(11 + sps.length + pps.length + ext.length);
  out.set([1, sps[1], sps[2], sps[3], 0xff, 0xe1, sps.length >> 8, sps.length & 255]);
  out.set(sps, 8);
  let o = 8 + sps.length;
  out.set([1, pps.length >> 8, pps.length & 255], o); o += 3;
  out.set(pps, o); o += pps.length;
  out.set(ext, o);
  return out;
}
// an encoder's own avcC is used only if it looks right (the Media Foundation one had a doubled SPS byte)
function avcOk(a) {
  if (!a || a.length < 11 || a[0] !== 1 || (a[4] & 3) !== 3 || !(a[5] & 31)) return false;
  const L = (a[6] << 8) | a[7], sps = a.subarray(8, 8 + L);
  return L >= 4 && sps.length === L && (sps[0] & 31) === 7 && sps[1] === a[1] && sps[3] === a[3];
}

// X / TikTok / Instagram only take AAC sound. null = this browser has no AAC encoder (Firefox, some Chrome installs): the video
// is then made without sound and ffmpeg (WebAssembly, ~32 MB, downloaded once) adds the sound as AAC.
async function pickAudio(st) {
  if (st.noAac) return null; // local tests of the ffmpeg path
  const cfg = { codec: 'mp4a.40.2', sampleRate: SR, numberOfChannels: 2, bitrate: 192000 };
  try { if ((await AudioEncoder.isConfigSupported(cfg)).supported) return cfg; } catch (e) { /* no AAC */ }
  return null;
}

// 16-bit PCM WAV of the mixed soundtrack
function wav(audio) {
  const n = audio.length, ch = [audio.getChannelData(0), audio.getChannelData(audio.numberOfChannels > 1 ? 1 : 0)];
  const buf = new ArrayBuffer(44 + n * 4), dv = new DataView(buf);
  const str = (o, t) => { for (let i = 0; i < t.length; i++) dv.setUint8(o + i, t.charCodeAt(i)); };
  str(0, 'RIFF'); dv.setUint32(4, 36 + n * 4, true); str(8, 'WAVE'); str(12, 'fmt ');
  dv.setUint32(16, 16, true); dv.setUint16(20, 1, true); dv.setUint16(22, 2, true); dv.setUint32(24, audio.sampleRate, true);
  dv.setUint32(28, audio.sampleRate * 4, true); dv.setUint16(32, 4, true); dv.setUint16(34, 16, true); str(36, 'data'); dv.setUint32(40, n * 4, true);
  let o = 44;
  for (let i = 0; i < n; i++) for (let c = 0; c < 2; c++) { const v = Math.max(-1, Math.min(1, ch[c][i])); dv.setInt16(o, v < 0 ? v * 0x8000 : v * 0x7fff, true); o += 2; }
  return new Uint8Array(buf);
}

// ffmpeg.wasm, the core downloaded once per page (~32 MB) and kept as blob URLs; each job gets its own FFmpeg
let coreURLs = null;
async function newFFmpeg() {
  const { FFmpeg } = await import('./vendor/ffmpeg/index.js');
  if (!coreURLs) {
    const base = 'https://cdn.jsdelivr.net/npm/@ffmpeg/core@0.12.6/dist/esm/';
    const blobURL = async (u, type) => {
      const res = await fetch(u);
      if (!res.ok) throw new Error('could not download the video converter');
      return URL.createObjectURL(new Blob([await res.arrayBuffer()], { type }));
    };
    coreURLs = Promise.all([blobURL(base + 'ffmpeg-core.js', 'text/javascript'), blobURL(base + 'ffmpeg-core.wasm', 'application/wasm')]);
    coreURLs.catch(() => { coreURLs = null; });
  }
  const [coreURL, wasmURL] = await coreURLs;
  const ff = new FFmpeg();
  await ff.load({ coreURL, wasmURL });
  return ff;
}

// A clip this browser cannot play (HEVC / H.265 from Medal, ShadowPlay or a phone, when Windows has no HEVC extension)
// -> H.264 MP4 the browser can play. First sound track only (Medal puts its full mix there), width capped at 1920.
export async function toH264(file, onProgress = () => {}) {
  const ff = await newFFmpeg();
  try {
    ff.on('progress', ({ progress }) => { if (progress >= 0 && progress <= 1) onProgress(progress); });
    const ext = (file.name.match(/\.[^.]+$/) || ['.mp4'])[0].toLowerCase();
    await ff.writeFile('in' + ext, new Uint8Array(await file.arrayBuffer()));
    const code = await ff.exec(['-i', 'in' + ext, '-map', '0:v:0', '-map', '0:a:0?', '-vf', "scale='min(1920,iw)':-2",
      '-c:v', 'libx264', '-preset', 'ultrafast', '-crf', '18', '-pix_fmt', 'yuv420p', '-c:a', 'aac', '-b:a', '192k', '-movflags', '+faststart', 'out.mp4']);
    if (code !== 0) throw new Error('the converter could not read this video');
    return await ff.readFile('out.mp4');
  } finally { ff.terminate(); }
}

// silent MP4 + soundtrack -> MP4 with AAC sound (the video is copied, not re-encoded)
async function addAacSound(mp4, audio, onStatus) {
  onStatus('Adding the sound (first time: downloading the converter, ~32 MB)...');
  const ff = await newFFmpeg();
  try {
    onStatus('Adding the sound...');
    await ff.writeFile('v.mp4', new Uint8Array(mp4));
    await ff.writeFile('a.wav', wav(audio));
    const code = await ff.exec(['-i', 'v.mp4', '-i', 'a.wav', '-map', '0:v', '-map', '1:a', '-c:v', 'copy', '-c:a', 'aac', '-b:a', '192k', '-movflags', '+faststart', 'out.mp4']);
    if (code !== 0) throw new Error('could not convert the sound');
    return await ff.readFile('out.mp4');
  } finally { ff.terminate(); }
}

function makeVideo(url) {
  const v = document.createElement('video');
  v.src = url; v.muted = true; v.playsInline = true; v.preload = 'auto';
  return new Promise((res, rej) => {
    v.onloadeddata = () => res(v);
    v.onerror = () => rej(new Error('could not read a clip'));
  });
}

const seek = (v, t) => new Promise((res) => {
  if (Math.abs(v.currentTime - t) < 0.001 && v.readyState >= 2) return res();
  v.onseeked = () => { v.onseeked = null; res(); };
  v.currentTime = t;
});

export async function exportVideo(st, plan, audio, onProgress, cancelled, onStatus = () => {}) {
  const skip = [];
  for (;;) {
    try { return await exportOnce(st, plan, audio, onProgress, cancelled, skip, onStatus); } catch (e) {
      if (!e.dropped || skip.length >= SETUPS.length) throw e;
      skip.push(e.dropped); // this encoder made a broken file: do it again with the next one
      onStatus('Trying another video encoder...');
    }
  }
}

async function exportOnce(st, plan, audio, onProgress, cancelled, skip, onStatus) {
  const [W, H] = SIZES[st.format];
  const fps = st.fps;
  const [{ cfg: vcfg, key: vkey }, acfg] = [await pickVideo(W, H, fps, skip), await pickAudio(st)];
  const target = new ArrayBufferTarget();
  const muxer = new Muxer({
    target,
    video: { codec: 'avc', width: W, height: H, frameRate: fps },
    ...(acfg ? { audio: { codec: 'aac', sampleRate: SR, numberOfChannels: 2 } } : {}),
    fastStart: 'in-memory',
    firstTimestampBehavior: 'offset',
  });
  let fail = null, outN = 0, lastTs = -1, broken = '';
  const venc = new VideoEncoder({
    output: (c, m) => {
      outN++;
      if (broken) return;
      if (c.timestamp <= lastTs) { broken = 'frames out of order'; return; } // B-frames
      lastTs = c.timestamp;
      if (m && m.decoderConfig) {
        const d = new Uint8Array(c.byteLength); c.copyTo(d);
        const own = m.decoderConfig.description && u8(m.decoderConfig.description);
        const avc = avcFromFrame(d) || (avcOk(own) ? own : null);
        if (!avc) { broken = 'bad stream header'; return; }
        m = { ...m, decoderConfig: { ...m.decoderConfig, description: avc } };
      }
      try { muxer.addVideoChunk(c, m); } catch (e) { broken = String(e.message || e); }
    },
    error: (e) => { fail = e; },
  });
  venc.configure(vcfg);
  const aenc = acfg && new AudioEncoder({ output: (c, m) => muxer.addAudioChunk(c, m), error: (e) => { fail = e; } });
  if (aenc) aenc.configure(acfg);

  const canvas = document.createElement('canvas');
  canvas.width = W; canvas.height = H;
  const ctx = canvas.getContext('2d', { alpha: false });
  const last = document.createElement('canvas');
  last.width = W; last.height = H;
  const lctx = last.getContext('2d');
  const N = Math.max(1, Math.round(plan.T * fps));
  const vids = new Map();
  const getVid = async (clip) => {
    if (!vids.has(clip)) vids.set(clip, await makeVideo(clip.url));
    return vids.get(clip);
  };

  let cost = 1000 / fps / 2; // average ms to draw + hand over one frame
  const emit = (k, src, seg) => {
    const t = k / fps, t0 = performance.now();
    drawFrame(ctx, st, src, seg, t, last);
    const vf = new VideoFrame(canvas, { timestamp: Math.round(k * 1e6 / fps), duration: Math.round(1e6 / fps) });
    venc.encode(vf, { keyFrame: k % (fps * 2) === 0 });
    vf.close();
    cost = cost * 0.8 + (performance.now() - t0) * 0.2;
    onProgress(0.03 + 0.92 * (k + 1) / N);
  };
  const drain = async () => { while (venc.encodeQueueSize > 6) await new Promise((r) => setTimeout(r, 4)); };

  let k = 0;
  while (k < N) {
    if (cancelled()) throw new Error('cancelled');
    if (fail) throw fail;
    const seg = segAt(plan, k / fps);
    // frames of this segment
    let kEnd = k;
    while (kEnd < N && segAt(plan, kEnd / fps) === seg) kEnd++;
    if (seg && seg.kind === 'clip') {
      const v = await getVid(seg.clip);
      await seek(v, srcTime(seg, k / fps));
      // Play at 1x and grab frames as they show. A hidden tab gets no frame callbacks, so if they stop the rest of the segment
      // is done by seeking frame by frame (slower, but it finishes).
      await new Promise((resolve, reject) => {
        let paused = false, last = performance.now(), done = false;
        const dog = setInterval(() => {
          if (done || paused || performance.now() - last < 700) return;
          done = true; clearInterval(dog); v.pause(); resolve();
        }, 250);
        const finish = (fn) => { done = true; clearInterval(dog); fn(); };
        const step = async (now, meta) => {
          if (done) return;
          last = performance.now();
          if (cancelled()) { v.pause(); return finish(() => reject(new Error('cancelled'))); }
          const m = meta.mediaTime;
          while (k < kEnd && srcTime(seg, k / fps) <= m + 0.5 / fps) { emit(k, v, seg); k++; }
          if (k >= kEnd) { v.pause(); return finish(resolve); }
          // a slow PC cannot draw every frame at full speed: play the clip slower so no frame is skipped
          const rate = Math.max(0.1, Math.min(1, (1000 / fps) / (cost * 1.6 + 6)));
          if (Math.abs(v.playbackRate - rate) > 0.08) v.playbackRate = rate;
          if (venc.encodeQueueSize > 12) { v.pause(); paused = true; await drain(); last = performance.now(); }
          if (v.ended) { while (k < kEnd) { emit(k, v, seg); k++; } return finish(resolve); }
          v.requestVideoFrameCallback(step);
          if (paused) { paused = false; v.play().catch((e) => finish(() => reject(e))); }
        };
        v.requestVideoFrameCallback(step);
        v.play().catch(() => { /* no autoplay: the watchdog switches to seeking */ });
      });
      for (; k < kEnd; k++) {
        if (cancelled()) throw new Error('cancelled');
        await seek(v, Math.min(srcTime(seg, k / fps), v.duration - 0.001));
        emit(k, v, seg);
        if (k % 4 === 0) await drain();
      }
    } else {
      let src = null;
      if (seg && seg.clip) { src = await getVid(seg.clip); await seek(src, srcTime(seg, seg.t0 + 0.05)); }
      for (; k < kEnd; k++) { emit(k, src, seg); if (k % 8 === 0) await drain(); }
    }
  }
  await venc.flush();
  if (!broken && outN !== N) broken = `${outN} frames out of ${N}`;
  if (broken) {
    venc.close(); if (aenc) aenc.close(); for (const v of vids.values()) { v.removeAttribute('src'); v.load(); }
    throw Object.assign(new Error(`video encoder made a broken file (${broken})`), { dropped: vkey });
  }

  // soundtrack: the mixed buffer, in 20 ms pieces
  const total = audio.length, block = 960;
  for (let i = 0; aenc && i < total; i += block) {
    const n = Math.min(block, total - i);
    const data = new Float32Array(n * 2);
    data.set(audio.getChannelData(0).subarray(i, i + n), 0);
    data.set((audio.numberOfChannels > 1 ? audio.getChannelData(1) : audio.getChannelData(0)).subarray(i, i + n), n);
    const ad = new AudioData({ format: 'f32-planar', sampleRate: SR, numberOfFrames: n, numberOfChannels: 2, timestamp: Math.round(i * 1e6 / SR), data });
    aenc.encode(ad);
    ad.close();
    if (aenc.encodeQueueSize > 50) await new Promise((r) => setTimeout(r, 1));
  }
  if (aenc) await aenc.flush();
  if (fail) throw fail;
  muxer.finalize();
  for (const v of vids.values()) { v.removeAttribute('src'); v.load(); }
  venc.close(); if (aenc) aenc.close();
  const out = aenc ? target.buffer : await addAacSound(target.buffer, audio, onStatus);
  onProgress(1);
  return new Blob([out], { type: 'video/mp4' });
}
