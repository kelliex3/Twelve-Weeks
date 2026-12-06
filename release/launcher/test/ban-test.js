'use strict';
// node test/ban-test.js : a banned player gets the ban screen, no Discord, a refused Play; a network error never bans; an explicit "not banned"
// lifts a stored ban; the hardware hashes are the game's (tools/ext/hwid.c).
const assert = require('assert');
const crypto = require('crypto');
const fs = require('fs');
const path = require('path');
const vm = require('vm');
const mkTmp = require('./tmp');
const { createBanGuard, banMessage } = require('../lib/ban');
const hwid = require('../lib/hwid');
const { read } = require('./srcs');

let passed = 0;
const T = async (name, fn) => {
  try {
    await fn();
    passed++;
    console.log('  ok  ' + name);
  } catch (e) {
    console.log('FAIL  ' + name + '\n' + ((e && e.stack) || e));
    process.exitCode = 1;
  }
};

const mkGuard = (answer, extra = {}) => {
  const dir = mkTmp('ban-');
  const calls = [];
  const g = createBanGuard({
    file: path.join(dir, 'ban.json'),
    getHost: () => 'http://127.0.0.1:1',
    getHashes: async () => ['a'.repeat(24), 'b'.repeat(24)],
    getSteamIds: async () => ['76561198000000001'],
    getJson: async (url) => {
      calls.push(url);
      if (typeof answer === 'function') return answer();
      return answer;
    },
    ...extra,
  });
  return { g, dir, calls, file: path.join(dir, 'ban.json') };
};

// ---- a fake DOM just big enough for src/app/ban.js
function fakeRenderer() {
  const mk = (cls = '') => {
    const el = {
      textContent: '',
      children: [],
      _c: new Set(cls.split(' ').filter(Boolean)),
      className: cls,
      classList: {
        add: (c) => el._c.add(c),
        remove: (c) => el._c.delete(c),
        toggle: (c, on) => (on === undefined ? !el._c.delete(c) && el._c.add(c) : on ? el._c.add(c) : el._c.delete(c)),
        contains: (c) => el._c.has(c),
      },
      dataset: {},
      appendChild: (c) => {
        el.children.push(c);
        c.parent = el;
      },
      append: (...cs) => cs.forEach((c) => el.appendChild(c)),
      remove: () => {
        if (el.parent) el.parent.children = el.parent.children.filter((x) => x !== el);
      },
      querySelector: (sel) => {
        const c = sel.slice(1);
        return el.children.find((x) => x._c.has(c) || String(x.className).split(' ').includes(c)) || null;
      },
      blur() {},
    };
    return el;
  };
  const overlay = mk('');
  const title = mk('ld-title');
  title.textContent = 'LOADING';
  const sub = mk('ld-sub');
  sub.textContent = 'Please wait.';
  overlay.appendChild(title);
  overlay.appendChild(sub);
  overlay.classList.add('gone');
  const listeners = {};
  const els = {};
  const body = mk('');
  const document = {
    body,
    activeElement: null,
    getElementById: (id) => (id === 'loading' ? overlay : els[id] || mk()),
    createElement: () => mk(),
    addEventListener: (ev, fn) => (listeners[ev] = fn),
    querySelector: (sel) => {
      if (sel !== '#loading .ld-sp-btn') return null;
      const box = overlay.querySelector('.ld-sp');
      return box ? box.querySelector('.ld-sp-btn') : null;
    },
  };
  const logs = [];
  let ban = { ok: true, banned: false, reason: '' };
  const ctx = {
    document,
    T: (s, v) => String(s).replace(/\{(\w+)\}/g, (_, k) => (v && v[k] != null ? v[k] : '')),
    f2: { log: (m) => logs.push(m), ban: async () => ban },
    lupBusy: false,
    setInterval: () => 0,
    console,
  };
  vm.createContext(ctx);
  // the launcher's own globals that the single-player button reads (data.js / play.js in the real page)
  const appGlobals = [
    'let sp = false, steamDown = false; state = { gameOk: true };', // busy / gs / state are core.js globals
    'function playButtonView(v) { return v.sp ? { label: "PLAY SINGLEPLAYER", disabled: false } : { label: "PLAY", disabled: false }; }',
    'function doPlay() {}',
  ].join(String.fromCharCode(10));
  vm.runInContext([read('src/app/core.js'), appGlobals, read('src/app/ban.js')].join(String.fromCharCode(10)) + '\nthis.applyBan = applyBan; this.banText = banText; this.getState = () => banState; this.startBanWatch = startBanWatch; this.renderBanSp = renderBanSp; this.setApp = (o) => { if ("sp" in o) sp = o.sp; if ("busy" in o) busy = o.busy; };', ctx);
  return { ctx, overlay, title, sub, body, listeners, logs, setBan: (b) => (ban = b), mkEl: (id, el) => (els[id] = el) };
}

