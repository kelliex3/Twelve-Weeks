// Twelve Weeks social editor: draws one output frame. The preview and the export both call drawFrame, so the download is exactly
// what the editor shows. All sizes are in output pixels (1080 x 1920 for 9:16, 1920 x 1080 for 16:9).

export const GOLD = '#e8c46a';
export const SIZES = { '9x16': [1080, 1920], '16x9': [1920, 1080] };
// TikTok / Reels / Shorts draw their own UI here: tabs on top, caption + music bar at the bottom, buttons on the right.
export const SAFE = { '9x16': { top: 230, bottom: 1500, right: 920, left: 60 }, '16x9': { top: 60, bottom: 1020, right: 1860, left: 60 } };

const IMG = {};
export function loadImages(base) {
  // badge = the white rounded square with the black 12 (the logo we use everywhere)
  // sq = the black 12 on a white square (square corners), the watermark
  const names = { wordmark: 'assets/wordmark.png', sq: 'assets/logo-12-sq.png', art: 'assets/seattle-city.jpg' };
  return Promise.all(Object.entries(names).map(([k, src]) => new Promise((res) => {
    const im = new Image();
    im.onload = () => { IMG[k] = im; res(); };
    im.onerror = () => res();
    im.src = base + src;
  })));
}

// TLOU-style type: titles in TLOU Rough (or Extreme / clean), subtitles in the clean TLOU face, small labels in Archivo Narrow.
export const HOOK_FONTS = { rough: 'TLOU Rough', extreme: 'TLOU Extreme', clean: 'TLOU' };
const SUB = 'TLOU';
const hf = (st) => '"' + (HOOK_FONTS[st.hookFont] || HOOK_FONTS.rough) + '"';

export async function loadFonts() {
  await Promise.all(['TLOU', 'TLOU Rough', 'TLOU Extreme'].map((f) => document.fonts.load('100px "' + f + '"')).concat(
    [document.fonts.load('600 34px "Archivo Narrow"'), document.fonts.load('700 34px "Archivo Narrow"')]));
}

const ease = (x) => 1 - Math.pow(1 - Math.min(1, Math.max(0, x)), 3);

function text(ctx, s, x, y, font, fill, opt = {}) {
  ctx.save();
  ctx.font = font;
  ctx.textAlign = opt.align || 'center';
  ctx.textBaseline = 'middle';
  if (opt.spacing) ctx.letterSpacing = opt.spacing + 'px';
  if (opt.shadow !== false) {
    ctx.shadowColor = 'rgba(0,0,0,.7)';
    ctx.shadowBlur = opt.blur ?? 18;
    ctx.shadowOffsetY = opt.dy ?? 6;
  }
  if (opt.stroke) {
    ctx.lineJoin = 'round';
    ctx.lineWidth = opt.stroke * 2;
    ctx.strokeStyle = '#000';
    ctx.strokeText(s, x, y);
    ctx.shadowColor = 'transparent';
  }
  ctx.fillStyle = fill;
  ctx.fillText(s, x, y);
  ctx.restore();
}

// Balanced word wrap: as few lines as fit maxW, then the narrowest width that keeps that many lines (no lone last word).
export function wrap(ctx, s, font, maxW) {
  const greedy = wrapGreedy(ctx, s, font, maxW);
  if (greedy.length < 2) return greedy;
  let lo = maxW * 0.4, hi = maxW;
  for (let i = 0; i < 14; i++) {
    const mid = (lo + hi) / 2;
    if (wrapGreedy(ctx, s, font, mid).length <= greedy.length) hi = mid; else lo = mid;
  }
  return wrapGreedy(ctx, s, font, hi);
}

function wrapGreedy(ctx, s, font, maxW) {
  ctx.save();
  ctx.font = font;
  const out = [];
  let cur = '';
  for (const w of s.split(/\s+/).filter(Boolean)) {
    const t = cur ? cur + ' ' + w : w;
    if (cur && ctx.measureText(t).width > maxW) { out.push(cur); cur = w; } else cur = t;
  }
  if (cur) out.push(cur);
  ctx.restore();
  return out;
}

