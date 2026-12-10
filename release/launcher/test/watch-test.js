'use strict';
// Admin WATCH MATCH (lib/watch.js + main/watch.js): the twelveweeks://watch link, the download of a match server recording from a
// local file server standing in for the admin site's /watch-dl, the gunzip into the replays folder, the request file the game reads
// (tools/ext replay_srv.c rs_parse_req), and the handler's flow (queued until the window is up, game running / not, errors).
// T2R_WATCH_TEST_GZ=<a real <mid>.t2rr.gz> also runs a real recording through it (byte-for-byte against T2R_WATCH_TEST_RAW if given).
const assert = require('assert');
const http = require('http');
const fs = require('fs');
const path = require('path');
const zlib = require('zlib');
const crypto = require('crypto');
const mkTmp = require('./tmp');
const watch = require('../lib/watch');
const { createWatch } = require('../main/watch');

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

const MID = 'ed24b5a5';
const TOK = 'a'.repeat(64);
function fakeRecording(n = 300000) {
  const b = Buffer.alloc(n);
  b.write('T2RR', 0, 'latin1');
  b[4] = 1;
  for (let i = 6; i < n; i++) b[i] = (i * 7) & 0xff;
  return b;
}

// the admin site's /watch-dl: serves `files[mid]` for the right token; modes for the failures
function adminServer(files, mode = {}) {
  const hits = [];
  const s = http.createServer((req, res) => {
    hits.push(req.url);
    const u = new URL(req.url, 'http://x');
    if (u.pathname !== '/watch-dl') return res.writeHead(404).end('not found');
    if (u.searchParams.get('t') !== TOK) return res.writeHead(403).end('this WATCH MATCH link is not valid');
    const gz = files[u.searchParams.get('mid')];
    if (!gz) return res.writeHead(404).end('no recording of that match is stored');
    if (mode.cut) {
      res.writeHead(200, { 'Content-Type': 'application/gzip', 'Content-Length': gz.length });
      res.write(gz.subarray(0, gz.length >> 1));
      return setTimeout(() => res.destroy(), 30);
    }
    res.writeHead(200, { 'Content-Type': 'application/gzip', 'Content-Length': gz.length });
    // in pieces, so the progress callback runs more than once
    let o = 0;
    const step = () => {
      if (o >= gz.length) return res.end();
      res.write(gz.subarray(o, o + 65536));
      o += 65536;
      setImmediate(step);
    };
    step();
  });
  return new Promise((r) => s.listen(0, '127.0.0.1', () => r({ s, hits, host: `127.0.0.1:${s.address().port}` })));
}

const link = (host, mid = MID, extra = '') =>
  `twelveweeks://watch?mid=${mid}&s=l&e=1796900000&t=${TOK}&h=${encodeURIComponent('http://' + host)}${extra}`;