(async () => {
  await T('server says banned -> verdict stored, assertNotBanned throws, file written', async () => {
    const { g, file } = mkGuard({ banned: true, reason: 'cheating' });
    assert.strictEqual(g.current().banned, false);
    const v = await g.check();
    assert.deepStrictEqual(v, { banned: true, reason: 'cheating' });
    assert.throws(() => g.assertNotBanned(), /YOU ARE BANNED.*No appeals are being taken in at this time.*cheating/);
    assert.ok(fs.existsSync(file));
  });

  await T('the check sends the hardware hashes and the steam ids', async () => {
    const { g, calls } = mkGuard({ banned: false });
    await g.check();
    assert.strictEqual(calls.length, 1);
    const u = new URL(calls[0]);
    assert.strictEqual(u.pathname, '/ban-check');
    assert.strictEqual(u.searchParams.get('h'), 'a'.repeat(24) + ',' + 'b'.repeat(24));
    assert.strictEqual(u.searchParams.get('s'), '76561198000000001');
  });

  await T('a stored ban is there at the next start, before (and without) any server answer', async () => {
    const a = mkGuard({ banned: true, reason: '' });
    await a.g.check();
    const g2 = createBanGuard({ file: a.file, getHost: () => 'h', getHashes: async () => [], getSteamIds: async () => [], getJson: async () => { throw new Error('timeout'); } });
    assert.strictEqual(g2.current().banned, true);
    assert.throws(() => g2.assertNotBanned(), /YOU ARE BANNED/);
    await g2.check(); // the server is blocked / offline: still banned
    assert.strictEqual(g2.current().banned, true);
  });

  await T('a network error never bans', async () => {
    const { g, file } = mkGuard(() => { throw new Error('ECONNREFUSED'); });
    const v = await g.check();
    assert.strictEqual(v.banned, false);
    assert.doesNotThrow(() => g.assertNotBanned());
    assert.ok(!fs.existsSync(file));
  });

  await T('garbage answers never ban (HTML, missing field, string "true")', async () => {
    for (const bad of [null, '<html>', {}, { banned: 'true' }, { banned: 1 }, { error: 'x' }]) {
      const { g } = mkGuard(bad);
      assert.strictEqual((await g.check()).banned, false, JSON.stringify(bad));
      assert.doesNotThrow(() => g.assertNotBanned());
    }
  });

  await T('an explicit banned:false lifts a stored ban (unban)', async () => {
    const a = mkGuard({ banned: true, reason: 'x' });
    await a.g.check();
    const g2 = createBanGuard({ file: a.file, getHost: () => 'h', getHashes: async () => [], getSteamIds: async () => [], getJson: async () => ({ banned: false }) });
    assert.strictEqual(g2.current().banned, true);
    await g2.check();
    assert.strictEqual(g2.current().banned, false);
    assert.doesNotThrow(() => g2.assertNotBanned());
    assert.ok(!fs.existsSync(a.file));
  });

  await T('no update host -> nothing asked, nothing banned', async () => {
    const { g, calls } = mkGuard({ banned: true }, { getHost: () => '' });
    assert.strictEqual((await g.check()).banned, false);
    assert.strictEqual(calls.length, 0);
  });

  await T('ban screen: YOU ARE BANNED + no appeals text, overlay up, body.banned (Discord hidden by CSS), keys swallowed', async () => {
    const r = fakeRenderer();
    r.ctx.applyBan({ banned: true, reason: '' });
    assert.strictEqual(r.title.textContent, 'YOU ARE BANNED');
    assert.strictEqual(r.sub.textContent, 'No appeals are being taken in at this time.');
    assert.ok(!r.overlay.classList.contains('gone'));
    assert.ok(r.overlay.classList.contains('ld-ban'));
    assert.ok(r.body.classList.contains('banned'));
    let stopped = 0, prevented = 0;
    r.listeners.keydown({ preventDefault: () => prevented++, stopImmediatePropagation: () => stopped++ });
    assert.deepStrictEqual([prevented, stopped], [1, 1]);
    assert.match(r.ctx.banText(), /You are banned from Twelve Weeks\. No appeals are being taken in at this time\./);
  });

  await T('ban screen shows an explicit reason; lifting the ban restores the loading text and hides the overlay', async () => {
    const r = fakeRenderer();
    r.ctx.applyBan({ banned: true, reason: 'cheating' });
    assert.ok(r.overlay.children.some((c) => c.textContent === 'Reason: cheating'));
    r.ctx.applyBan({ banned: false });
    assert.strictEqual(r.title.textContent, 'LOADING');
    assert.ok(r.overlay.classList.contains('gone'));
    assert.ok(!r.body.classList.contains('banned'));
    assert.ok(!r.overlay.children.some((c) => c.className === 'ld-reason'));
    let prevented = 0;
    r.listeners.keydown({ preventDefault: () => prevented++, stopImmediatePropagation() {} });
    assert.strictEqual(prevented, 0);
  });

  await T('not banned: the page is untouched', async () => {
    const r = fakeRenderer();
    r.ctx.applyBan({ banned: false });
    assert.strictEqual(r.title.textContent, 'LOADING');
    assert.ok(r.overlay.classList.contains('gone'));
    assert.ok(!r.body.classList.contains('banned'));
  });

  await T('ban screen: SWITCH TO SP button with the single-player note, PLAY SINGLEPLAYER once in SP mode, gone when the ban is lifted', async () => {
    const r = fakeRenderer();
    r.ctx.applyBan({ banned: true, reason: 'x' });
    const box = r.overlay.querySelector('.ld-sp');
    assert.ok(box, 'single-player box on the ban screen');
    assert.match(box.querySelector('.ld-sp-note').textContent, /Twelve Weeks only.*single player/);
    const btn = box.querySelector('.ld-sp-btn');
    assert.strictEqual(btn.textContent, 'SWITCH TO SP');
    assert.ok(!btn.disabled);
    r.ctx.setApp({ busy: 'sp' });
    r.ctx.renderBanSp();
    assert.strictEqual(btn.textContent, 'PLEASE WAIT');
    assert.ok(btn.disabled);
    r.ctx.setApp({ busy: false, sp: true });
    r.ctx.renderBanSp();
    assert.strictEqual(btn.textContent, 'PLAY SINGLEPLAYER');
    assert.ok(!btn.disabled);
    r.ctx.applyBan({ banned: false });
    assert.strictEqual(r.overlay.querySelector('.ld-sp'), null);
  });

  await T('lift: the guard reports when the ban was lifted (once per run), a never-banned player has lifted 0', async () => {
    let ans = { banned: true, reason: 'x' };
    const { g } = mkGuard(() => ans);
    await g.check();
    assert.strictEqual(g.current().lifted, 0);
    ans = { banned: false };
    await g.check();
    assert.ok(g.current().lifted > 0);
    assert.strictEqual(g.current().banned, false);
    const { g: g2 } = mkGuard({ banned: false });
    await g2.check();
    assert.strictEqual(g2.current().lifted, 0);
  });

  await T('lift while in SP mode: back to MP by itself when SP was chosen on the ban screen, else a toast; once per lift', async () => {
    const mkLift = (spByBan, busyNow) => {
      const r = fakeRenderer();
      const ev = { switched: 0, toasts: [] };
      r.ctx.__ev = ev;
      vm.runInContext(
        'gs = { s: "idle" }; function loadSpStatus() { return Promise.resolve(); } function toast(m) { __ev.toasts.push(m); } ' +
          'var __sw = { onclick: async () => { __ev.switched++; sp = false; } };',
        r.ctx,
      );
      r.ctx.setApp({ sp: true, busy: busyNow });
      r.mkEl('mi-switch', r.ctx.__sw);
      return { r, ev, run: (o) => vm.runInContext('banLifted(' + JSON.stringify(o) + ')', r.ctx) };
    };
    let t = mkLift(true, false);
    await t.run({ banned: false, lifted: 5, sp_by_ban: true });
    assert.strictEqual(t.ev.switched, 1);
    assert.match(t.ev.toasts[0], /Switching back to multiplayer/);
    await t.run({ banned: false, lifted: 5, sp_by_ban: true });
    assert.strictEqual(t.ev.switched, 1, 'once per lift');
    t = mkLift(false, false);
    await t.run({ banned: false, lifted: 7, sp_by_ban: false });
    assert.strictEqual(t.ev.switched, 0);
    assert.match(t.ev.toasts[0], /Press SWITCH TO MP/);
    t = mkLift(true, 'update'); // busy: tried again on the next polls, then the toast
    for (let i = 0; i < 14; i++) await t.run({ banned: false, lifted: 9, sp_by_ban: true });
    assert.strictEqual(t.ev.switched + t.ev.toasts.length, 0);
    await t.run({ banned: false, lifted: 9, sp_by_ban: true });
    assert.strictEqual(t.ev.switched, 0);
    assert.match(t.ev.toasts[0], /Press SWITCH TO MP/);
    t = mkLift(true, false);
    await t.run({ banned: false, lifted: 0, sp_by_ban: true });
    await t.run({ banned: true, lifted: 3, sp_by_ban: true });
    assert.strictEqual(t.ev.switched + t.ev.toasts.length, 0, 'no lift, or banned again: nothing');
  });

  await T('lift wiring: SWITCH TO SP while banned is remembered, SWITCH TO MP forgets it, ban:get carries it', async () => {
    const jobs = read('main/jobs.js');
    assert.ok(jobs.includes('config.values.sp_by_ban = !!(ban && ban.current().banned);'));
    assert.ok(jobs.includes('config.values.sp_by_ban = false;'));
    assert.match(read('main/ipc/update.js'), /sp_by_ban: !!\(config && config\.values\.sp_by_ban\)/);
    assert.match(read('src/app/ban.js'), /applyBan\(r\);\s+await banLifted\(r\);/);
  });

  await T('wiring: Play refused in the renderer and in the main process, Discord hidden and guarded, ban.css + ban.js loaded', async () => {
    assert.match(read('src/app/play.js'), /async function doPlay\(\) \{\s+if \(banState\.banned && !sp\)/);
    const jobs = read('main/jobs.js');
    for (const fn of ['runPlay(opts = {})', 'runUpdate({ full = false } = {})'])
      assert.ok(jobs.includes(`async function ${fn} {\n    if (ban) ban.assertNotBanned();`), fn);
    // single player is the plain game: never gated by the ban; a banned player may switch to SP but not back to MP
    assert.ok(!jobs.includes('async function runPlaySp() {\n    if (ban) ban.assertNotBanned();'), 'runPlaySp is not gated');
    assert.ok(jobs.includes("if (ban && to === 'mp') ban.assertNotBanned();"), 'switching back to MP is gated');
    assert.match(read('src/app/ui.js'), /\$\('discord'\)\.addEventListener\('click', \(\) => \{\s+if \(banState\.banned\) return;/);
    assert.match(read('src/ban.css'), /body\.banned #discord[^{]*\{ display: none !important/);
    const html = read('src/index.html');
    assert.ok(html.includes('href="ban.css"') && html.includes('src="app/ban.js"'));
    assert.match(read('src/app.js'), /startBanWatch\(\)/);
    assert.match(read('main.js'), /ban\.check\(\)/);
  });

  // ---- hardware hashes
  await T('component hash = first 12 bytes of sha256("T2R-HWID1" + tag + data), hex', async () => {
    const data = Buffer.from('some-machine-guid', 'latin1');
    const want = crypto.createHash('sha256').update(Buffer.concat([Buffer.from('T2R-HWID1'), Buffer.from([1]), data])).digest('hex').slice(0, 24);
    assert.strictEqual(hwid.componentHash(1, data), want);
    assert.strictEqual(want.length, 24);
  });

  await T('hashesFromDump keeps the game order and skips missing/garbage components', async () => {
    const dump = '3:41424344\r\n1:6162\r\nx:zz\r\n2:' + '0a'.repeat(16) + '\r\n';
    const h = hwid.hashesFromDump(dump);
    assert.deepStrictEqual(h, [hwid.componentHash(1, Buffer.from('ab')), hwid.componentHash(2, Buffer.alloc(16, 0x0a)), hwid.componentHash(3, Buffer.from('ABCD'))]);
    assert.deepStrictEqual(hwid.hashesFromDump('2:zz\n1:\n'), []);
  });

  await T('hardwareHashes: not Windows -> []; a failing powershell -> []; never throws', async () => {
    assert.deepStrictEqual(await hwid.hardwareHashes({ platform: 'linux' }), []);
    assert.deepStrictEqual(await hwid.hardwareHashes({ platform: 'win32', exec: (a, b, c, cb) => cb(new Error('spawn failed'), '') }), []);
    assert.deepStrictEqual(await hwid.hardwareHashes({ platform: 'win32', exec: () => { throw new Error('boom'); } }), []);
    const ok = await hwid.hardwareHashes({ platform: 'win32', exec: (a, b, c, cb) => cb(null, '1:6162\r\n') });
    assert.deepStrictEqual(ok, [hwid.componentHash(1, Buffer.from('ab'))]);
  });

  await T('banMessage', async () => {
    assert.strictEqual(banMessage(''), 'YOU ARE BANNED. No appeals are being taken in at this time.');
  });

  console.log(`\n${passed} ban checks passed`);
})();