// Where the video sits: FIT = the whole frame, sharp, on a blurred copy of itself; CROP = filled and cut to the format.
function videoRect(fmt, frame, vw, vh, W, H, cropX) {
  const vr = vw / vh, r = W / H;
  if (fmt === '16x9' || frame === 'crop') {
    if (vr > r) { const h = H, w = h * vr; return { x: -(w - W) * cropX, y: 0, w, h, fill: true }; }
    const w = W, h = w / vr; return { x: 0, y: (H - h) / 2, w, h, fill: true };
  }
  const w = W, h = W / vr;
  return { x: 0, y: Math.round(H * 0.333), w, h, fill: false };
}

const SMALL = {};
function smallCanvas(w, h) {
  const key = w + 'x' + h;
  if (!SMALL[key]) { const c = document.createElement('canvas'); c.width = w; c.height = h; SMALL[key] = { c, ctx: c.getContext('2d') }; }
  return SMALL[key];
}

function drawVideo(ctx, src, st, W, H) {
  const vw = src.videoWidth || src.naturalWidth || src.width, vh = src.videoHeight || src.naturalHeight || src.height;
  if (!vw || !vh) { ctx.fillStyle = '#000'; ctx.fillRect(0, 0, W, H); return null; }
  const R = videoRect(st.format, st.frame, vw, vh, W, H, st.cropX);
  ctx.imageSmoothingEnabled = true;
  ctx.imageSmoothingQuality = 'high';
  if (!R.fill) {
    // blurred fill behind the sharp frame. A canvas blur filter on a full 1080x1920 picture costs ~100 ms a frame, so the frame is
    // shrunk to a tiny picture and stretched back up (smoothing does the blur), then darkened with a plain fill.
    const bw = H * vw / vh;
    const sm = smallCanvas(Math.max(8, Math.round(bw / 24)), Math.round((H + 80) / 24));
    sm.ctx.filter = 'blur(1.5px)';
    sm.ctx.drawImage(src, 0, 0, sm.c.width, sm.c.height);
    sm.ctx.filter = 'none';
    ctx.drawImage(sm.c, (W - bw) / 2, -40, bw, H + 80);
    ctx.fillStyle = 'rgba(0,0,0,.55)'; ctx.fillRect(0, 0, W, H);
    // soft shadow above and below the sharp frame (gradients: shadowBlur is slow too)
    for (const [y0, y1] of [[R.y, R.y - 60], [R.y + R.h, R.y + R.h + 60]]) {
      const g = ctx.createLinearGradient(0, y0, 0, y1);
      g.addColorStop(0, 'rgba(0,0,0,.6)'); g.addColorStop(1, 'rgba(0,0,0,0)');
      ctx.fillStyle = g; ctx.fillRect(0, Math.min(y0, y1), W, 60);
    }
  }
  ctx.drawImage(src, R.x, R.y, R.w, R.h); // no contrast filter: a filter on the full picture costs ~30 ms a frame
  return R;
}

function shade(ctx, W, H, st) {
  if (st.format === '9x16' && st.frame === 'crop') {
    let g = ctx.createLinearGradient(0, 0, 0, 560);
    g.addColorStop(0, 'rgba(0,0,0,.66)'); g.addColorStop(1, 'rgba(0,0,0,0)');
    ctx.fillStyle = g; ctx.fillRect(0, 0, W, 560);
    g = ctx.createLinearGradient(0, H - 700, 0, H);
    g.addColorStop(0, 'rgba(0,0,0,0)'); g.addColorStop(1, 'rgba(0,0,0,.6)');
    ctx.fillStyle = g; ctx.fillRect(0, H - 700, W, 700);
  } else if (st.format === '16x9') {
    const g = ctx.createLinearGradient(0, 0, 0, 260);
    g.addColorStop(0, 'rgba(0,0,0,.55)'); g.addColorStop(1, 'rgba(0,0,0,0)');
    if (st.hook) { ctx.fillStyle = g; ctx.fillRect(0, 0, W, 260); }
    const b = ctx.createLinearGradient(0, H - 300, 0, H);
    b.addColorStop(0, 'rgba(0,0,0,0)'); b.addColorStop(1, 'rgba(0,0,0,.5)');
    ctx.fillStyle = b; ctx.fillRect(0, H - 300, W, 300);
  }
}

