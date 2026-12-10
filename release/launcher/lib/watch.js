/**
 * @file Admin WATCH MATCH: the twelveweeks://watch link from the admin site.
 *
 * The admin site's WATCH MATCH (a player / bug report's MATCH RECORDING) opens
 *   twelveweeks://watch?mid=<8 hex>&s=<l|t>&e=<expiry unix>&t=<64 hex mac>&h=<admin site origin>
 * This module checks the link, downloads <h>/watch-dl?mid&s&e&t (the stored <mid>.t2rr.gz; the token is the permission, no
 * admin cookie), gunzips it to <Documents>\Twelve Weeks\replays\srv-<mid>.t2rr and writes t2r-watch.txt next to it. The game
 * (tools/ext replay_local.c rl_watch_req_tick) reads that request at the MP menu and starts the replay. No Electron in here: the
 * handler in main/watch.js does the window, the progress and starting the game; test/watch-test.js runs this file with a local
 * file server.
 */
'use strict';

const fs = require('fs');
const path = require('path');
const http = require('http');
const https = require('https');
const zlib = require('zlib');

const PROTOCOL = 'twelveweeks';
/** Admin sites a link may download from (https only). F2_WATCH_HOSTS adds more for tests ("127.0.0.1:8123,localhost:8123", http allowed). */
const OFFICIAL_HOSTS = ['admin.twelve-weeks.com'];
/** A recording larger than this (unpacked) is refused: matchd caps a file at 160 MB (T2R_MATCHD_REC_FILE_MB). */
const MAX_RAW_BYTES = 400 * 1024 * 1024;
/** Server recordings kept in the replays folder (the oldest srv-*.t2rr go first; the player's own captures are never touched). */
const KEEP_SRV = 5;
const REQUEST_FILE = 't2r-watch.txt';

class WatchError extends Error {}

function extraHosts(env = process.env) {
  return String(env.F2_WATCH_HOSTS || '')
    .split(',')
    .map((s) => s.trim().toLowerCase())
    .filter(Boolean);
}

/**
 * Read a twelveweeks://watch link. Throws WatchError for anything else.
 * @param {string} link
 * @param {object} [env]
 * @returns {{mid: string, s: string, e: number, t: string, origin: string, downloadUrl: string}}
 */
function parseWatchUrl(link, env = process.env) {
  let u;
  try {
    u = new URL(String(link || '').trim());
  } catch {
    throw new WatchError('This is not a WATCH MATCH link.');
  }
  // twelveweeks://watch?...  (some browsers hand over twelveweeks://watch/?...)
  if (
    u.protocol !== PROTOCOL + ':' ||
    u.hostname.toLowerCase() !== 'watch' ||
    !/^\/?$/.test(u.pathname)
  )
    throw new WatchError('This is not a WATCH MATCH link.');
  const q = u.searchParams;
  const mid = String(q.get('mid') || '').toLowerCase();
  const s = String(q.get('s') || '');
  const e = String(q.get('e') || '');
  const t = String(q.get('t') || '').toLowerCase();
  const h = String(q.get('h') || '');
  if (!/^[0-9a-f]{8}$/.test(mid)) throw new WatchError('The link names no match.');
  if (!/^[lt]$/.test(s) || !/^\d{9,11}$/.test(e) || !/^[0-9a-f]{64}$/.test(t))
    throw new WatchError('The link is damaged: press WATCH MATCH on the admin site again.');
  let o;
  try {
    o = new URL(h);
  } catch {
    throw new WatchError('The link names no admin site.');
  }
  const host = o.host.toLowerCase();
  const extra = extraHosts(env);
  const official = o.protocol === 'https:' && OFFICIAL_HOSTS.includes(host);
  const test = extra.includes(host) && (o.protocol === 'https:' || o.protocol === 'http:');
  if (
    (!official && !test) ||
    o.username ||
    o.password ||
    (o.pathname && o.pathname !== '/') ||
    o.search ||
    o.hash
  )
    throw new WatchError(
      `The link points to ${host || 'nowhere'}, which is not the Twelve Weeks admin site.`,
    );
  const origin = `${o.protocol}//${o.host}`;
  const downloadUrl = `${origin}/watch-dl?mid=${mid}&s=${s}&e=${e}&t=${t}`;
  return { mid, s, e: Number(e), t, origin, downloadUrl };
}

/** <Documents>\Twelve Weeks\replays (the ext's rl_dir) */
function replaysDir(documentsDir) {
  return path.join(documentsDir, 'Twelve Weeks', 'replays');
}

/** The file name the game gets for a server recording. */
function srvFileName(mid) {
  return `srv-${mid}.t2rr`;
}

/**
 * GET with Range-free download, gunzip to <dir>/srv-<mid>.t2rr (via .part, renamed when complete and checked).
 * @param {object} o
 * @param {string} o.url  the /watch-dl link
 * @param {string} o.dir  the replays folder
 * @param {string} o.mid
 * @param {(p: {got: number, total: number, raw: number}) => void} [o.onProgress]
 * @param {AbortSignal} [o.signal]
 * @param {number} [o.timeoutMs]  no bytes for this long = give up
 * @returns {Promise<{file: string, gz: number, raw: number}>}
 */
