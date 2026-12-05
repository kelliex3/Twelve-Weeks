// Twelve Weeks social editor (/social.html): clips in, branded short / X video out. Everything renders in this browser tab.
import { drawFrame, loadFonts, loadImages, subGroups, SIZES, SAFE, HOOK_FONTS } from './compose.js';
import { buildPlan, segAt, srcTime, planWords, decodeAudio, mixAudio, speech16k, END_LEN } from './engine.js';
import { exportSupported, exportVideo } from './export.js';
import { captions, PLATFORMS } from './captions.js';

const $ = (s, r = document) => r.querySelector(s);
const esc = (s) => String(s).replace(/[&<>"']/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c]));
const fmtT = (t) => { t = Math.max(0, t); const m = Math.floor(t / 60), s = t - m * 60; return m + ':' + (s < 10 ? '0' : '') + s.toFixed(1); };

const KICKERS = { clip: 'Twelve Weeks  ·  Clip of the day', montage: 'Twelve Weeks  ·  Montage', notes: 'Twelve Weeks  ·  Update', tip: 'Twelve Weeks  ·  Tip' };
const SWEARS = /\b(f+u+c+k+\w*|s+h+i+t+\w*|b+i+t+c+h+\w*|c+u+n+t+\w*|d+i+c+k+\w*|a+s+s+h+o+l+e+\w*|n+i+g+\w*|f+a+g+\w*|r+e+t+a+r+d+\w*|w+h+o+r+e+\w*|p+u+s+s+y+\w*)\b/gi;
const SAVED = ['template', 'format', 'frame', 'hookFont', 'fps', 'watermark', 'endCard', 'musicId', 'musicVol', 'clipVol', 'duck', 'beatSync', 'subsOn', 'mask', 'lang', 'translate'];

const st = {
  template: 'clip', format: '9x16', frame: 'fit', cropX: 0.5, hookFont: 'rough', fps: 30, watermark: true, endCard: true,
  kicker: KICKERS.clip, hook: '', credit: '',
  clips: [],
  subsOn: true, mask: false, lang: 'auto', translate: false,
  musicOn: true, musicId: 'combat-watchtower', musicVol: 0.32, musicOffset: 0, clipVol: 1, duck: true, beatSync: true,
  notesTitle: '', notes: '', notesClipSound: false,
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
async function addFiles(files) {
  for (const f of files) {
    if (!f.type.startsWith('video/') && !/\.(mp4|mov|webm|mkv)$/i.test(f.name)) continue;
    const c = { name: f.name.replace(/\.[^.]+$/, ''), url: URL.createObjectURL(f), ready: false, in: 0, out: 0, dur: 0, audio: null, words: null, subsState: '' };
    st.clips.push(c);
    renderClips();
    const v = document.createElement('video');
    v.src = c.url; v.muted = true; v.playsInline = true; v.preload = 'auto';
    await new Promise((res) => { v.onloadedmetadata = res; v.onerror = res; });
    c.pv = v; c.dur = v.duration || 0; c.in = 0; c.out = Math.min(c.dur, st.template === 'montage' ? 6 : 60);
    c.w = v.videoWidth; c.h = v.videoHeight;
    c.audio = await decodeAudio(await f.arrayBuffer());
    c.ready = c.dur > 0;
    renderClips();
    changed(true);
  }
}

// ---------- plan / audio ----------
function changed(audio) {
  plan = buildPlan(st, trackById(st.musicId));
  const words = planWords(plan).map((w) => ({ ...w, text: st.mask ? w.text.replace(SWEARS, (m) => m[0] + '*'.repeat(m.length - 1)) : w.text }));
  st.subGroups = subGroups(words);
  st.endAt = st.endCard ? plan.endAt : 0;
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
  if (playing || lastDraw !== t || (src && src.seeking === false && lastDraw === -2)) {
    drawFrame(ctx, st, src, seg, t, lastFrame);
    lastDraw = playing ? -1 : t;
    if (!plan.T) emptyStage();
  }
  $('#time').textContent = fmtT(t) + ' / ' + fmtT(plan.T);
  drawHead();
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
const TL = { pad: 10, rows: { clips: [18, 40], subs: [64, 18], music: [88, 34] } };
const px = (x) => TL.pad + (x / Math.max(plan.T, 1)) * (tl.width - 2 * TL.pad);
const tx = (p) => ((p - TL.pad) / (tl.width - 2 * TL.pad)) * Math.max(plan.T, 1);

function drawTimeline() {
  const dpr = window.devicePixelRatio || 1;
  const w = tl.clientWidth * dpr, h = 130 * dpr;
  if (tl.width !== w || tl.height !== h) { tl.width = w; tl.height = h; }
  tlx.setTransform(dpr, 0, 0, dpr, 0, 0);
  const W = tl.clientWidth;
  tlx.clearRect(0, 0, W, 130);
  if (!plan.T) return;
  const X = (x) => TL.pad + (x / plan.T) * (W - 2 * TL.pad);
  // ruler
  tlx.fillStyle = '#6f6b60'; tlx.font = '11px "Archivo Narrow"'; tlx.textBaseline = 'top';
  const step = plan.T > 60 ? 10 : plan.T > 20 ? 5 : 1;
  for (let s = 0; s <= plan.T; s += step) { tlx.fillRect(X(s), 0, 1, 6); tlx.fillText(s + 's', X(s) + 3, 1); }
  // segments
  for (const sg of plan.segs) {
    const a = X(sg.t0), b = X(sg.t1);
    tlx.fillStyle = sg.kind === 'clip' ? '#2a2620' : sg.kind === 'end' ? '#3a2f18' : '#22262a';
    tlx.fillRect(a + 1, 18, Math.max(2, b - a - 2), 40);
    tlx.fillStyle = sg.kind === 'end' ? '#e8c46a' : '#e6dfcf';
    tlx.font = '600 12px "Archivo Narrow"';
    const label = sg.kind === 'clip' ? sg.clip.name : sg.kind === 'end' ? 'END CARD' : sg.text;
    tlx.save(); tlx.beginPath(); tlx.rect(a + 1, 18, Math.max(2, b - a - 2), 40); tlx.clip();
    tlx.fillText(label, a + 6, 24);
    tlx.restore();
    if (sg.kind === 'clip' && st.template !== 'notes') { tlx.fillStyle = '#e8c46a'; tlx.fillRect(a + 1, 18, 3, 40); tlx.fillRect(b - 4, 18, 3, 40); }
  }
  // subtitles
  for (const g of st.subGroups || []) {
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
    tr.beats.forEach((b, i) => { const o = b - st.musicOffset; if (o > 0 && o < plan.T) tlx.fillRect(X(o), i % 4 ? 120 : 116, 1, i % 4 ? 4 : 8); });
  }
  tlx.fillStyle = '#6f6b60'; tlx.font = '10px "Archivo Narrow"';
  tlx.fillText('SUBTITLES', 4, 66 + 18); tlx.fillText('SOUND', 4, 122);
}

function drawHead() {
  const el = $('#head');
  if (!plan.T) { el.style.display = 'none'; return; }
  el.style.display = 'block';
  el.style.left = (TL.pad + (t / plan.T) * (tl.clientWidth - 2 * TL.pad)) + 'px';
}

let drag = null;
tl.addEventListener('pointerdown', (e) => {
  if (!plan.T) return;
  const r = tl.getBoundingClientRect(), x = e.clientX - r.left, y = e.clientY - r.top;
  const W = tl.clientWidth, X = (v) => TL.pad + (v / plan.T) * (W - 2 * TL.pad);
  const T = (p) => ((p - TL.pad) / (W - 2 * TL.pad)) * plan.T;
  if (y >= 18 && y <= 58 && st.template !== 'notes') {
    for (const sg of plan.segs) {
      if (sg.kind !== 'clip') continue;
      if (Math.abs(x - X(sg.t0)) < 7) { drag = { kind: 'in', c: sg.clip, base: sg.clip.in, x0: x, T }; break; }
      if (Math.abs(x - X(sg.t1)) < 7) { drag = { kind: 'out', c: sg.clip, base: sg.clip.out, x0: x, T }; break; }
    }
  }
  if (!drag) drag = { kind: 'seek', T };
  tl.setPointerCapture(e.pointerId);
  move(e);
});
tl.addEventListener('pointermove', (e) => { if (drag) move(e); });
tl.addEventListener('pointerup', () => { if (drag && drag.kind !== 'seek') { renderClips(); changed(true); } drag = null; });
function move(e) {
  const r = tl.getBoundingClientRect(), x = e.clientX - r.left;
  if (drag.kind === 'seek') { seekTo(drag.T(x)); return; }
  const dt = drag.T(x) - drag.T(drag.x0), c = drag.c;
  if (drag.kind === 'in') c.in = Math.min(Math.max(0, drag.base + dt), c.out - 0.3);
  else c.out = Math.max(Math.min(c.dur, drag.base + dt), c.in + 0.3);
  changed(false);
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
    } else if (m.type === 'error') { for (const [k, v] of pending) if (v === c) pending.delete(k); c.subsState = 'Failed: ' + m.message; }
  }
  renderClips();
}
function transcribe(c) {
  if (!c.audio) { c.subsState = 'This clip has no sound.'; renderClips(); return; }
  if (!worker) {
    worker = new Worker('social/subs-worker.js', { type: 'module' });
    worker.onmessage = onSubs;
    // a worker that dies (out of memory, blocked download) sends no message: fail every waiting clip instead of hanging
    worker.onerror = (e) => { onSubs({ data: { type: 'error', message: e.message || 'the speech worker stopped' } }); worker = null; };
  }
  const id = ++wid;
  pending.set(id, c);
  c.subsState = 'Loading the speech model (first time ~100 MB)...';
  renderClips();
  speech16k(c.audio, c.in, c.out).then((audio) => worker.postMessage({ id, audio, language: st.lang, task: st.translate ? 'translate' : 'transcribe' }, [audio.buffer]));
}

function renderSubs() {
  const box = $('#subs-list');
  const rows = [];
  st.clips.forEach((c, ci) => (c.words || []).forEach((w, wi) => rows.push({ c, ci, w, wi })));
  if (!rows.length) { box.innerHTML = '<p class="hint">No subtitles yet. Press Make subtitles on a clip.</p>'; return; }
  box.innerHTML = rows.map(({ ci, w, wi }) => `<div class="sw"><span class="tm">${fmtT(w.t0)}</span><input data-c="${ci}" data-w="${wi}" value="${esc(w.text)}"><button class="x" data-c="${ci}" data-w="${wi}" title="Remove">×</button></div>`).join('');
}
$('#subs-list').addEventListener('input', (e) => {
  const i = e.target.closest('input'); if (!i) return;
  st.clips[+i.dataset.c].words[+i.dataset.w].text = i.value; changed(false);
});
$('#subs-list').addEventListener('click', (e) => {
  const b = e.target.closest('.x'); if (!b) return;
  st.clips[+b.dataset.c].words.splice(+b.dataset.w, 1); renderSubs(); changed(false);
});

// ---------- right panel ----------
function renderClips() {
  const box = $('#clips');
  if (!st.clips.length) { box.innerHTML = '<p class="hint">Drop clips from Discord here, or pick files.</p>'; return; }
  box.innerHTML = st.clips.map((c, i) => `<div class="clip${c.ready ? '' : ' wait'}">
    <div class="ct"><b>${esc(c.name)}</b><span>${c.ready ? fmtT(c.out - c.in) + ' of ' + fmtT(c.dur) : 'reading...'}</span></div>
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
  if (a === 'subs') { transcribe(c); return; }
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
  if (document.activeElement !== ta) ta.value = caps[k];
}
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
function sync() {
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
    const blob = await exportVideo(snap, p, audio, (f) => { bar.style.width = (f * 100).toFixed(1) + '%'; }, () => cancel);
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
  renderMusic(); renderClips(); renderSubs();
  if (!exportSupported()) $('#exp-msg').textContent = 'Exporting needs Chrome or Edge on a PC.';
  sync(); changed(true);
  requestAnimationFrame(frame);
})();

void END_LEN; void px; void tx;