function hook(ctx, st, W, H, R, t) {
  if (!st.hook && !st.kicker) return;
  const a = 1; // fully there on frame 0: the first frame is often the post's cover
  ctx.save();
  ctx.globalAlpha = a;
  if (st.format === '9x16') {
    const font = '138px ' + hf(st);
    const lines = wrap(ctx, st.hook.toUpperCase(), font, 880);
    const block = 110 + lines.length * 140;
    // FIT: centred in the space above the frame; CROP: under the top safe line
    const top = R && !R.fill ? Math.max(SAFE['9x16'].top + 20, R.y - block - 40) : SAFE['9x16'].top + 70;
    if (st.kicker) text(ctx, st.kicker.toUpperCase(), W / 2, top, '700 34px "Archivo Narrow"', GOLD, { spacing: 5, blur: 10, dy: 3 });
    lines.forEach((ln, i) => text(ctx, ln, W / 2, top + 110 + i * 140 - (1 - a) * 14, font, '#fff', { blur: 24, dy: 8 }));
  } else {
    const x = SAFE['16x9'].left + 10;
    if (st.kicker) text(ctx, st.kicker.toUpperCase(), x, 92, '700 30px "Archivo Narrow"', GOLD, { align: 'left', spacing: 5, blur: 10, dy: 3 });
    const font = '112px ' + hf(st);
    wrap(ctx, st.hook.toUpperCase(), font, 1150).forEach((ln, i) => text(ctx, ln, x, 175 + i * 112, font, '#fff', { align: 'left', blur: 22, dy: 7 }));
  }
  ctx.restore();
}

// Subtitles: a few words at once, the word being spoken in gold. words = [{t0, t1, text, br?, gs?, ge?}] in OUTPUT time.
// Groups split by hand (br: true = this word starts a new group, false = it stays with the one before) or else automatically
// (3 words / 20 letters / a pause / end of a sentence). gs / ge on a group's first / last word = when the group shows and goes.
export function subGroups(words) {
  const groups = [];
  let cur = [];
  for (const w of words) {
    const last = cur[cur.length - 1];
    const chars = cur.reduce((n, x) => n + x.text.length + 1, 0) + w.text.length;
    const auto = cur.length && (cur.length >= 3 || chars > 20 || w.t0 - last.t1 > 0.6 || /[.?!]$/.test(last.text));
    if (cur.length && (w.br != null ? w.br : auto)) { groups.push(cur); cur = []; }
    cur.push(w);
  }
  if (cur.length) groups.push(cur);
  return groups.map((g, i) => {
    const first = g[0], last = g[g.length - 1], next = groups[i + 1];
    const t0 = first.gs != null ? Math.min(first.gs, first.t0) : first.t0;
    const auto1 = Math.min(last.t1 + 0.35, next ? (next[0].gs != null ? next[0].gs : next[0].t0) : 1e9);
    return { words: g, t0, t1: Math.max(last.ge != null ? last.ge : auto1, t0 + 0.1) };
  });
}

function subtitles(ctx, st, W, H, R, t) {
  if (!st.subsOn || !st.subGroups) return;
  const g = st.subGroups.find((x) => t >= x.t0 && t < x.t1);
  if (!g) return;
  const v = st.format === '9x16';
  const size = v ? 118 : 92;
  const font = size + 'px "' + SUB + '"';
  let y;
  if (!v) y = H - 150;
  else if (R && !R.fill) y = Math.min(SAFE['9x16'].bottom - 80, R.y + R.h + 120);
  else y = 1290;
  ctx.save();
  ctx.font = font;
  const words = g.words.map((w) => w.text.toUpperCase());
  const sp = size * 0.28;
  const ws = words.map((w) => ctx.measureText(w).width);
  let total = ws.reduce((a, b) => a + b, 0) + sp * (words.length - 1);
  const maxW = (v ? 900 : 1500);
  const k = total > maxW ? maxW / total : 1;
  ctx.restore();
  const pop = ease((t - g.t0) / 0.12);
  let x = W / 2 - total * k / 2;
  g.words.forEach((w, i) => {
    const on = t >= w.t0 && t < (g.words[i + 1] ? g.words[i + 1].t0 : g.t1); // one word lit at a time, the last until the caption goes
    const s = Math.round(size * k * (0.92 + 0.08 * pop));
    text(ctx, words[i], x + ws[i] * k / 2, y, s + 'px "' + SUB + '"', on ? GOLD : '#fff', { stroke: Math.max(4, s * 0.05), blur: 20 });
    x += (ws[i] + sp) * k;
  });
}

