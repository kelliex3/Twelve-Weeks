// Twelve Weeks social editor (/social.html): clips in, branded short / X video out. Everything renders in this browser tab.
import { drawFrame, loadFonts, loadImages, subGroups, SIZES, SAFE, HOOK_FONTS } from './compose.js';
import { buildPlan, segAt, srcTime, planWords, decodeAudio, mixAudio, speech16k, END_LEN, END_MIN, END_MAX, endLenOf } from './engine.js';
import { exportSupported, exportVideo, toH264 } from './export.js';
import { captions, PLATFORMS } from './captions.js';

const $ = (s, r = document) => r.querySelector(s);
const esc = (s) => String(s).replace(/[&<>"']/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c]));
const fmtT = (t) => { t = Math.max(0, t); const m = Math.floor(t / 60), s = t - m * 60; return m + ':' + (s < 10 ? '0' : '') + s.toFixed(1); };

const KICKERS = { clip: 'Twelve Weeks  ·  Clip of the day', montage: 'Twelve Weeks  ·  Montage', notes: 'Twelve Weeks  ·  Update', tip: 'Twelve Weeks  ·  Tip' };
const SWEARS = /\b(f+u+c+k+\w*|s+h+i+t+\w*|b+i+t+c+h+\w*|c+u+n+t+\w*|d+i+c+k+\w*|a+s+s+h+o+l+e+\w*|n+i+g+\w*|f+a+g+\w*|r+e+t+a+r+d+\w*|w+h+o+r+e+\w*|p+u+s+s+y+\w*)\b/gi;
const SAVED = ['template', 'format', 'frame', 'hookFont', 'fps', 'watermark', 'endCard', 'endOffset', 'endLen', 'musicId', 'musicVol', 'clipVol', 'duck', 'beatSync', 'subsOn', 'mask', 'lang', 'translate', 'voVol', 'voDuck', 'post'];

const st = {
  template: 'clip', format: '9x16', frame: 'fit', cropX: 0.5, hookFont: 'rough', fps: 30, watermark: true, endCard: true, endOffset: -END_LEN, endLen: END_LEN,
  kicker: KICKERS.clip, hook: '', credit: '',
  clips: [],
  subsOn: true, mask: false, lang: 'auto', translate: false,
  musicOn: true, musicId: 'combat-watchtower', musicVol: 0.32, musicOffset: 0, clipVol: 1, duck: true, beatSync: true,
  notesTitle: '', notes: '', notesClipSound: false,
  post: {}, // post text the team typed, per platform; the rest is written from the title and credit
  vo: null, voVol: 1, voDuck: true, // voiceover: { name, audio, dur, in, out, at, words, subsState }, stays in this tab
};
try { Object.assign(st, JSON.parse(localStorage.getItem('tw-social') || '{}')); } catch (e) { /* private window */ }
st.kicker = KICKERS[st.template] || KICKERS.clip;
const save = () => { try { localStorage.setItem('tw-social', JSON.stringify(Object.fromEntries(SAVED.map((k) => [k, st[k]])))); } catch (e) { /* ignore */ } };

let TRACKS = [], plan = { segs: [], T: 0 }, mix = null, mixing = null;
const bufs = new Map(); // track id -> AudioBuffer
let t = 0, playing = false, t0wall = 0, ac = null, node = null, dirtyAudio = true, lastDraw = -1;
const cv = $('#cv'), ctx = cv.getContext('2d', { alpha: false });
const lastFrame = document.createElement('canvas');
lastFrame.width = cv.width; lastFrame.height = cv.height;
const trackById = (id) => TRACKS.find((x) => x.id === id);

// ---------- gate ----------
async function gate() {
  const g = $('#gate');
  let me;
  try { me = await (await fetch('/api/me', { credentials: 'same-origin' })).json(); } catch (e) { me = {}; }
  if (!me.loggedIn) { g.innerHTML = '<h1 class="title">Social editor</h1><p class="sub">For the Twelve Weeks social media team. Log in with Steam to continue.</p><p><a class="btn" href="/auth/steam?next=' + encodeURIComponent(location.origin + '/social.html') + '">Log in with Steam</a></p>'; return false; }
  if (!me.social) { g.innerHTML = '<h1 class="title">Social editor</h1><p class="sub">This page is for the social media team. Ask the project lead to add your Steam account.</p>'; return false; }
  g.hidden = true;
  return true;
}

// ---------- music ----------
async function loadTracks() {
  try {
    const r = await fetch('/api/social/music', { credentials: 'same-origin' });
    TRACKS = r.ok ? (await r.json()).tracks : [];
  } catch (e) { TRACKS = []; }
  if (!trackById(st.musicId)) st.musicId = (TRACKS.find((x) => x.mood !== 'sting') || {}).id || '';
}

async function buf(id) {
  if (!id) return null;
  if (bufs.has(id)) return bufs.get(id);
  const tr = trackById(id);
  if (!tr) return null;
  const p = fetch('/api/social/music/' + tr.file, { credentials: 'same-origin' }).then((r) => r.arrayBuffer()).then(decodeAudio);
  bufs.set(id, p);
  const b = await p;
  bufs.set(id, b);
  return b;
}

// ---------- clips ----------
const isAudio = (f) => f.type.startsWith('audio/') || /\.(mp3|wav|ogg|oga|opus|m4a|aac|flac)$/i.test(f.name);
// the clip as a <video> once its first frame has decoded; null when this browser cannot show it (no frame within 10 s)
function playable(url) {
  const v = document.createElement('video');
  v.src = url; v.muted = true; v.playsInline = true; v.preload = 'auto';
  return new Promise((res) => {
    const done = (ok) => { clearTimeout(to); v.onloadeddata = v.onerror = null; res(ok && v.videoWidth > 0 && v.duration > 0 ? v : null); };
    const to = setTimeout(() => done(false), 10000);
    v.onloadeddata = () => done(true);
    v.onerror = () => done(false);
  });
}
async function addFiles(files) {
  const voice = files.find(isAudio);
  if (voice) setVoice(voice);
  for (let f of files) {
    if (isAudio(f)) continue;
    if (!f.type.startsWith('video/') && !/\.(mp4|mov|webm|mkv)$/i.test(f.name)) continue;
    const c = { name: f.name.replace(/\.[^.]+$/, ''), url: URL.createObjectURL(f), ready: false, in: 0, out: 0, dur: 0, audio: null, words: null, subsState: '', note: '' };
    st.clips.push(c);
    renderClips();
    let v = await playable(c.url);
    if (!v) {
      // e.g. HEVC / H.265 (Medal, ShadowPlay, phones) on Windows without the HEVC extension: convert it to H.264 here
      c.note = 'Converting video (getting converter)...';
      renderClips();
      try {
        let shown = -1;
        const out = await toH264(f, (p) => {
          const pc = Math.round(p * 100);
          if (pc !== shown && st.clips.includes(c)) { shown = pc; c.note = 'Converting video ' + pc + '%'; renderClips(); }
        });
        f = new File([out], c.name + '.mp4', { type: 'video/mp4' });
        URL.revokeObjectURL(c.url);
        c.url = URL.createObjectURL(f);
        v = await playable(c.url);
        if (!v) c.note = 'Could not read this video';
      } catch (e) {
        console.warn('clip convert', e); c.note = 'Could not read this video';
      }
      if (!st.clips.includes(c)) continue; // removed while converting
      if (!v) { renderClips(); continue; }
      c.note = '';
    }
    c.pv = v; c.dur = v.duration || 0; c.in = 0; c.out = Math.min(c.dur, st.template === 'montage' ? 6 : 60);
    c.w = v.videoWidth; c.h = v.videoHeight;
    c.audio = await decodeAudio(await f.arrayBuffer());
    c.ready = c.dur > 0;
    renderClips();
    changed(true);
  }
}

// ---------- voiceover (the team's own recording; decoded here, never uploaded) ----------
async function setVoice(f) {
  const v = { name: f.name.replace(/\.[^.]+$/, ''), audio: null, dur: 0, in: 0, out: 0, at: 0, words: null, subsState: 'Reading...' };
  st.vo = v; renderVoice();
  v.audio = await decodeAudio(await f.arrayBuffer());
  if (st.vo !== v) return;
  if (!v.audio) { st.vo = null; renderVoice(); $('#vo-msg').textContent = 'Could not read that audio file. Use mp3, wav, ogg or m4a.'; return; }
  v.dur = v.audio.duration; v.out = v.dur; v.subsState = '';
  v.at = plan.T && t < plan.T - 0.5 ? t : 0; // starts at the playhead
  renderVoice(); changed(true); seekTo(v.at);
}
// loudest sample per 10 ms, for the waveform on the timeline
function voPeaks(v) {
  if (v.peaks) return v.peaks;
  const d = v.audio.getChannelData(0), per = Math.max(1, Math.floor(v.audio.sampleRate / 100));
  const p = new Float32Array(Math.ceil(d.length / per));
  for (let i = 0; i < p.length; i++) { let m = 0; for (let k = i * per; k < Math.min(d.length, (i + 1) * per); k += 4) m = Math.max(m, Math.abs(d[k])); p[i] = m; }
  return (v.peaks = p);
}
function renderVoice() {
  const box = $('#vo'), v = st.vo;
  $('#voCtl').hidden = !v || !v.audio;
  if (!v) { box.innerHTML = '<p class="hint" id="vo-msg">Add a recording (mp3, wav, ogg, m4a). It stays in this browser. It goes on its own row on the timeline: drag it to move it, drag its ends to trim it.</p>'; return; }
  box.innerHTML = `<div class="clip${v.audio ? '' : ' wait'}">
    <div class="ct"><b>${esc(v.name)}</b><span>${v.audio ? fmtT(v.out - v.in) + ' of ' + fmtT(v.dur) : 'reading...'}</span></div>
    ${v.audio ? `<div class="cr">
      <label>Starts at <input type="number" step="0.1" min="0" data-vk="at" value="${v.at.toFixed(1)}"></label>
      <button data-va="here" title="Start the voiceover at the playhead">at playhead</button>
    </div>
    <div class="cr">
      <label>In <input type="number" step="0.1" min="0" data-vk="in" value="${v.in.toFixed(1)}"></label>
      <label>Out <input type="number" step="0.1" min="0" data-vk="out" value="${v.out.toFixed(1)}"></label>
    </div>
    <div class="cr">
      <button data-va="subs" class="gold">Make subtitles</button>
      <span class="st">${esc(v.subsState || '')}</span>
      <span class="sp"></span>
      <button data-va="rm" title="Remove">Remove</button>
    </div>` : ''}</div>`;
}
$('#vo').addEventListener('change', (e) => {
  const inp = e.target.closest('input[data-vk]'), v = st.vo; if (!inp || !v) return;
  const x = parseFloat(inp.value) || 0, k = inp.dataset.vk;
  if (k === 'at') v.at = Math.max(0, x);
  if (k === 'in') v.in = Math.min(Math.max(0, x), v.out - 0.3);
  if (k === 'out') v.out = Math.max(Math.min(v.dur, x), v.in + 0.3);
  renderVoice(); changed(true);
});
$('#vo').addEventListener('click', (e) => {
  const b = e.target.closest('button[data-va]'), v = st.vo; if (!b || !v) return;
  if (b.dataset.va === 'rm') { st.vo = null; renderVoice(); renderSubs(); changed(true); return; }
  if (b.dataset.va === 'here') { v.at = t; renderVoice(); changed(true); return; }
  if (b.dataset.va === 'subs') transcribe(v);
});
$('#voPick').addEventListener('change', (e) => { if (e.target.files[0]) setVoice(e.target.files[0]); e.target.value = ''; });

// ---------- plan / audio ----------
function changed(audio) {
  plan = buildPlan(st, trackById(st.musicId));
  const words = planWords(plan).map((w) => ({ ...w, text: st.mask ? w.text.replace(SWEARS, (m) => m[0] + '*'.repeat(m.length - 1)) : w.text }));
  st.subGroups = subGroups(words);
  st.endAt = st.endCard ? plan.endAt : 0;
  if (document.activeElement !== $('#endLen')) $('#endLen').value = (st.endCard && plan.T ? plan.T - plan.endAt : endLenOf(st)).toFixed(1);
  if (t > plan.T) t = 0;
  if (audio) { dirtyAudio = true; scheduleMix(); }
  save();
  renderPost();
  drawTimeline();
  lastDraw = -1;
}

let mixTimer = 0;
function scheduleMix() {
  clearTimeout(mixTimer);
  mixTimer = setTimeout(async () => {
    const id = Symbol();
    mixing = id;
    const m = await buf(st.musicOn ? st.musicId : '');
    const out = plan.T > 0 ? await mixAudio(st, plan, m) : null;
    if (mixing !== id) return;
    mix = out; dirtyAudio = false;
    if (playing) startAudio();
    drawTimeline();
  }, 250);
}

function startAudio() {
  stopAudio();
  if (!mix) return;
  ac = ac || new AudioContext();
  node = ac.createBufferSource();
  node.buffer = mix;
  node.connect(ac.destination);
  node.start(0, Math.min(t, mix.duration - 0.01));
}
function stopAudio() { if (node) { try { node.stop(); } catch (e) { /* stopped */ } node.disconnect(); node = null; } }

// ---------- transport ----------
function play() {
  if (!plan.T) return;
  if (t >= plan.T - 0.05) t = 0;
  playing = true;
  if (tapOn) tapStart();
  t0wall = performance.now() - t * 1000;
  if (ac && ac.state === 'suspended') ac.resume();
  startAudio();
  $('#play').textContent = 'Pause';
}
function pause() {
  playing = false;
  stopAudio();
  for (const c of st.clips) if (c.pv) c.pv.pause();
  $('#play').textContent = 'Play';
}
function seekTo(x) { t = Math.min(Math.max(0, x), Math.max(0, plan.T - 0.001)); if (playing) { t0wall = performance.now() - t * 1000; startAudio(); } lastDraw = -1; }

function frame() {
  if (playing) {
    t = (performance.now() - t0wall) / 1000;
    if (t >= plan.T) { t = plan.T; pause(); }
  }
  const seg = segAt(plan, t);
  let src = null;
  if (seg && seg.clip && seg.clip.pv) {
    const v = seg.clip.pv, want = srcTime(seg, t);
    if (playing && seg.kind === 'clip') {
      if (v.paused) v.play().catch(() => {});
      if (Math.abs(v.currentTime - want) > 0.15) v.currentTime = want;
    } else {
      if (!v.paused) v.pause();
      if (Math.abs(v.currentTime - want) > 0.03 && !v.seeking) v.currentTime = want;
    }
    for (const c of st.clips) if (c.pv && c.pv !== v && !c.pv.paused) c.pv.pause();
    src = v.readyState >= 2 ? v : null;
  }
  const [W, H] = SIZES[st.format];
  if (cv.width !== W || cv.height !== H) { cv.width = W; cv.height = H; lastFrame.width = W; lastFrame.height = H; lastDraw = -1; }
  const waiting = seg && seg.clip && seg.clip.pv && (!src || src.seeking);
  if (playing || (lastDraw !== t && lastDraw !== -2) || (lastDraw === -2 && !waiting)) {
    drawFrame(ctx, st, src, seg, t, lastFrame);
    // paused on a frame the video is still seeking to: draw again once it arrives
    lastDraw = playing ? -1 : waiting ? -2 : t;
    if (!plan.T) emptyStage();
  }
  $('#time').textContent = fmtT(t) + ' / ' + fmtT(plan.T);
  drawHead();
  drawCap();
  requestAnimationFrame(frame);
}

function emptyStage() {
  const [W, H] = SIZES[st.format];
  ctx.fillStyle = '#0e0f0f'; ctx.fillRect(0, 0, W, H);
  ctx.fillStyle = '#6f6b60'; ctx.font = '600 44px "Archivo Narrow"'; ctx.textAlign = 'center'; ctx.textBaseline = 'middle';
  ctx.fillText(st.template === 'notes' ? 'Write the update lines on the right' : 'Drop a clip here', W / 2, H / 2);
}

// ---------- timeline ----------
const tl = $('#tl'), tlx = tl.getContext('2d');
const TL = { pad: 10, rows: { clips: [18, 40], subs: [64, 18], music: [88, 34], voice: [132, 24] } };
const px = (x) => TL.pad + (x / Math.max(plan.T, 1)) * (tl.width - 2 * TL.pad);
const tx = (p) => ((p - TL.pad) / (tl.width - 2 * TL.pad)) * Math.max(plan.T, 1);

function drawTimeline() {
  const dpr = window.devicePixelRatio || 1;
  const TH = tlH(), w = tl.clientWidth * dpr, h = TH * dpr;
  if (tl.style.height !== TH + 'px') tl.style.height = TH + 'px';
  if (tl.width !== w || tl.height !== h) { tl.width = w; tl.height = h; }
  tlx.setTransform(dpr, 0, 0, dpr, 0, 0);
  const W = tl.clientWidth;
  tlx.clearRect(0, 0, W, TH);
  if (!plan.T) return;
  // While a clip edge is dragged the timeline keeps the scale and layout it had when the drag began, so the edge stays under the
  // pointer and only the dragged side moves; the part being cut off is shown dimmed. It settles when the drag ends.
  const F = drag && drag.frozen, TT = F ? F.T : plan.T;
  const X = (x) => TL.pad + (x / TT) * (W - 2 * TL.pad);
  // ruler
  tlx.fillStyle = '#6f6b60'; tlx.font = '11px "Archivo Narrow"'; tlx.textBaseline = 'top';
  const step = TT > 60 ? 10 : TT > 20 ? 5 : 1;
  for (let s = 0; s <= TT; s += step) { tlx.fillRect(X(s), 0, 1, 6); tlx.fillText(s + 's', X(s) + 3, 1); }
  // segments
  for (const sg of F ? F.segs : plan.segs) {
    if (sg.kind === 'end' && plan.lastEnd != null) continue; // drawn below as the end card box
    let a = X(sg.t0), b = X(sg.t1);
    const dragged = F && sg.clip === drag.c && sg.kind === 'clip';
    if (dragged) {
      const was = [a, b];
      if (drag.kind === 'in') a = X(sg.t0 + (drag.c.in - drag.base)); else b = X(sg.t1 + (drag.c.out - drag.base));
      // the part being cut off
      tlx.fillStyle = 'rgba(255,255,255,.10)'; tlx.strokeStyle = 'rgba(255,255,255,.35)'; tlx.setLineDash([4, 4]); tlx.lineWidth = 1;
      if (a > was[0]) { tlx.fillRect(was[0] + 1, 18, a - was[0], 40); tlx.strokeRect(was[0] + 1.5, 18.5, a - was[0] - 1, 39); }
      if (b < was[1]) { tlx.fillRect(b, 18, was[1] - b - 1, 40); tlx.strokeRect(b + 0.5, 18.5, was[1] - b - 2, 39); }
      tlx.setLineDash([]);
    }
    tlx.fillStyle = sg.kind === 'clip' ? '#2a2620' : sg.kind === 'end' ? '#3a2f18' : '#22262a';
    tlx.fillRect(a + 1, 18, Math.max(2, b - a - 2), 40);
    tlx.fillStyle = sg.kind === 'end' ? '#e8c46a' : '#e6dfcf';
    tlx.font = '600 12px "Archivo Narrow"';
    const label = sg.kind === 'clip' ? sg.clip.name : sg.kind === 'end' ? 'END CARD' : sg.text;
    tlx.save(); tlx.beginPath(); tlx.rect(a + 1, 18, Math.max(2, b - a - 2), 40); tlx.clip();
    tlx.fillText(label, a + 6, 24);
    tlx.restore();
    if (sg.kind === 'clip' && st.template !== 'notes') {
      // trim handles: wider and white on the one under the pointer or being dragged
      const hot = (side) => (dragged && drag.kind === side) || (!drag && tlHover && tlHover.c === sg.clip && tlHover.kind === side);
      for (const [side, x] of [['in', a + 1], ['out', b - 4]]) {
        const on = hot(side);
        tlx.fillStyle = on ? '#fff' : '#e8c46a';
        tlx.fillRect(on ? x - 2 : x, on ? 16 : 18, on ? 7 : 3, on ? 44 : 40);
      }
      if (dragged) {
        const c = drag.c, x = drag.kind === 'in' ? a : b;
        tlx.fillStyle = '#fff'; tlx.font = '600 11px "Archivo Narrow"'; tlx.textAlign = drag.kind === 'in' ? 'left' : 'right';
        tlx.fillText((c.out - c.in).toFixed(1) + ' s', drag.kind === 'in' ? x + 8 : x - 8, 44);
        tlx.textAlign = 'left';
      }
    }
  }
  // end card box: drag it to play over the end of the last clip or after it
  const eb = endBox();
  const endKind = (h) => h && /^end/.test(h.kind);
  if (eb && (!F || endKind(drag))) {
    const a = X(eb.a), b = X(eb.b), hot = endKind(drag) || (!drag && endKind(tlHover));
    tlx.fillStyle = hot ? 'rgba(232,196,106,.45)' : 'rgba(232,196,106,.28)'; tlx.fillRect(a, 38, b - a - 2, 20);
    tlx.strokeStyle = hot ? '#fff' : '#e8c46a'; tlx.lineWidth = 1; tlx.strokeRect(a + 0.5, 38.5, b - a - 3, 19);
    tlx.fillStyle = hot ? '#fff' : '#e8c46a'; tlx.font = '600 11px "Archivo Narrow"';
    const note = 'END CARD ' + (eb.b - eb.a).toFixed(1) + ' s' + (eb.a >= plan.lastEnd - 1e-3 ? ' (after clip)' : '');
    tlx.save(); tlx.beginPath(); tlx.rect(a, 38, b - a - 2, 20); tlx.clip(); tlx.fillText(note, a + 7, 43); tlx.restore();
    // edge handles: left = when it starts, right = how long it runs
    const edge = drag ? drag.kind : tlHover && tlHover.kind;
    tlx.fillStyle = edge === 'endL' ? '#fff' : '#e8c46a'; tlx.fillRect(a, 38, edge === 'endL' ? 4 : 3, 20);
    tlx.fillStyle = edge === 'endR' ? '#fff' : '#e8c46a'; tlx.fillRect(b - (edge === 'endR' ? 6 : 5), 38, edge === 'endR' ? 4 : 3, 20);
  }
  // subtitles
  for (const g of F ? [] : st.subGroups || []) {
    tlx.fillStyle = 'rgba(232,196,106,.35)';
    tlx.fillRect(X(g.t0), 64, Math.max(2, X(g.t1) - X(g.t0) - 1), 18);
  }
  // music waveform + beats
  if (mix) {
    const d = mix.getChannelData(0), n = Math.floor(W - 2 * TL.pad), per = Math.max(1, Math.floor(d.length / n));
    tlx.fillStyle = '#5b5446';
    for (let i = 0; i < n; i++) {
      let m = 0;
      for (let k = i * per; k < (i + 1) * per && k < d.length; k += 16) m = Math.max(m, Math.abs(d[k]));
      const hh = Math.min(16, m * 30);
      tlx.fillRect(TL.pad + i, 105 - hh, 1, hh * 2);
    }
  }
  const tr = trackById(st.musicId);
  if (tr && tr.beats && st.musicOn) {
    tlx.fillStyle = 'rgba(232,196,106,.5)';
    tr.beats.forEach((b, i) => { const o = b - st.musicOffset; if (o > 0 && o < TT) tlx.fillRect(X(o), i % 4 ? 120 : 116, 1, i % 4 ? 4 : 8); });
  }
  // voiceover row
  const vo = plan.vo;
  if (st.vo && st.vo.audio) {
    const [y0, hh] = TL.rows.voice;
    tlx.fillStyle = '#6f6b60'; tlx.font = '10px "Archivo Narrow"'; tlx.fillText('VOICE', 4, y0 + hh - 10);
  }
  if (vo) {
    const [y0, hh] = TL.rows.voice, a = X(vo.t0), b = X(vo.t1), v = vo.v, edge = drag ? drag.kind : tlHover && tlHover.kind;
    const hot = /^vo/.test(edge || '');
    tlx.fillStyle = hot ? '#2f4552' : '#26363f'; tlx.fillRect(a, y0, Math.max(2, b - a - 1), hh);
    const pk = voPeaks(v), mid = y0 + hh / 2;
    tlx.fillStyle = '#86b9d1';
    for (let x = Math.ceil(a); x < b - 1; x++) {
      const s0 = vo.src0 + ((x - a) / (b - a)) * (vo.t1 - vo.t0), s1 = vo.src0 + ((x + 1 - a) / (b - a)) * (vo.t1 - vo.t0);
      let m = 0; for (let i = Math.floor(s0 * 100); i <= Math.floor(s1 * 100) && i < pk.length; i++) m = Math.max(m, pk[i]);
      const y = Math.min(hh / 2 - 1, m * hh * 0.8 * (st.voVol ?? 1)); tlx.fillRect(x, mid - y, 1, Math.max(1, y * 2));
    }
    tlx.strokeStyle = hot ? '#fff' : '#86b9d1'; tlx.lineWidth = 1; tlx.strokeRect(a + 0.5, y0 + 0.5, Math.max(1, b - a - 2), hh - 1);
    tlx.fillStyle = edge === 'voIn' ? '#fff' : '#86b9d1'; tlx.fillRect(a, y0, edge === 'voIn' ? 4 : 3, hh);
    tlx.fillStyle = edge === 'voOut' ? '#fff' : '#86b9d1'; tlx.fillRect(b - (edge === 'voOut' ? 5 : 4), y0, edge === 'voOut' ? 4 : 3, hh);
    tlx.fillStyle = '#e6dfcf'; tlx.font = '600 11px "Archivo Narrow"';
    tlx.save(); tlx.beginPath(); tlx.rect(a, y0, b - a - 2, hh); tlx.clip(); tlx.fillText(v.name, a + 6, y0 + 2); tlx.restore();
  }
  tlx.fillStyle = '#6f6b60'; tlx.font = '10px "Archivo Narrow"';
  tlx.fillText('SUBTITLES', 4, 66 + 18); tlx.fillText('SOUND', 4, 122);
}
// the timeline gets a voiceover row under the sound when there is one
function tlH() { return st.vo && st.vo.audio ? 160 : 130; }

function drawHead() {
  const el = $('#head');
  if (!plan.T || (drag && drag.frozen)) { el.style.display = 'none'; return; }
  el.style.display = 'block';
  el.style.left = (TL.pad + (t / plan.T) * (tl.clientWidth - 2 * TL.pad)) + 'px';
}

let drag = null, tlHover = null;
// the end card on the timeline: [a, b] in plan time (null when there is none or it cannot move)
function endBox() {
  if (!st.endCard || plan.lastEnd == null) return null;
  return { a: plan.endAt, b: plan.T };
}
// clip edge under the pointer: inside the clip near its start = trim the start, near its end = trim the end
function tlEdge(x, y) {
  const W = tl.clientWidth, X = (v) => TL.pad + (v / plan.T) * (W - 2 * TL.pad);
  const [vy, vh] = TL.rows.voice;
  if (plan.T && plan.vo && y >= vy - 2 && y <= vy + vh + 2) {
    // voiceover: ends trim it (the sound stays where it is), the middle moves it
    const a = X(plan.vo.t0), b = X(plan.vo.t1), z = Math.min(8, (b - a) / 4);
    if (x >= a - 5 && x <= a + z) return { kind: 'voIn' };
    if (x >= b - z - 2 && x <= b + 5) return { kind: 'voOut' };
    if (x >= a && x <= b) return { kind: 'voMove' };
    return null;
  }
  if (!plan.T || y < 14 || y > 62 || st.template === 'notes') return null;
  const eb = endBox();
  if (eb && y >= 38) {
    const a = X(eb.a), b = X(eb.b), z = Math.min(7, (b - a) / 4);
    if (x >= a - 4 && x <= a + z) return { kind: 'endL' };
    if (x >= b - z - 2 && x <= b + 4) return { kind: 'endR' };
    if (x >= a && x <= b) return { kind: 'end' };
  }
  for (const sg of plan.segs) {
    if (sg.kind !== 'clip') continue;
    const a = X(sg.t0), b = X(sg.t1), z = Math.min(12, (b - a) / 3);
    if (x >= a - 6 && x <= a + z) return { kind: 'in', c: sg.clip };
    if (x <= b + 6 && x >= b - z) return { kind: 'out', c: sg.clip };
  }
  return null;
}
tl.addEventListener('pointerdown', (e) => {
  if (!plan.T) return;
  const r = tl.getBoundingClientRect(), x = e.clientX - r.left, y = e.clientY - r.top;
  const W = tl.clientWidth, TT = plan.T;
  const T = (p) => ((p - TL.pad) / (W - 2 * TL.pad)) * TT;
  const h = tlEdge(x, y);
  if (h && h.kind === 'end') {
    // scale fixed at the longest the video can get (card fully after the clip), so the box follows the pointer
    const FT = plan.lastEnd + endLenOf(st), FTx = (p) => ((p - TL.pad) / (W - 2 * TL.pad)) * FT;
    drag = { kind: 'end', base: plan.endAt - plan.lastEnd, x0: x, T: FTx, frozen: { T: FT, segs: plan.segs.filter((s) => s.kind !== 'end').map((s) => ({ ...s })) } };
  } else if (h && (h.kind === 'endL' || h.kind === 'endR')) {
    // left edge: the card ends where it ends, only its start moves; right edge: its start stays, the video gets longer or
    // shorter (room to the right so it can grow)
    const FT = h.kind === 'endR' ? Math.max(plan.T, plan.endAt + END_MAX * 0.5) + 1 : TT, FTx = (p) => ((p - TL.pad) / (W - 2 * TL.pad)) * FT;
    const lastClip = plan.segs.filter((s) => s.kind === 'clip').pop();
    drag = { kind: h.kind, start: plan.endAt, end: plan.T, min0: lastClip ? lastClip.t0 + 0.3 : 0, T: FTx, frozen: { T: FT, segs: plan.segs.filter((s) => s.kind !== 'end').map((s) => ({ ...s })) } };
  } else if (h && /^vo/.test(h.kind)) drag = { kind: h.kind, x0: x, T, base: { at: st.vo.at, in: st.vo.in, out: st.vo.out } };
  else if (h) drag = { ...h, base: h.kind === 'in' ? h.c.in : h.c.out, x0: x, T, frozen: { T: TT, segs: plan.segs.map((s) => ({ ...s })) } };
  else drag = { kind: 'seek', T };
  tl.setPointerCapture(e.pointerId);
  move(e);
});
tl.addEventListener('pointermove', (e) => {
  if (drag) return move(e);
  const r = tl.getBoundingClientRect(), h = tlEdge(e.clientX - r.left, e.clientY - r.top);
  if ((h && h.kind) !== (tlHover && tlHover.kind) || (h && h.c) !== (tlHover && tlHover.c)) { tlHover = h; drawTimeline(); }
  tl.style.cursor = h ? (h.kind === 'end' || h.kind === 'voMove' ? 'grab' : 'ew-resize') : 'pointer';
});
tl.addEventListener('pointerleave', () => { if (tlHover) { tlHover = null; drawTimeline(); } });
tl.addEventListener('pointerup', () => { const d = drag; drag = null; if (d && d.kind !== 'seek') { if (/^end/.test(d.kind)) save(); if (/^vo/.test(d.kind)) renderVoice(); renderClips(); changed(true); } });
function move(e) {
  const r = tl.getBoundingClientRect(), x = e.clientX - r.left;
  if (drag.kind === 'seek') { seekTo(drag.T(x)); return; }
  if (drag.kind === 'end') {
    // snaps to "after the clip" (0) and to the usual spot (its length before the end)
    let off = Math.min(0, drag.base + drag.T(x) - drag.T(drag.x0));
    for (const s of [0, -endLenOf(st)]) if (Math.abs(off - s) < 0.15) off = s;
    st.endOffset = off;
    changed(false);
    seekTo(plan.endAt + 0.05);
    return;
  }
  if (/^vo/.test(drag.kind)) {
    const v = st.vo, b = drag.base, dT = drag.T(x) - drag.T(drag.x0);
    if (drag.kind === 'voMove') { v.at = Math.max(0, Math.min(plan.T - 0.2, b.at + dT)); if (v.at < 0.1) v.at = 0; }
    if (drag.kind === 'voIn') { v.in = Math.min(b.out - 0.3, Math.max(0, b.in - b.at, b.in + dT)); v.at = b.at + (v.in - b.in); }
    if (drag.kind === 'voOut') v.out = Math.max(b.in + 0.3, Math.min(v.dur, b.out + dT));
    changed(false);
    if (plan.vo) seekTo(drag.kind === 'voOut' ? plan.vo.t1 - 0.05 : plan.vo.t0);
    return;
  }
  if (drag.kind === 'endL') {
    let s = Math.min(plan.lastEnd, drag.end - END_MIN, Math.max(drag.min0, drag.end - END_MAX, drag.T(x)));
    if (Math.abs(s - plan.lastEnd) < 0.15) s = Math.min(plan.lastEnd, drag.end - END_MIN);
    st.endOffset = Math.min(0, s - plan.lastEnd);
    st.endLen = drag.end - s;
    changed(false);
    seekTo(plan.endAt + 0.05);
    return;
  }
  if (drag.kind === 'endR') {
    let e = Math.max(plan.lastEnd, drag.start + END_MIN, Math.min(drag.start + END_MAX, drag.T(x)));
    if (Math.abs(e - plan.lastEnd) < 0.15 && plan.lastEnd >= drag.start + END_MIN) e = plan.lastEnd;
    st.endLen = e - drag.start;
    changed(false);
    seekTo(plan.T - 0.05);
    return;
  }
  const dt = drag.T(x) - drag.T(drag.x0), c = drag.c;
  if (drag.kind === 'in') c.in = Math.min(Math.max(0, drag.base + dt), c.out - 0.3);
  else c.out = Math.max(Math.min(c.dur, drag.base + dt), c.in + 0.3);
  changed(false);
  // show the frame at the edge being dragged
  const sg = plan.segs.find((s) => s.clip === c && s.kind === 'clip');
  if (sg) seekTo(drag.kind === 'in' ? sg.t0 : sg.t1 - 0.04);
}

// ---------- subtitles ----------
let worker = null, wid = 0;
const pending = new Map(); // job id -> clip, so two clips can be transcribed at once
function onSubs(e) {
  const m = e.data;
  const all = m.id ? [pending.get(m.id)].filter(Boolean) : [...pending.values()];
  for (const c of all) {
    if (m.type === 'progress') c.subsState = `Downloading the speech model ${Math.round(100 * m.loaded / m.total)}%`;
    else if (m.type === 'ready') c.subsState = 'Model ready (' + m.device + ')';
    else if (m.type === 'working') c.subsState = 'Listening...';
    else if (m.type === 'step') c.subsState = m.text + '...';
    else if (m.type === 'done') {
      pending.delete(m.id);
      // worker times are from the trimmed start of the clip
      c.words = m.words.map((w) => ({ text: w.text, t0: w.t0 + c.in, t1: w.t1 + c.in }));
      c.subsState = !c.words.length ? 'No speech found.' : `${c.words.length} words` + (m.timing === 'exact' ? '' : ' (some timing guessed, check it)');
      if (c.words.length) st.subsOn = true;
      renderSubs(); changed(false); sync();
      if (c === st.vo) renderVoice();
    } else if (m.type === 'error') { for (const [k, v] of pending) if (v === c) pending.delete(k); c.subsState = 'Failed: ' + m.message; }
  }
  renderClips();
  if (st.vo && all.includes(st.vo)) renderVoice();
}
function transcribe(c) {
  if (!c.audio) { c.subsState = 'This clip has no sound.'; renderClips(); return; }
  if (c.out - c.in > 600) { c.subsState = 'Too long to write out (over 10 minutes): trim it first.'; renderClips(); renderVoice(); return; }
  if (!worker) {
    worker = new Worker('social/subs-worker.js', { type: 'module' });
    worker.onmessage = onSubs;
    // a worker that dies (out of memory, blocked download) sends no message: fail every waiting clip instead of hanging
    worker.onerror = (e) => { onSubs({ data: { type: 'error', message: e.message || 'the speech worker stopped' } }); worker = null; };
  }
  const id = ++wid;
  pending.set(id, c);
  c.subsState = 'Loading the speech model (first time ~100 MB)...';
  renderClips(); if (c === st.vo) renderVoice();
  speech16k(c.audio, c.in, c.out).then((audio) => worker.postMessage({ id, audio, language: st.lang, task: st.translate ? 'translate' : 'transcribe' }, [audio.buffer]));
}

function renderSubs() {
  const box = $('#subs-list');
  const rows = [];
  if (st.vo && st.vo.words) st.vo.words.forEach((w, wi) => rows.push({ ci: 'vo', w, wi, tag: 'VO ' }));
  st.clips.forEach((c, ci) => (c.words || []).forEach((w, wi) => rows.push({ c, ci, w, wi, tag: '' })));
  if (!rows.length) { box.innerHTML = '<p class="hint">No subtitles yet. Press Make subtitles on a clip or the voiceover.</p>'; return; }
  box.innerHTML = rows.map(({ ci, w, wi, tag }) => `<div class="sw"><span class="tm">${tag}${fmtT(w.t0)}</span><input data-c="${ci}" data-w="${wi}" value="${esc(w.text)}"><button class="x" data-c="${ci}" data-w="${wi}" title="Remove">×</button></div>`).join('');
}
const wordsOf = (c) => (c === 'vo' ? st.vo.words : st.clips[+c].words);
$('#subs-list').addEventListener('input', (e) => {
  const i = e.target.closest('input'); if (!i) return;
  wordsOf(i.dataset.c)[+i.dataset.w].text = i.value; changed(false);
});
$('#subs-list').addEventListener('click', (e) => {
  const b = e.target.closest('.x'); if (!b) return;
  wordsOf(b.dataset.c).splice(+b.dataset.w, 1); renderSubs(); changed(false);
});

// ---------- caption editor: a zoomed strip under the timeline that follows the playhead ----------
// Top row = caption groups (when each shows), bottom row = words (when each lights up). Everything edits the clip's own words
// (source time) through the ref planWords() hands over, so trims and montages keep the hand timing.
const cap = $('#cap'), capx = cap.getContext('2d');
const CAP = { span: 6, view: 0, pad: 8, g: [8, 26], k: [35, 13], w: [50, 34] }; // rows: captions, caption breaks, words
let capHover = null, capDrag = null, tapOn = false, tapIdx = -1, undo = [];
const capWords = () => (st.subGroups || []).flatMap((g) => g.words);
const capW = () => cap.clientWidth;
const cX = (v) => CAP.pad + ((v - CAP.view) / CAP.span) * (capW() - 2 * CAP.pad);
const cT = (x) => CAP.view + ((x - CAP.pad) / (capW() - 2 * CAP.pad)) * CAP.span;

function snapshot() {
  undo.push(st.clips.map((c) => c.words && c.words.map((w) => ({ ...w }))));
  if (undo.length > 60) undo.shift();
}
function undoCaps() {
  const sn = undo.pop();
  if (!sn) return;
  st.clips.forEach((c, i) => { if (i < sn.length) c.words = sn[i] || null; });
  changed(false); renderSubs();
}
// Once captions are edited by hand the automatic grouping and timing stop: every caption keeps its words, its start and its end.
function freezeGroups() {
  (st.subGroups || []).forEach((g, gi) => {
    g.words.forEach((w, i) => { w.ref.br = gi > 0 && i === 0; });
    const f = g.words[0], l = g.words[g.words.length - 1];
    if (f.ref.gs == null) setRef(f, 'gs', g.t0);
    if (l.ref.ge == null) setRef(l, 'ge', g.t1);
  });
}
const setRef = (w, k, v) => { w.ref[k] = v == null ? null : v - w.off; };

function capView() {
  const s = CAP.span;
  if (playing || t < CAP.view || t > CAP.view + s) CAP.view = Math.max(0, Math.min(t - s * 0.3, Math.max(0, plan.T - s)));
}

// A word is lit from its start until the next word of its caption starts (the last one until the caption goes), same as the video
function spans() {
  const out = [];
  (st.subGroups || []).forEach((g, gi) => g.words.forEach((w, i) => {
    const nx = g.words[i + 1];
    out.push({ w, g, gi, first: i === 0, last: !nx, a: w.t0, b: nx ? nx.t0 : g.t1 });
  }));
  return out;
}

function drawCap() {
  const box = $('#capBox');
  const has = (capWords().length > 0 || st.clips.some((c) => c.ready)) && st.template !== 'notes';
  if (box.hidden === has) { box.hidden = !has; document.body.classList.toggle('has-caps', has); }
  if (!has) return;
  const dpr = window.devicePixelRatio || 1, W = capW(), H = 104;
  if (cap.width !== Math.round(W * dpr) || cap.height !== H * dpr) { cap.width = Math.round(W * dpr); cap.height = H * dpr; }
  capx.setTransform(dpr, 0, 0, dpr, 0, 0);
  capx.clearRect(0, 0, W, H);
  capView();
  capx.fillStyle = '#8a857a'; capx.font = '10px "Archivo Narrow"'; capx.textBaseline = 'bottom';
  for (let s0 = Math.ceil(CAP.view * 2) / 2; s0 <= CAP.view + CAP.span; s0 += 0.5) {
    const x = cX(s0), whole = Math.abs(s0 - Math.round(s0)) < 1e-6;
    capx.fillRect(x, H - (whole ? 10 : 5), 1, whole ? 10 : 5);
    if (whole) capx.fillText(fmtT(s0).replace(/\.0$/, ''), x + 3, H - 1);
  }
  const label = (txt, a, b, y, h, col, font) => {
    capx.save(); capx.beginPath(); capx.rect(a, y, Math.max(0, b - a), h); capx.clip();
    capx.fillStyle = col; capx.font = font; capx.textBaseline = 'middle'; capx.fillText(txt, a + 5, y + h / 2);
    capx.restore();
  };
  // captions: when each one is on screen
  for (const g of st.subGroups) {
    const a = cX(g.t0), b = cX(g.t1);
    if (b < 0 || a > W) continue;
    const on = t >= g.t0 && t < g.t1;
    capx.fillStyle = on ? 'rgba(232,196,106,.30)' : 'rgba(232,196,106,.12)';
    capx.fillRect(a, CAP.g[0], Math.max(3, b - a), CAP.g[1]);
    capx.fillStyle = '#e8c46a';
    capx.fillRect(a, CAP.g[0], 3, CAP.g[1]); capx.fillRect(b - 3, CAP.g[0], 3, CAP.g[1]);
    label(g.words.map((w) => w.text).join(' ').toUpperCase(), a + 3, b - 3, CAP.g[0], CAP.g[1], '#e6dfcf', '600 12px "Archivo Narrow"');
  }
  // words: when each one lights up
  const sp = spans(), tw = capWords()[tapIdx];
  for (const x of sp) {
    const a = cX(x.a), b = cX(x.b);
    if (b < 0 || a > W) continue;
    const lit = t >= x.a && t < x.b;
    capx.fillStyle = lit ? '#e8c46a' : '#2b2a26';
    capx.fillRect(a, CAP.w[0], Math.max(2, b - a - 1), CAP.w[1]);
    capx.fillStyle = x.first ? '#e8c46a' : 'rgba(255,255,255,.35)';
    capx.fillRect(a, CAP.w[0] - (x.first ? 6 : 0), 2, CAP.w[1] + (x.first ? 6 : 0));
    if (tapOn && x.w.ref === (tw && tw.ref)) { capx.strokeStyle = '#fff'; capx.lineWidth = 2; capx.strokeRect(a + 1, CAP.w[0] + 1, Math.max(2, b - a - 3), CAP.w[1] - 2); }
    label(x.w.text, a + 1, b - 1, CAP.w[0], CAP.w[1], lit ? '#111' : '#e6dfcf', '600 13px "Archivo Narrow"');
  }
  // selected item: white outline with grips on both edges
  const sel = selSpan() ? [cX(selSpan().a), cX(selSpan().b), CAP.w] : selGroup() ? [cX(selGroup().t0), cX(selGroup().t1), CAP.g] : null;
  if (sel) {
    const [a, b, [y, h]] = sel;
    capx.strokeStyle = '#fff'; capx.lineWidth = 2; capx.strokeRect(a + 1, y + 1, Math.max(2, b - a - 2), h - 2);
    capx.fillStyle = '#fff'; capx.fillRect(a - 3, y - 2, 6, h + 4); capx.fillRect(b - 3, y - 2, 6, h + 4);
  }
  // caption breaks: a handle at each one, drag it between words to move words from one caption to the next
  const ws = capWords(), brk = breaks();
  const tri = (x, col) => { capx.fillStyle = col; capx.beginPath(); capx.moveTo(x - 6, CAP.k[0]); capx.lineTo(x + 6, CAP.k[0]); capx.lineTo(x, CAP.k[0] + CAP.k[1]); capx.closePath(); capx.fill(); };
  for (const k of brk) { const x = cX(ws[k].t0); if (x > -8 && x < W + 8) { tri(x, '#e8c46a'); capx.fillRect(x - 1, CAP.k[0], 2, CAP.w[0] + CAP.w[1] - CAP.k[0]); } }
  const hv = capDrag ? null : capHover;
  if (hv && hv.kind === 'addbrk') tri(cX(ws[hv.k].t0), 'rgba(232,196,106,.45)');
  capx.fillStyle = '#fff'; capx.fillRect(cX(t) - 1, 0, 2, H - 12);
}

// word indexes where a new caption starts (never 0)
function breaks() {
  const out = [];
  let n = 0;
  for (const g of st.subGroups || []) { if (n) out.push(n); n += g.words.length; }
  return out;
}
// The item last clicked (a word or a caption) is selected: its edges are drawn as big grips and win over anything next to them.
let capSel = null; // { kind: 'w' | 'g', ref } (ref = the word, or the caption's first word)
const selSpan = () => capSel && capSel.kind === 'w' ? spans().find((s) => s.w.ref === capSel.ref) : null;
const selGroup = () => capSel && capSel.kind === 'g' ? (st.subGroups || []).find((g) => g.words[0].ref === capSel.ref) : null;
const zone = (a, b) => Math.max(3, Math.min(8, (b - a) / 4)); // grab distance from an edge: smaller on narrow items

function capHit(x, y) {
  const groups = st.subGroups || [];
  const inG = y >= CAP.g[0] - 2 && y <= CAP.g[0] + CAP.g[1] + 2, inW = y >= CAP.w[0] - 6 && y <= CAP.w[0] + CAP.w[1] + 2;
  // the selected item's edges first, with a wide grab area
  const sg = selGroup(), ss = selSpan();
  if (sg && inG) { if (Math.abs(x - cX(sg.t0)) < 12) return { kind: 'gs', g: sg }; if (Math.abs(x - cX(sg.t1)) < 12) return { kind: 'ge', g: sg }; }
  if (ss && inW) {
    if (Math.abs(x - cX(ss.a)) < 12) return { kind: 'w0', s: ss };
    if (Math.abs(x - cX(ss.b)) < 12) {
      if (ss.last) return { kind: 'ge', g: ss.g };
      const sp = spans(), nx = sp[sp.findIndex((x) => x.w.ref === ss.w.ref) + 1];
      return { kind: 'w0', s: nx };
    }
  }
  if (y >= CAP.k[0] - 3 && y < CAP.w[0] - 1) {
    const ws = capWords(), brk = breaks();
    for (const k of brk) if (Math.abs(x - cX(ws[k].t0)) < 8) return { kind: 'brk', k };
    let best = -1, bd = 1e9;
    for (let k = 1; k < ws.length; k++) { const dd = Math.abs(x - cX(ws[k].t0)); if (dd < bd) { bd = dd; best = k; } }
    if (best > 0 && bd < 24) return { kind: 'addbrk', k: best };
    return { kind: 'seek' };
  }
  if (inG) {
    // where two captions touch, the side the pointer is on decides: inside the right one = its start, inside the left one = its end
    for (const g of groups) {
      const a = cX(g.t0), b = cX(g.t1), z = zone(a, b);
      if (x >= a && x <= a + z) return { kind: 'gs', g };
      if (x <= b && x >= b - z) return { kind: 'ge', g };
    }
    for (const g of groups) {
      const a = cX(g.t0), b = cX(g.t1), z = zone(a, b);
      if (x < a && x >= a - z) return { kind: 'gs', g };
      if (x > b && x <= b + z) return { kind: 'ge', g };
    }
    for (const g of groups) if (x > cX(g.t0) && x < cX(g.t1)) return { kind: 'gmove', g };
  }
  if (inW) {
    const sp = spans();
    for (const s of sp) {
      const a = cX(s.a), b = cX(s.b), z = zone(a, b);
      if (Math.abs(x - a) < z) return { kind: 'w0', s };
      if (s.last && Math.abs(x - b) < z) return { kind: 'ge', g: s.g };
    }
    for (const s of sp) if (x > cX(s.a) && x < cX(s.b)) return { kind: 'wmove', s };
  }
  return { kind: 'seek' };
}
cap.addEventListener('pointermove', (e) => {
  if (capDrag) return capMove(e);
  const r = cap.getBoundingClientRect(), h = capHit(e.clientX - r.left, e.clientY - r.top);
  capHover = h;
  cap.style.cursor = h.kind === 'seek' ? 'default' : h.kind === 'addbrk' ? 'copy' : h.kind.endsWith('move') ? 'grab' : 'ew-resize';
});
cap.addEventListener('pointerleave', () => { capHover = null; });

// Caption breaks. Moving one from word `from` to word `to` moves the words in between to the other caption; the left caption
// stays up until the first word of the right one lights.
function setBreak(ws, k, on) {
  const w = ws[k], pv = ws[k - 1];
  w.ref.br = on;
  setRef(w, 'gs', on ? w.t0 : null);
  setRef(pv, 'ge', on ? w.t0 : null);
}
// Read once everything an edit of caption g needs: values go stale while dragging (changed() rebuilds the caption list).
function beginEdit(h) {
  snapshot(); freezeGroups();
  const groups = st.subGroups, g = h.g || h.s.g, gi = groups.indexOf(g);
  const prevG = groups[gi - 1], nextG = groups[gi + 1];
  const d = {
    kind: h.kind, g, gt0: g.t0, gt1: g.t1, ws: g.words.map((w) => ({ w, t0: w.t0, t1: w.t1 })),
    // a caption can push the one next to it, up to that one's own nearest word
    prevLast: prevG && prevG.words[prevG.words.length - 1], pt1: prevG ? prevG.t1 : 0,
    nextFirst: nextG && nextG.words[0], nt0: nextG ? nextG.t0 : plan.T,
  };
  d.lo = d.prevLast ? d.prevLast.t0 + 0.1 : 0;
  d.hi = d.nextFirst ? d.nextFirst.t0 : plan.T;
  if (h.s) {
    const i = g.words.indexOf(h.s.w);
    Object.assign(d, { i, w: h.s.w, a: h.s.a, b: h.s.b, prev: g.words[i - 1], next: g.words[i + 1] });
  }
  return d;
}
// move an edit by dt seconds from where it started
function applyEdit(d, dt) {
  const clamp = (v, lo, hi) => Math.min(Math.max(v, lo), Math.max(lo, hi)), M = 0.05, G = 0.08;
  const first = d.ws[0], last = d.ws[d.ws.length - 1], n = d.ws.length;
  const pushPrev = (v) => { if (d.prevLast) setRef(d.prevLast, 'ge', Math.min(d.pt1, v)); };
  const pushNext = (v) => { if (d.nextFirst) setRef(d.nextFirst, 'gs', Math.max(d.nt0, v)); };
  if (d.kind === 'gs') {
    // caption appears: words that would light up before it move along
    const v = clamp(d.gt0 + dt, d.lo, d.gt1 - G * n);
    setRef(first.w, 'gs', v); pushPrev(v);
    let at = v;
    d.ws.forEach((b, i) => { const nt = Math.max(b.t0, i ? at + G : v); setRef(b.w, 't0', nt); setRef(b.w, 't1', Math.max(b.t1, nt + M)); at = nt; });
  } else if (d.kind === 'ge') {
    // caption goes: words that would light up after it move back
    const v = clamp(d.gt1 + dt, d.gt0 + G * n, d.hi);
    setRef(last.w, 'ge', v); pushNext(v);
    let at = v;
    for (let i = n - 1; i >= 0; i--) { const b = d.ws[i], nt = Math.min(b.t0, at - G); setRef(b.w, 't0', nt); setRef(b.w, 't1', Math.min(b.t1, at)); at = nt; }
  } else if (d.kind === 'gmove') {
    const k = clamp(dt, d.lo - d.gt0, d.hi - d.gt1);
    for (const b of d.ws) { setRef(b.w, 't0', b.t0 + k); setRef(b.w, 't1', b.t1 + k); }
    setRef(first.w, 'gs', d.gt0 + k); setRef(last.w, 'ge', d.gt1 + k);
    pushPrev(d.gt0 + k); pushNext(d.gt1 + k);
  } else if (d.kind === 'w0') {
    // the line between two words: the word on the right lights up from here
    const v = clamp(d.a + dt, d.prev ? d.prev.t0 + M : d.lo, d.b - M);
    setRef(d.w, 't0', v);
    if (d.prev) setRef(d.prev, 't1', v);
    else { setRef(d.w, 'gs', Math.min(d.gt0, v)); pushPrev(Math.min(d.gt0, v)); } // first word earlier than the caption: the caption comes with it
  } else if (d.kind === 'wmove') {
    // slide the word: its start and its end (the next word's start, or the caption end) move together
    const lo = (d.prev ? d.prev.t0 + M : d.lo) - d.a;
    const hi = (d.next ? (d.ws[d.i + 2] ? d.ws[d.i + 2].t0 : d.gt1) - M : d.hi) - d.b;
    const k = clamp(dt, lo, hi);
    setRef(d.w, 't0', d.a + k); setRef(d.w, 't1', d.b + k);
    if (d.prev) setRef(d.prev, 't1', d.a + k);
    else { setRef(d.w, 'gs', Math.min(d.gt0, d.a + k)); pushPrev(Math.min(d.gt0, d.a + k)); }
    if (d.next) setRef(d.next, 't0', d.b + k);
    else { setRef(d.w, 'ge', Math.max(d.gt1, d.b + k)); pushNext(Math.max(d.gt1, d.b + k)); }
  }
  changed(false);
}

cap.addEventListener('pointerdown', (e) => {
  const r = cap.getBoundingClientRect(), x = e.clientX - r.left, y = e.clientY - r.top;
  const h = capHit(x, y);
  capDrag = { ...h, x0: x, moved: false };
  if (h.kind === 'brk' || h.kind === 'addbrk') {
    snapshot(); freezeGroups();
    const ws = capWords(), brk = breaks().filter((k) => k !== h.k);
    if (h.kind === 'addbrk') { setBreak(ws, h.k, true); changed(false); }
    const below = brk.filter((k) => k < h.k), above = brk.filter((k) => k > h.k);
    Object.assign(capDrag, { kind: 'brk', added: h.kind === 'addbrk', ws, cur: h.k,
      klo: below.length ? below[below.length - 1] + 1 : 1, khi: above.length ? above[0] - 1 : ws.length - 1 });
  } else if (h.kind !== 'seek') {
    Object.assign(capDrag, beginEdit(h), { x0: x, moved: false });
    // grabbing a word or a caption selects it
    if (h.s) capSel = { kind: 'w', ref: h.s.w.ref };
    else if (h.kind === 'gmove' || !selSpan()) capSel = { kind: 'g', ref: h.g.words[0].ref };
  } else capSel = null;
  cap.setPointerCapture(e.pointerId);
  if (h.kind === 'seek') capMove(e);
});
cap.addEventListener('pointerup', () => {
  const d = capDrag;
  capDrag = null;
  if (!d || d.kind === 'seek') return;
  if (d.kind === 'brk') { if (!d.moved && !d.added) undo.pop(); renderSubs(); return; }
  if (!d.moved) { undo.pop(); if (d.kind.endsWith('move')) seekTo(d.w ? d.a : d.gt0); return; } // a click selects and jumps there
  renderSubs();
});
cap.addEventListener('dblclick', (e) => {
  const r = cap.getBoundingClientRect(), y = e.clientY - r.top, h = capHit(e.clientX - r.left, y);
  if (h.g && !h.s && y <= CAP.g[0] + CAP.g[1] + 2) { editCaption(h.g); return; }
  if (h.kind === 'brk') { snapshot(); freezeGroups(); setBreak(capWords(), h.k, false); changed(false); renderSubs(); return; }
  if (!h.s || (h.s.first && h.s.gi === 0)) return;
  snapshot(); freezeGroups();
  const g = h.s.g, gi = h.s.gi, i = g.words.indexOf(h.s.w);
  if (h.s.first) {
    // join to the caption before: it now runs to the end of this one
    const pg = st.subGroups[gi - 1];
    setRef(pg.words[pg.words.length - 1], 'ge', null);
    setRef(h.s.w, 'gs', null);
    h.s.w.ref.br = false;
  } else {
    // split: the new caption starts when this word lights up, the old one ends there
    setRef(g.words[i - 1], 'ge', h.s.w.t0);
    setRef(h.s.w, 'gs', h.s.w.t0);
    h.s.w.ref.br = true;
  }
  changed(false); renderSubs();
});
function capMove(e) {
  const r = cap.getBoundingClientRect(), x = e.clientX - r.left, T = cT(x), d = capDrag;
  if (d.kind === 'seek') { seekTo(T); return; }
  if (Math.abs(x - d.x0) > 2) d.moved = true;
  if (d.kind === 'brk') {
    let best = d.cur, bd = 1e9;
    for (let k = d.klo; k <= d.khi; k++) { const dd = Math.abs(x - cX(d.ws[k].t0)); if (dd < bd) { bd = dd; best = k; } }
    if (best !== d.cur) { setBreak(d.ws, d.cur, false); setBreak(d.ws, best, true); d.cur = best; changed(false); }
    return;
  }
  if (d.moved) applyEdit(d, T - cT(d.x0));
}

// [ and ] = the selected word or caption starts / ends at the playhead
function edgeAtPlayhead(end) {
  const ss = selSpan(), sg = selGroup();
  if (!ss && !sg) return false;
  let h;
  if (sg) h = { kind: end ? 'ge' : 'gs', g: sg };
  else if (!end) h = { kind: 'w0', s: ss };
  else if (ss.last) h = { kind: 'ge', g: ss.g };
  else { const sp = spans(); h = { kind: 'w0', s: sp[sp.findIndex((x) => x.w.ref === ss.w.ref) + 1] }; }
  const d = beginEdit(h);
  applyEdit(d, t - (h.kind === 'w0' ? d.a : h.kind === 'gs' ? d.gt0 : d.gt1));
  renderSubs();
  return true;
}

// Tap timing: play, press K (or the button) as each word is said; that word lights up from that moment
function tapStart() {
  const words = capWords();
  tapIdx = words.findIndex((w) => w.t0 >= t - 0.05);
  if (tapIdx < 0) tapIdx = words.length;
  tapMsgSet();
}
function tapMsgSet() {
  const w = capWords()[tapIdx];
  $('#tapMsg').textContent = !tapOn ? '' : w ? `Play, then press K when you hear "${w.text}"` : 'All words timed. Press Tap timing to stop.';
}
function tap() {
  if (!tapOn) return;
  const words = capWords(), w = words[tapIdx];
  if (!w) return;
  snapshot();
  freezeGroups();
  const T = t;
  const prev = words[tapIdx - 1];
  if (prev && prev.t1 > T) setRef(prev, 't1', Math.max(prev.t0 + 0.05, T));
  if (prev && prev.t0 >= T) setRef(prev, 't0', T - 0.1);
  setRef(w, 't0', T); setRef(w, 't1', T + 0.4);
  // the caption comes up with its first tapped word and goes a moment after its last one
  const g = (st.subGroups || []).find((x) => x.words.some((y) => y.ref === w.ref));
  if (g && g.words[0].ref === w.ref) setRef(w, 'gs', null);
  if (g && g.words[g.words.length - 1].ref === w.ref) setRef(w, 'ge', null);
  if (prev && g && g.words[0].ref === w.ref) { const pg = st.subGroups[st.subGroups.indexOf(g) - 1]; if (pg && pg.t1 > T) setRef(pg.words[pg.words.length - 1], 'ge', T); }
  // words after it that now start too early move along behind it (they get tapped next)
  let edge = T + 0.4;
  for (let j = tapIdx + 1; j < words.length && words[j].t0 < edge; j++) { setRef(words[j], 't0', edge); setRef(words[j], 't1', edge + 0.3); edge += 0.3; }
  const ng = g && st.subGroups[st.subGroups.indexOf(g) + 1];
  if (ng && ng.t0 < T + 0.4) setRef(ng.words[0], 'gs', null); // the next caption must not cover the word just tapped
  tapIdx++;
  changed(false);
  tapMsgSet();
}
$('#tap').addEventListener('click', (e) => {
  e.currentTarget.blur(); // Space must play, not press the button again
  tapOn = !tapOn;
  $('#tap').classList.toggle('on', tapOn);
  if (tapOn) tapStart(); else tapMsgSet();
});
$('#capUndo').addEventListener('click', undoCaps);

// ---------- caption text: Add caption, double-click a caption to type its words ----------
const capEd = $('#capEdit');
let capJob = null; // { mode: 'add', seg, a, b } or { mode: 'edit', ws (the caption's words), t1 }
const capMsg = (m) => { $('#tapMsg').textContent = m; setTimeout(() => { if ($('#tapMsg').textContent === m) tapMsgSet(); }, 4000); };
function openCapEdit(job, a, b, text) {
  if (playing) pause();
  capJob = job;
  const W = capW(), w = Math.min(W, Math.max(220, cX(b) - cX(a)));
  const x = Math.min(Math.max(0, cX(a)), W - w);
  capEd.style.left = cap.offsetLeft + x + 'px';
  capEd.style.top = cap.offsetTop + CAP.g[0] - 2 + 'px';
  capEd.style.width = w + 'px';
  capEd.value = text; capEd.hidden = false; capEd.focus(); capEd.select();
}
// the list a word lives in: a clip's words or the voiceover's
const ownerOf = (w) => (st.vo && st.vo.words && st.vo.words.includes(w) ? st.vo.words : (st.clips.find((c) => c.words && c.words.includes(w)) || {}).words);
// new words spread evenly from a to b (output time), stored in source time (output - off)
// (br false: the typed words stay one caption, no automatic 3-word split)
const spread = (texts, a, b, off) => texts.map((text, i) => ({ text, t0: a + (i * (b - a)) / texts.length - off, t1: a + ((i + 1) * (b - a)) / texts.length - off, br: false }));
function addCaption() {
  const seg = segAt(plan, t);
  if (!seg || seg.kind !== 'clip' || !seg.clip || t >= seg.t1) { capMsg('Move the playhead over a clip first.'); return; }
  const groups = st.subGroups || [];
  let a = t;
  const over = groups.find((g) => a >= g.t0 && a < g.t1);
  if (over) a = over.t1; // on a caption: the new one goes right after it
  const nx = groups.find((g) => g.t0 > a + 0.001);
  const b = Math.min(a + 1.5, nx ? nx.t0 : Infinity, seg.t1);
  if (b - a < 0.3) { capMsg('No room here: move the playhead to a gap between captions.'); return; }
  CAP.view = Math.max(0, Math.min(CAP.view, a - 0.2)); if (b > CAP.view + CAP.span) CAP.view = Math.max(0, b + 0.2 - CAP.span);
  drawCap();
  openCapEdit({ mode: 'add', seg, a, b }, a, b, '');
}
function editCaption(g) {
  openCapEdit({ mode: 'edit', ws: g.words.slice(), t1: g.t1 }, g.t0, g.t1, g.words.map((w) => w.text).join(' '));
}
function commitCapEdit() {
  const job = capJob;
  capJob = null; capEd.hidden = true;
  if (!job) return;
  const texts = capEd.value.split(/\s+/).filter(Boolean);
  if (job.mode === 'add') {
    if (!texts.length) return;
    snapshot(); freezeGroups();
    const { seg, a, b } = job, c = seg.clip, off = seg.t0 - seg.src0;
    const nw = spread(texts, a, b, off);
    nw[0].br = true; nw[0].gs = a - off; nw[nw.length - 1].ge = b - off;
    // the caption after it starts its own (the very first caption has no break mark of its own)
    const nf = (st.subGroups || []).find((g) => g.t0 >= b - 0.001);
    if (nf) nf.words[0].ref.br = true;
    c.words = (c.words || []).concat(nw).sort((x, y) => x.t0 - y.t0);
    capSel = { kind: 'g', ref: nw[0] };
    if (!st.subsOn) { st.subsOn = true; sync(); }
    changed(false); renderSubs(); seekTo(a);
    return;
  }
  const ws = job.ws, refs = ws.map((w) => w.ref);
  if (texts.join(' ') === refs.map((w) => w.text).join(' ')) return;
  snapshot(); freezeGroups();
  const arr = ownerOf(refs[0]);
  if (!texts.length) {
    // empty = the caption goes
    for (const w of refs) { const l = ownerOf(w); if (l) l.splice(l.indexOf(w), 1); }
    capSel = null;
  } else if (texts.length === refs.length) {
    refs.forEach((w, i) => { w.text = texts[i]; }); // same words count: every word keeps its timing
  } else if (arr && refs.every((w) => ownerOf(w) === arr)) {
    // other words count: spread them over the caption, which keeps its start and end
    const f = refs[0], l = refs[refs.length - 1];
    const nw = spread(texts, ws[0].t0, job.t1, ws[0].off);
    nw[0].br = f.br; nw[0].gs = f.gs; nw[nw.length - 1].ge = l.ge;
    for (const w of refs) arr.splice(arr.indexOf(w), 1);
    arr.push(...nw); arr.sort((x, y) => x.t0 - y.t0);
    capSel = { kind: 'g', ref: nw[0] };
  } else {
    // caption over two clips: keep its words, put the new text on them in order (the last one takes the rest)
    refs.forEach((w, i) => { w.text = i < refs.length - 1 ? texts[i] || '' : texts.slice(i).join(' '); });
  }
  changed(false); renderSubs();
}
capEd.addEventListener('keydown', (e) => {
  if (e.key === 'Enter') { e.preventDefault(); commitCapEdit(); }
  if (e.key === 'Escape') { e.preventDefault(); capJob = null; capEd.hidden = true; }
});
capEd.addEventListener('blur', commitCapEdit);
$('#capAdd').addEventListener('click', (e) => { e.currentTarget.blur(); addCaption(); });
$('#capIn').addEventListener('click', () => { CAP.span = Math.max(2, CAP.span / 1.5); });
$('#capOut').addEventListener('click', () => { CAP.span = Math.min(30, CAP.span * 1.5); });
cap.addEventListener('wheel', (e) => { e.preventDefault(); CAP.span = Math.min(30, Math.max(2, CAP.span * (e.deltaY > 0 ? 1.15 : 1 / 1.15))); }, { passive: false });
window.addEventListener('resize', drawCap);

// ---------- right panel ----------
function renderClips() {
  const box = $('#clips');
  if (!st.clips.length) { box.innerHTML = '<p class="hint">Drop clips from Discord here, or pick files.</p>'; return; }
  box.innerHTML = st.clips.map((c, i) => `<div class="clip${c.ready ? '' : ' wait'}">
    <div class="ct"><b>${esc(c.name)}</b><span>${c.ready ? fmtT(c.out - c.in) + ' of ' + fmtT(c.dur) : esc(c.note || 'reading...')}</span></div>
    <div class="cr">
      <label>In <input type="number" step="0.1" min="0" data-i="${i}" data-k="in" value="${c.in.toFixed(1)}"></label>
      <label>Out <input type="number" step="0.1" min="0" data-i="${i}" data-k="out" value="${c.out.toFixed(1)}"></label>
      <button data-i="${i}" data-a="inhere" title="Set the start to the playhead">[ here</button>
      <button data-i="${i}" data-a="outhere" title="Set the end to the playhead">here ]</button>
    </div>
    <div class="cr">
      <button data-i="${i}" data-a="subs" class="gold">Make subtitles</button>
      <span class="st">${esc(c.subsState || '')}</span>
      <span class="sp"></span>
      ${i ? `<button data-i="${i}" data-a="up" title="Move up">↑</button>` : ''}
      <button data-i="${i}" data-a="rm" title="Remove">Remove</button>
    </div></div>`).join('');
}
$('#clips').addEventListener('change', (e) => {
  const inp = e.target.closest('input[data-k]'); if (!inp) return;
  const c = st.clips[+inp.dataset.i], v = parseFloat(inp.value) || 0;
  if (inp.dataset.k === 'in') c.in = Math.min(Math.max(0, v), c.out - 0.3); else c.out = Math.max(Math.min(c.dur, v), c.in + 0.3);
  renderClips(); changed(true);
});
$('#clips').addEventListener('click', (e) => {
  const b = e.target.closest('button[data-a]'); if (!b) return;
  const i = +b.dataset.i, c = st.clips[i], a = b.dataset.a;
  const seg = segAt(plan, t);
  const here = seg && seg.clip === c ? srcTime(seg, t) : null;
  if (a === 'rm') { st.clips.splice(i, 1); URL.revokeObjectURL(c.url); }
  if (a === 'up') { st.clips.splice(i - 1, 0, st.clips.splice(i, 1)[0]); }
  if (a === 'inhere' && here != null) c.in = Math.min(here, c.out - 0.3);
  if (a === 'outhere' && here != null) c.out = Math.max(here, c.in + 0.3);
  if (a === 'subs') {
    // the voiceover is written out too (first, so its lines win over the game sound where both talk)
    if (st.vo && st.vo.audio && !st.vo.words && ![...pending.values()].includes(st.vo)) transcribe(st.vo);
    transcribe(c); return;
  }
  renderClips(); renderSubs(); changed(true);
});

function renderMusic() {
  const box = $('#music');
  const moods = ['combat', 'tense', 'emotional', 'calm'];
  if (!TRACKS.length) { box.innerHTML = '<p class="hint">No music on this server yet.</p>'; return; }
  box.innerHTML = moods.map((m) => {
    const list = TRACKS.filter((x) => x.mood === m);
    if (!list.length) return '';
    return `<div class="mood"><h4>${m}</h4>${list.map((x) => `<button class="trk${x.id === st.musicId ? ' on' : ''}" data-id="${x.id}"><span class="pv" data-pv="${x.id}" title="Listen">▶</span>${esc(x.title)}<em>${x.bpm ? Math.round(x.bpm) + ' bpm · ' : ''}${Math.round(x.dur)}s</em></button>`).join('')}</div>`;
  }).join('');
}
let pvNode = null, pvId = '';
$('#music').addEventListener('click', async (e) => {
  const pv = e.target.closest('[data-pv]');
  if (pv) {
    e.stopPropagation();
    ac = ac || new AudioContext();
    if (pvNode) { pvNode.stop(); pvNode = null; if (pvId === pv.dataset.pv) { pvId = ''; return; } }
    pvId = pv.dataset.pv;
    const b = await buf(pvId);
    pvNode = ac.createBufferSource(); pvNode.buffer = b;
    const g = ac.createGain(); g.gain.value = 0.6;
    pvNode.connect(g).connect(ac.destination); pvNode.start(0, 0); pvNode.stop(ac.currentTime + 15);
    return;
  }
  const b = e.target.closest('.trk'); if (!b) return;
  st.musicId = b.dataset.id; st.musicOffset = 0; st.musicOn = true; $('#musicOn').checked = true;
  renderMusic(); changed(true);
});

function renderPost() {
  const caps = captions(st);
  const cur = $('#post-tabs .on');
  const k = cur ? cur.dataset.p : 'tiktok';
  const ta = $('#post-text');
  if (!st.post || typeof st.post !== 'object') st.post = {};
  if (document.activeElement !== ta) ta.value = st.post[k] != null ? st.post[k] : caps[k];
}
const postKey = () => { const cur = $('#post-tabs .on'); return cur ? cur.dataset.p : 'tiktok'; };
// what the team types is kept (through renders, template changes and reloads) until they press Write again
$('#post-text').addEventListener('input', () => { st.post[postKey()] = $('#post-text').value; save(); });
$('#postReset').addEventListener('click', () => { delete st.post[postKey()]; save(); renderPost(); });
$('#post-tabs').innerHTML = PLATFORMS.map(([k, n]) => `<button data-p="${k}"${k === 'tiktok' ? ' class="on"' : ''}>${n}</button>`).join('');
$('#post-tabs').addEventListener('click', (e) => {
  const b = e.target.closest('button'); if (!b) return;
  $('#post-tabs').querySelectorAll('button').forEach((x) => x.classList.toggle('on', x === b));
  $('#post-text').blur(); renderPost();
});
$('#copy').addEventListener('click', async () => {
  try { await navigator.clipboard.writeText($('#post-text').value); $('#copy').textContent = 'Copied'; setTimeout(() => { $('#copy').textContent = 'Copy'; }, 1400); } catch (e) { $('#post-text').select(); }
});

// simple controls: data-bind="key" (checkbox / range / select / text), data-set="key=value" buttons
function bindAll() {
  document.querySelectorAll('[data-bind]').forEach((el) => {
    const k = el.dataset.bind;
    if (el.type === 'checkbox') el.checked = !!st[k]; else el.value = st[k];
    el.addEventListener('input', () => {
      st[k] = el.type === 'checkbox' ? el.checked : el.type === 'range' || el.type === 'number' || el.dataset.num !== undefined ? parseFloat(el.value) : el.value;
      const audio = el.dataset.audio !== undefined;
      changed(audio);
      sync();
    });
  });
  document.querySelectorAll('[data-set]').forEach((b) => b.addEventListener('click', () => {
    const [k, v] = b.dataset.set.split('=');
    st[k] = isNaN(+v) ? v : +v;
    if (k === 'template') { st.kicker = KICKERS[v]; $('#kicker').value = st.kicker; }
    changed(true);
    sync();
  }));
}
// end card length typed in: the card keeps its start, or when it would then end before the clip does, it keeps running to the
// clip's end and starts that many seconds before it
$('#endLen').addEventListener('change', () => {
  const v = Math.min(END_MAX, Math.max(END_MIN, parseFloat($('#endLen').value) || END_LEN));
  st.endLen = v;
  if (plan.lastEnd != null && plan.endAt + v < plan.lastEnd) st.endOffset = -v;
  changed(true);
  seekTo(plan.endAt + 0.05);
});
function sync() {
  $('#endLenRow').hidden = !st.endCard;
  document.querySelectorAll('[data-set]').forEach((b) => { const [k, v] = b.dataset.set.split('='); b.classList.toggle('on', String(st[k]) === v); });
  document.body.dataset.template = st.template;
  $('#cropRow').hidden = !(st.format === '9x16' ? st.frame === 'crop' : false);
  $('#beatRow').hidden = st.template !== 'montage';
  $('#notesBox').hidden = st.template !== 'notes';
  $('#textBox').hidden = st.template === 'notes';
  $('#stage').dataset.format = st.format;
  $('#safe').hidden = !$('#guides').checked;
  const s = SAFE[st.format], [W, H] = SIZES[st.format];
  Object.assign($('#safe').style, { top: (s.top / H * 100) + '%', bottom: ((H - s.bottom) / H * 100) + '%', left: (s.left / W * 100) + '%', right: ((W - s.right) / W * 100) + '%' });
  lastDraw = -1;
}

// patch notes: newest post from the site news
$('#loadNews').addEventListener('click', async () => {
  try {
    const items = await (await fetch('/api/news')).json();
    const n = items[0];
    if (!n) return;
    const lines = [];
    const take = (s) => String(s || '').split('\n').forEach((l) => { const m = l.match(/^\s*[-*•]\s+(.*)/); if (m) lines.push(m[1].replace(/\*\*|__|`/g, '').trim()); });
    take(n.body); take(n.text); (n.sections || []).forEach((sec) => { take(sec.body); (sec.items || []).forEach((it) => lines.push(String(it.text || it).trim())); });
    st.notesTitle = (n.version ? 'Update ' + n.version : n.title || 'Update').toUpperCase();
    st.notes = lines.slice(0, 10).map((l) => (l.length > 70 ? l.slice(0, 67) + '...' : l)).join('\n');
    $('#notesTitle').value = st.notesTitle; $('#notes').value = st.notes;
    changed(true);
  } catch (e) { alert('Could not load the news.'); }
});

// ---------- export ----------
let busy = false, cancel = false;
async function render(fmt) {
  if (busy || !plan.T) return;
  if (!exportSupported()) { $('#exp-msg').textContent = 'Exporting needs Chrome or Edge on a PC.'; return; }
  busy = true; cancel = false; pause();
  const keep = st.format;
  st.format = fmt;
  changed(false);
  const p = buildPlan(st, trackById(st.musicId));
  const words = planWords(p).map((w) => ({ ...w, text: st.mask ? w.text.replace(SWEARS, (m) => m[0] + '*'.repeat(m.length - 1)) : w.text }));
  const snap = { ...st, subGroups: subGroups(words), endAt: st.endCard ? p.endAt : 0 };
  const bar = $('#exp-bar'), msg = $('#exp-msg');
  $('#exp').classList.add('busy');
  msg.textContent = 'Mixing sound...';
  try {
    const audio = await mixAudio(snap, p, await buf(st.musicOn ? st.musicId : ''));
    msg.textContent = 'Rendering... keep this tab open and visible.';
    const t1 = performance.now();
    const blob = await exportVideo(snap, p, audio, (f) => { bar.style.width = (f * 100).toFixed(1) + '%'; }, () => cancel, (m) => { msg.textContent = m; });
    const name = `twelve-weeks-${st.template}-${fmt}-${new Date().toISOString().slice(0, 10)}.mp4`;
    const a = document.createElement('a');
    a.href = URL.createObjectURL(blob); a.download = name; a.textContent = name + ' (' + (blob.size / 1048576).toFixed(1) + ' MB)';
    a.className = 'dl';
    $('#downloads').prepend(a);
    a.click();
    msg.textContent = `Done in ${((performance.now() - t1) / 1000).toFixed(0)} s.`;
  } catch (e) {
    msg.textContent = e.message === 'cancelled' ? 'Stopped.' : 'Failed: ' + e.message;
  }
  st.format = keep; changed(false);
  bar.style.width = '0'; $('#exp').classList.remove('busy');
  busy = false;
}
$('#r916').addEventListener('click', () => render('9x16'));
$('#r169').addEventListener('click', () => render('16x9'));
$('#rstop').addEventListener('click', () => { cancel = true; });

// ---------- wiring ----------
$('#play').addEventListener('click', () => (playing ? pause() : play()));
document.addEventListener('keydown', (e) => {
  if (e.target.closest('input, textarea, select')) return;
  if (e.code === 'Space') { e.preventDefault(); playing ? pause() : play(); }
  if (e.code === 'ArrowLeft') seekTo(t - (e.shiftKey ? 1 : 1 / 30));
  if (e.code === 'ArrowRight') seekTo(t + (e.shiftKey ? 1 : 1 / 30));
  if (e.code === 'KeyK') { e.preventDefault(); tap(); }
  if (e.code === 'BracketLeft' || e.code === 'BracketRight') { if (edgeAtPlayhead(e.code === 'BracketRight')) e.preventDefault(); }
  if (e.code === 'KeyZ' && (e.ctrlKey || e.metaKey)) { e.preventDefault(); undoCaps(); }
});
$('#guides').addEventListener('change', sync);
$('#pick').addEventListener('change', (e) => { addFiles([...e.target.files]); e.target.value = ''; });
const dz = $('#stage');
['dragenter', 'dragover'].forEach((k) => document.addEventListener(k, (e) => { e.preventDefault(); dz.classList.add('drop'); }));
['dragleave', 'drop'].forEach((k) => document.addEventListener(k, (e) => { e.preventDefault(); if (k === 'drop' || !e.relatedTarget) dz.classList.remove('drop'); }));
document.addEventListener('drop', (e) => { if (e.dataTransfer && e.dataTransfer.files.length) addFiles([...e.dataTransfer.files]); });
let dragCrop = null;
cv.addEventListener('pointerdown', (e) => { if (st.frame === 'crop' && st.format === '9x16') { dragCrop = { x: e.clientX, c: st.cropX }; cv.setPointerCapture(e.pointerId); } });
cv.addEventListener('pointermove', (e) => { if (dragCrop) { st.cropX = Math.min(1, Math.max(0, dragCrop.c - (e.clientX - dragCrop.x) / cv.clientWidth * 0.8)); $('#cropX').value = st.cropX; lastDraw = -1; } });
cv.addEventListener('pointerup', () => { dragCrop = null; });
$('#musicNudge').addEventListener('click', () => {
  const tr = trackById(st.musicId); if (!tr || !tr.beats || !tr.beats.length) return;
  const next = tr.beats.find((b) => b > st.musicOffset + 0.05) ?? 0;
  st.musicOffset = next > tr.dur - 5 ? 0 : next; $('#musicOffset').value = st.musicOffset; changed(true);
});
window.addEventListener('resize', drawTimeline);

(async function main() {
  if (!(await gate())) return;
  $('#app').hidden = false;
  $('#hookFont').innerHTML = Object.keys(HOOK_FONTS).map((k) => `<option value="${k}">${k[0].toUpperCase() + k.slice(1)}</option>`).join('');
  await Promise.all([loadFonts(), loadImages(''), loadTracks()]);
  $('#musicOffset').max = 60;
  bindAll();
  renderMusic(); renderClips(); renderSubs(); renderVoice();
  if (!exportSupported()) $('#exp-msg').textContent = 'Exporting needs Chrome or Edge on a PC.';
  sync(); changed(true);
  requestAnimationFrame(frame);
})();

void px; void tx;
if (location.hostname === 'localhost') window.__ed = { st, changed, renderSubs, seekTo, CAP, capHit, cX, setVoice, get sel() { return capSel; }, get t() { return t; }, get plan() { return plan; } }; // local test hook