function download({ url, dir, mid, onProgress = () => {}, signal, timeoutMs = 30000 }) {
  fs.mkdirSync(dir, { recursive: true });
  const out = path.join(dir, srvFileName(mid));
  const part = out + '.part';
  return new Promise((resolve, reject) => {
    let done = false;
    const fail = (err) => {
      if (done) return;
      done = true;
      try {
        fs.rmSync(part, { force: true });
      } catch {
        /* gone already */
      }
      reject(
        err instanceof WatchError
          ? err
          : new WatchError(`Download failed: ${(err && err.message) || err}`),
      );
    };
    const u = new URL(url);
    const lib = u.protocol === 'https:' ? https : http;
    const req = lib.get(
      u,
      { headers: { 'User-Agent': 'TwelveWeeks-Launcher', 'Accept-Encoding': 'identity' }, signal },
      (res) => {
        if (res.statusCode !== 200) {
          let body = '';
          res.setEncoding('utf8');
          res.on('data', (c) => {
            if (body.length < 400) body += c;
          });
          res.on('end', () =>
            fail(
              new WatchError(
                res.statusCode === 403
                  ? 'The WATCH MATCH link has expired (it lasts 10 minutes). Press WATCH MATCH on the admin site again.'
                  : res.statusCode === 404
                    ? 'The admin site has no recording of this match any more.'
                    : `The admin site answered ${res.statusCode}.`,
              ),
            ),
          );
          return;
        }
        const total = Number(res.headers['content-length']) || 0;
        let got = 0,
          raw = 0,
          head = Buffer.alloc(0);
        const gunzip = zlib.createGunzip();
        const file = fs.createWriteStream(part);
        res.on('data', (c) => {
          got += c.length;
          onProgress({ got, total, raw });
        });
        gunzip.on('data', (c) => {
          raw += c.length;
          if (head.length < 6) head = Buffer.concat([head, c.subarray(0, 6 - head.length)]);
          if (raw > MAX_RAW_BYTES) {
            res.destroy();
            file.destroy();
            fail(new WatchError('The recording is larger than any match can be: not opened.'));
          }
        });
        const bad = (e) => fail(e);
        res.on('error', bad);
        gunzip.on('error', () =>
          fail(new WatchError('The download is not a complete match recording (gzip error).')),
        );
        file.on('error', bad);
        file.on('finish', () => {
          if (done) return;
          if (got === 0 || (total && got !== total))
            return fail(new WatchError('The download was cut off. Try again.'));
          if (head.length < 6 || head.toString('latin1', 0, 4) !== 'T2RR')
            return fail(new WatchError('The download is not a match recording.'));
          try {
            fs.rmSync(out, { force: true });
            fs.renameSync(part, out);
          } catch (e) {
            return fail(e);
          }
          done = true;
          onProgress({ got, total: total || got, raw });
          resolve({ file: out, gz: got, raw });
        });
        res.pipe(gunzip).pipe(file);
      },
    );
    req.setTimeout(timeoutMs, () => req.destroy(new Error('no answer from the admin site')));
    req.on('error', fail);
  });
}

/**
 * The request the game reads at the MP menu (replay_srv.c rs_parse_req), written whole (tmp + rename).
 * @returns {string} the request file
 */
function writeRequest(dir, mid, nowMs = Date.now()) {
  const f = path.join(dir, REQUEST_FILE);
  const tmp = f + '.tmp';
  const body = `v=1\r\nfile=${srvFileName(mid)}\r\nmid=${mid}\r\nat=${Math.floor(nowMs / 1000)}\r\n`;
  fs.writeFileSync(tmp, body, 'utf8');
  fs.renameSync(tmp, f);
  return f;
}

/** Old server recordings out (newest KEEP_SRV stay, plus `keepMid`); stale .part files of a crashed download too. */
function pruneOld(dir, keepMid, keep = KEEP_SRV) {
  let names = [];
  try {
    names = fs.readdirSync(dir);
  } catch {
    return [];
  }
  const removed = [];
  const srv = names
    .filter((n) => /^srv-[0-9a-f]{8}\.t2rr(\.part)?$/.test(n))
    .map((n) => {
      let m = 0;
      try {
        m = fs.statSync(path.join(dir, n)).mtimeMs;
      } catch {
        /* gone */
      }
      return { n, m };
    })
    .sort((a, b) => b.m - a.m);
  let kept = 0;
  for (const { n } of srv) {
    const mine = keepMid && n === srvFileName(keepMid);
    if (mine) continue;
    if (!n.endsWith('.part') && kept < keep - 1) {
      kept++;
      continue;
    }
    try {
      fs.rmSync(path.join(dir, n), { force: true });
      removed.push(n);
    } catch {
      /* in use: next time */
    }
  }
  return removed;
}

/** The link handed to a second launcher start / open-url: the first argv entry that is a twelveweeks: link. */
function findLink(argv) {
  return (
    (argv || []).find((a) => typeof a === 'string' && a.toLowerCase().startsWith(PROTOCOL + ':')) ||
    null
  );
}

module.exports = {
  PROTOCOL,
  OFFICIAL_HOSTS,
  REQUEST_FILE,
  KEEP_SRV,
  MAX_RAW_BYTES,
  WatchError,
  parseWatchUrl,
  replaysDir,
  srvFileName,
  download,
  writeRequest,
  pruneOld,
  findLink,
};