function watermark(ctx, st, W, H, R) {
  const im = IMG.sq;
  if (!im || !st.watermark) return;
  const v = st.format === '9x16', s = v ? 96 : 88;
  let x, y;
  if (!v) { x = W - SAFE['16x9'].left - s; y = 52; } else if (R && !R.fill) { x = 40; y = R.y + R.h - s - 26; } else { x = 60; y = 1380; }
  ctx.save();
  ctx.globalAlpha = 0.5; // see-through: the picture shows through the square
  ctx.drawImage(im, x, y, s, s);
  ctx.restore();
}

function credit(ctx, st, W, H, R) {
  if (!st.credit) return;
  const v = st.format === '9x16';
  let x, y;
  if (!v) { x = W - SAFE['16x9'].left; y = H - 64; } else if (R && !R.fill) { x = W - 44; y = R.y + R.h - 46; } else { x = SAFE['9x16'].right - 10; y = 1440; }
  text(ctx, st.credit, x, y, '600 30px "Archivo Narrow"', 'rgba(255,255,255,.85)', { align: 'right', spacing: 2, blur: 8, dy: 2 });
}

// Patch-notes card: big centred line over a darkened background, "03 / 08" counter in gold.
function card(ctx, st, W, H, seg, t) {
  const v = st.format === '9x16';
  const a = ease((t - seg.t0) / 0.25) * (1 - ease((t - (seg.t1 - 0.18)) / 0.18));
  ctx.save();
  ctx.fillStyle = 'rgba(0,0,0,.5)';
  ctx.fillRect(0, 0, W, H);
  ctx.globalAlpha = a;
  const size = v ? 124 : 116;
  const cf = size + 'px ' + hf(st);
  const lines = wrap(ctx, seg.text.toUpperCase(), cf, v ? 880 : 1500);
  const mid = v ? H * 0.46 : H * 0.5;
  const top = mid - (lines.length - 1) * size * 0.58;
  text(ctx, seg.count, W / 2, top - size * 1.05, '700 34px "Archivo Narrow"', GOLD, { spacing: 6, blur: 10 });
  lines.forEach((ln, i) => text(ctx, ln, W / 2, top + i * size * 1.02 + (1 - a) * 18, cf, '#fff', { blur: 22, dy: 7 }));
  ctx.restore();
}

// Title card for patch notes ("UPDATE 204").
function titleCard(ctx, st, W, H, seg, t) {
  const v = st.format === '9x16';
  const a = ease((t - seg.t0) / 0.35);
  ctx.save();
  ctx.fillStyle = 'rgba(0,0,0,.55)';
  ctx.fillRect(0, 0, W, H);
  ctx.globalAlpha = a;
  text(ctx, (st.kicker || 'TWELVE WEEKS').toUpperCase(), W / 2, H * 0.42 - (v ? 130 : 120), '700 36px "Archivo Narrow"', GOLD, { spacing: 7 });
  const s = v ? 200 : 220;
  const tf = s + 'px ' + hf(st);
  wrap(ctx, seg.text.toUpperCase(), tf, v ? 900 : 1600).forEach((ln, i) => text(ctx, ln, W / 2, H * 0.42 + i * s * 1.0 + (1 - a) * 24, tf, '#fff', { blur: 26, dy: 8 }));
  ctx.restore();
}

// End card: over the last clip's final seconds (from st.endAt) the picture blurs and darkens while the clip keeps playing,
// and PLAY FOR FREE NOW + TWELVE-WEEKS.COM come up on top. No cut. (Patch notes have no clip at the end: there it holds on the last frame.)
const FADE_LEN = 1.0;

function endLayer(ctx, st, W, H, k, l2) {
  const v = st.format === '9x16';
  ctx.save();
  ctx.fillStyle = `rgba(0,0,0,${0.35 * k})`;
  ctx.fillRect(0, 0, W, H);
  ctx.globalAlpha = l2;
  const big = 'PLAY FOR FREE NOW';
  let size = v ? 116 : 128;
  ctx.font = size + 'px ' + hf(st);
  const maxW = v ? 940 : 1500;
  if (ctx.measureText(big).width > maxW) size = Math.floor(size * maxW / ctx.measureText(big).width);
  const y = H * 0.48 - (1 - l2) * 16;
  text(ctx, big, W / 2, y, size + 'px ' + hf(st), '#fff', { blur: 30, dy: 8 });
  const y2 = y + size * 0.62 + 46;
  text(ctx, 'TWELVE-WEEKS.COM', W / 2, y2, '700 ' + (v ? 60 : 54) + 'px "Archivo Narrow"', GOLD, { spacing: 4, blur: 12, dy: 3 });
  text(ctx, 'Requires The Last of Us Part II', W / 2, y2 + (v ? 64 : 58), '600 ' + (v ? 36 : 32) + 'px "Archivo Narrow"', 'rgba(255,255,255,.78)', { spacing: 1, blur: 10, dy: 3 });
  ctx.restore();
}