(async () => {
  const raw = fakeRecording();
  const gz = zlib.gzipSync(raw);
  const files = { [MID]: gz, '0badf00d': zlib.gzipSync(Buffer.from('not a recording at all, just text')), '11111111': gz.subarray(0, 100) };
  const srv = await adminServer(files);
  const env = { F2_WATCH_HOSTS: srv.host };

  await T('a link from the admin site is read; the download URL is built from its own parts only', () => {
    const w = watch.parseWatchUrl(
      `twelveweeks://watch?mid=ED24B5A5&s=l&e=1796900000&t=${TOK}&h=${encodeURIComponent('https://admin.twelve-weeks.com')}`,
      {},
    );
    assert.strictEqual(w.mid, MID);
    assert.strictEqual(w.downloadUrl, `https://admin.twelve-weeks.com/watch-dl?mid=${MID}&s=l&e=1796900000&t=${TOK}`);
    assert.strictEqual(watch.parseWatchUrl(link(srv.host).replace('watch?', 'watch/?'), env).mid, MID, 'twelveweeks://watch/?');
  });

  await T('links that are not WATCH MATCH links, or point anywhere else, are refused', () => {
    const bad = [
      '',
      'https://admin.twelve-weeks.com/watch-dl',
      `twelveweeks://other?mid=${MID}&s=l&e=1796900000&t=${TOK}&h=https%3A%2F%2Fadmin.twelve-weeks.com`,
      `twelveweeks://watch?mid=../x&s=l&e=1796900000&t=${TOK}&h=https%3A%2F%2Fadmin.twelve-weeks.com`,
      `twelveweeks://watch?mid=${MID}&s=x&e=1796900000&t=${TOK}&h=https%3A%2F%2Fadmin.twelve-weeks.com`,
      `twelveweeks://watch?mid=${MID}&s=l&e=soon&t=${TOK}&h=https%3A%2F%2Fadmin.twelve-weeks.com`,
      `twelveweeks://watch?mid=${MID}&s=l&e=1796900000&t=short&h=https%3A%2F%2Fadmin.twelve-weeks.com`,
      `twelveweeks://watch?mid=${MID}&s=l&e=1796900000&t=${TOK}&h=https%3A%2F%2Fevil.example`,
      `twelveweeks://watch?mid=${MID}&s=l&e=1796900000&t=${TOK}&h=http%3A%2F%2Fadmin.twelve-weeks.com`,
      `twelveweeks://watch?mid=${MID}&s=l&e=1796900000&t=${TOK}&h=https%3A%2F%2Fadmin.twelve-weeks.com.evil.example`,
      `twelveweeks://watch?mid=${MID}&s=l&e=1796900000&t=${TOK}&h=https%3A%2F%2Fu%3Ap%40admin.twelve-weeks.com`,
      `twelveweeks://watch?mid=${MID}&s=l&e=1796900000&t=${TOK}&h=https%3A%2F%2Fadmin.twelve-weeks.com%2Fother`,
      `twelveweeks://watch?mid=${MID}&s=l&e=1796900000&t=${TOK}`,
      link(srv.host), // a local host without F2_WATCH_HOSTS
    ];
    for (const l of bad) assert.throws(() => watch.parseWatchUrl(l, {}), watch.WatchError, l);
  });

  await T('download: gunzipped into the replays folder as srv-<mid>.t2rr, progress reported, nothing left behind', async () => {
    const dir = path.join(mkTmp('watch'), 'Twelve Weeks', 'replays');
    const prog = [];
    const r = await watch.download({ url: watch.parseWatchUrl(link(srv.host), env).downloadUrl, dir, mid: MID, onProgress: (p) => prog.push(p) });
    assert.strictEqual(r.file, path.join(dir, 'srv-' + MID + '.t2rr'));
    assert.ok(fs.readFileSync(r.file).equals(raw), 'same bytes as the recording');
    assert.strictEqual(r.raw, raw.length);
    assert.strictEqual(r.gz, gz.length);
    assert.ok(prog.length >= 2 && prog[prog.length - 1].got === gz.length && prog[prog.length - 1].total === gz.length);
    assert.deepStrictEqual(fs.readdirSync(dir), ['srv-' + MID + '.t2rr']);
  });

  await T('download failures: expired link, unknown match, cut transfer, not a recording, broken gzip - no file left', async () => {
    const dir = path.join(mkTmp('watchf'), 'replays');
    const dl = (l, mode) => watch.download({ url: watch.parseWatchUrl(l, env).downloadUrl, dir, mid: watch.parseWatchUrl(l, env).mid, ...mode });
    await assert.rejects(dl(link(srv.host).replace(TOK, 'b'.repeat(64))), /expired/);
    await assert.rejects(dl(link(srv.host, '22222222')), /no recording of this match/);
    await assert.rejects(dl(link(srv.host, '0badf00d')), /not a match recording/);
    await assert.rejects(dl(link(srv.host, '11111111')), /not a complete match recording|cut off/);
    const cut = await adminServer(files, { cut: true });
    await assert.rejects(
      watch.download({ url: `http://${cut.host}/watch-dl?mid=${MID}&s=l&e=1796900000&t=${TOK}`, dir, mid: MID }),
      /cut off|not a complete|Download failed/,
    );
    cut.s.close();
    await assert.rejects(watch.download({ url: 'http://127.0.0.1:1/watch-dl', dir, mid: MID, timeoutMs: 2000 }), /Download failed/);
    assert.deepStrictEqual(fs.existsSync(dir) ? fs.readdirSync(dir) : [], [], 'no .part or half file left');
  });

  await T('the request file is what the game reads (v, file, mid, at; CRLF; written whole)', () => {
    const dir = mkTmp('watchr');
    const f = watch.writeRequest(dir, MID, 1796900000123);
    assert.strictEqual(fs.readFileSync(f, 'utf8'), `v=1\r\nfile=srv-${MID}.t2rr\r\nmid=${MID}\r\nat=1796900000\r\n`);
    assert.ok(!fs.existsSync(f + '.tmp'));
  });

  await T('old server recordings are pruned (newest kept, the player\'s own captures never touched)', () => {
    const dir = mkTmp('watchp');
    const mids = ['00000001', '00000002', '00000003', '00000004', '00000005', '00000006', '00000007'];
    mids.forEach((m, i) => {
      const f = path.join(dir, `srv-${m}.t2rr`);
      fs.writeFileSync(f, 'x');
      fs.utimesSync(f, new Date(1e12 + i * 1e6), new Date(1e12 + i * 1e6));
    });
    fs.writeFileSync(path.join(dir, '20261209-1.t2rr'), 'own capture');
    fs.writeFileSync(path.join(dir, 'srv-0000000a.t2rr.part'), 'stale');
    const gone = watch.pruneOld(dir, '00000001', 5);
    const left = fs.readdirSync(dir).sort();
    assert.deepStrictEqual(left, ['20261209-1.t2rr', 'srv-00000001.t2rr', 'srv-00000004.t2rr', 'srv-00000005.t2rr', 'srv-00000006.t2rr', 'srv-00000007.t2rr']);
    assert.strictEqual(gone.length, 3);
  });

  await T('findLink picks the link out of a second start\'s argv', () => {
    assert.strictEqual(watch.findLink(['C:\\x\\launcher.exe', '--flag', 'twelveweeks://watch?mid=1']), 'twelveweeks://watch?mid=1');
    assert.strictEqual(watch.findLink(['launcher.exe']), null);
    assert.strictEqual(watch.findLink(undefined), null);
  });

  // ---- the handler (main/watch.js) with fake Electron parts and this local admin site
  function handler({ running = false, sp = false, docs } = {}) {
    const sent = [];
    const logs = [];
    const reg = [];
    const h = createWatch({
      app: { setAsDefaultProtocolClient: (...a) => (reg.push(a), true) },
      runtime: { isScreenshot: false, isLinux: false },
      config: { values: {} },
      mode: { current: () => sp },
      log: (m) => logs.push(m),
      send: (c, d) => sent.push([c, d]),
      getWindow: () => null,
      gameRunning: async () => running,
      documentsDir: () => docs,
    });
    return { h, sent, logs, reg };
  }
  const prevEnv = process.env.F2_WATCH_HOSTS;
  process.env.F2_WATCH_HOSTS = srv.host;

  await T('handler: a link before the window is up waits; then download, request, and PLAY is asked for', async () => {
    const docs = mkTmp('watchh');
    const { h, sent } = handler({ docs });
    assert.strictEqual(await h.handle(link(srv.host)), null, 'queued');
    assert.strictEqual(sent.length, 0);
    h.ready();
    for (let i = 0; i < 100 && !sent.some((x) => x[0] === 'watch'); i++) await new Promise((r) => setTimeout(r, 20));
    const dir = path.join(docs, 'Twelve Weeks', 'replays');
    assert.ok(fs.readFileSync(path.join(dir, `srv-${MID}.t2rr`)).equals(raw));
    assert.match(fs.readFileSync(path.join(dir, 't2r-watch.txt'), 'utf8'), new RegExp(`file=srv-${MID}\\.t2rr`));
    assert.ok(sent.some((x) => x[0] === 'progress' && x[1].phase === 'play-watch' && x[1].unit === 'bytes'));
    const w = sent.find((x) => x[0] === 'watch')[1];
    assert.strictEqual(w.play, true);
    assert.ok(!w.error);
  });

  await T('handler: the game already runs -> no PLAY, the game picks the request up', async () => {
    const { h, sent } = handler({ docs: mkTmp('watchg'), running: true });
    h.ready();
    const r = await h.handle(link(srv.host));
    assert.deepStrictEqual(r, { mid: MID, play: false });
    assert.strictEqual(sent.find((x) => x[0] === 'watch')[1].play, undefined);
  });

  await T('handler: single-player mode, a foreign site, an expired link and no Documents folder end in a message, nothing written', async () => {
    const docs = mkTmp('watche');
    const cases = [
      [{ docs, sp: true }, link(srv.host), /single-player/],
      [{ docs }, link(srv.host).replace(encodeURIComponent('http://' + srv.host), encodeURIComponent('https://evil.example')), /not the Twelve Weeks admin site/],
      [{ docs }, link(srv.host).replace(TOK, 'c'.repeat(64)), /expired/],
      [{ docs: null }, link(srv.host), /Documents folder/],
    ];
    for (const [o, l, re] of cases) {
      const { h, sent } = handler(o);
      h.ready();
      assert.strictEqual(await h.handle(l), null);
      const w = sent.find((x) => x[0] === 'watch');
      assert.ok(w && re.test(w[1].error), `${l}: ${JSON.stringify(w)}`);
    }
    assert.ok(!fs.existsSync(path.join(docs, 'Twelve Weeks', 'replays', 't2r-watch.txt')));
  });

  await T('handler: a second link while one downloads is refused, the first one finishes', async () => {
    const { h, sent } = handler({ docs: mkTmp('watchb') });
    h.ready();
    const a = h.handle(link(srv.host));
    const b = await h.handle(link(srv.host));
    assert.strictEqual(b, null);
    assert.ok(sent.some((x) => x[0] === 'watch' && /already being downloaded/.test(x[1].error || '')));
    assert.deepStrictEqual(await a, { mid: MID, play: true });
  });

  await T('register: the protocol points at this launcher (screenshot runs register nothing)', () => {
    const { h, reg } = handler({ docs: mkTmp('watchreg') });
    const saved = process.env.F2_NO_PROTOCOL;
    delete process.env.F2_NO_PROTOCOL;
    assert.strictEqual(h.register(), true);
    assert.strictEqual(reg[0][0], 'twelveweeks');
    process.env.F2_NO_PROTOCOL = '1';
    assert.strictEqual(h.register(), false);
    if (saved === undefined) delete process.env.F2_NO_PROTOCOL;
    else process.env.F2_NO_PROTOCOL = saved;
  });

  if (process.env.T2R_WATCH_TEST_GZ) {
    await T('a real match server recording through the whole download', async () => {
      const real = fs.readFileSync(process.env.T2R_WATCH_TEST_GZ);
      const mid = path.basename(process.env.T2R_WATCH_TEST_GZ).slice(0, 8);
      const rs = await adminServer({ [mid]: real });
      process.env.F2_WATCH_HOSTS = rs.host;
      const docs = mkTmp('watchreal');
      const { h, sent } = handler({ docs });
      h.ready();
      const t0 = Date.now();
      const r = await h.handle(link(rs.host, mid));
      assert.deepStrictEqual(r, { mid, play: true });
      const out = path.join(docs, 'Twelve Weeks', 'replays', `srv-${mid}.t2rr`);
      const sha = (b) => crypto.createHash('sha256').update(b).digest('hex');
      if (process.env.T2R_WATCH_TEST_RAW) assert.strictEqual(sha(fs.readFileSync(out)), sha(fs.readFileSync(process.env.T2R_WATCH_TEST_RAW)));
      console.log(`      ${real.length} gz -> ${fs.statSync(out).size} bytes in ${Date.now() - t0} ms, ${sent.filter((x) => x[0] === 'progress').length} progress updates`);
      rs.s.close();
      process.env.F2_WATCH_HOSTS = srv.host;
    });
  }

  if (prevEnv === undefined) delete process.env.F2_WATCH_HOSTS;
  else process.env.F2_WATCH_HOSTS = prevEnv;
  srv.s.close();
  console.log(`watch-test: ${passed} passed${process.exitCode ? ', FAILURES above' : ''}`);
})();