// picture under the end card: the frame faded to a blurred copy (a tiny version stretched up: a blur filter costs ~100 ms a
// frame at this size) and darkened by k. frame = what to blur; when it is ctx's own canvas the sharp picture is already there.
function endPicture(ctx, frame, W, H, k) {
  const sm = smallCanvas(Math.round(W / 16), Math.round(H / 16));
  sm.ctx.filter = 'blur(1px)';
  sm.ctx.drawImage(frame, 0, 0, sm.c.width, sm.c.height);
  sm.ctx.filter = 'none';
  ctx.save();
  if (frame !== ctx.canvas) ctx.drawImage(frame, 0, 0, W, H);
  ctx.globalAlpha = k;
  ctx.drawImage(sm.c, -40, -40, W + 80, H + 80);
  ctx.globalAlpha = 1;
  ctx.fillStyle = `rgba(0,0,0,${(0.45 * k).toFixed(3)})`;
  ctx.fillRect(0, 0, W, H);
  ctx.restore();
}

const smooth = (x) => { x = Math.min(1, Math.max(0, x)); return x * x * (3 - 2 * x); };
const endK = (st, t) => smooth((t - st.endAt) / FADE_LEN);
const endL2 = (st, t) => smooth((t - st.endAt - 0.35) / 0.6);

// st = editor state + derived plan; src = the video element / image for this frame (or null); seg = the plan segment at time t.
export function drawFrame(ctx, st, src, seg, t, lastFrame) {
  const [W, H] = SIZES[st.format];
  ctx.save();
  ctx.fillStyle = '#070808';
  ctx.fillRect(0, 0, W, H);
  let R = null;
  if (seg && (seg.kind === 'clip' || seg.kind === 'card' || seg.kind === 'title') && src) {
    if (seg.kind === 'clip') R = drawVideo(ctx, src, st, W, H);
    else {
      // blurred, darker picture behind a card: drawn small and stretched back up (a blur filter is slow)
      const sm = smallCanvas(Math.round(W / 8), Math.round(H / 8));
      sm.ctx.save(); sm.ctx.scale(1 / 8, 1 / 8);
      drawVideo(sm.ctx, src, { ...st, frame: 'crop' }, W, H);
      sm.ctx.restore();
      ctx.drawImage(sm.c, 0, 0, W, H);
      ctx.fillStyle = 'rgba(0,0,0,.2)'; ctx.fillRect(0, 0, W, H);
    }
  }
  if (seg && seg.kind === 'clip') {
    shade(ctx, W, H, st);
    hook(ctx, st, W, H, R, t);
    subtitles(ctx, st, W, H, R, t);
    if (seg.flash) {
      const f = 1 - (t - seg.t0) / 0.12;
      if (f > 0) { ctx.fillStyle = `rgba(255,255,255,${0.55 * f})`; ctx.fillRect(0, 0, W, H); }
    }
    watermark(ctx, st, W, H, R);
    credit(ctx, st, W, H, R);
    // keep the finished frame: an end card placed after the clip holds on its last one
    if (lastFrame) lastFrame.getContext('2d').drawImage(ctx.canvas, 0, 0, W, H);
    if (st.endAt && t > st.endAt) {
      const k = endK(st, t);
      endPicture(ctx, ctx.canvas, W, H, k);
      endLayer(ctx, st, W, H, k, endL2(st, t));
    }
  } else if (seg && seg.kind === 'card') {
    card(ctx, st, W, H, seg, t);
    watermark(ctx, { ...st, frame: 'crop' }, W, H, null);
    if (lastFrame) lastFrame.getContext('2d').drawImage(ctx.canvas, 0, 0, W, H); // the end card after patch notes holds on this
  } else if (seg && seg.kind === 'title') {
    titleCard(ctx, st, W, H, seg, t);
  } else if (seg && seg.kind === 'end') {
    const at = st.endAt || seg.t0, s2 = { ...st, endAt: at }, k = endK(s2, t);
    if (lastFrame) endPicture(ctx, lastFrame, W, H, k);
    endLayer(ctx, st, W, H, k, endL2(s2, t));
  }
  ctx.restore();
}
