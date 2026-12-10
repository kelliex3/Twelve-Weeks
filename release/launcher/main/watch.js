/**
 * @file Admin WATCH MATCH in the launcher: the twelveweeks:// protocol, the download of a match server recording and the start of
 * the game into its replay. lib/watch.js holds the checks, the download and the request file; this file wires them to Electron.
 *
 * Flow: the admin site opens twelveweeks://watch?... -> Windows starts the launcher with the link as an argument (or hands it to the
 * running one: second-instance) -> handle(link): download + gunzip into <Documents>\Twelve Weeks\replays\srv-<mid>.t2rr with the
 * progress bar, t2r-watch.txt next to it -> the game is started like PLAY (the renderer runs its normal Play flow), or, when it
 * already runs, it picks the request up at its MP menu (tools/ext replay_local.c rl_watch_req_tick).
 */
'use strict';

const fs = require('fs');
const path = require('path');
const watch = require('../lib/watch');
const install = require('./install');

/**
 * @param {object} deps
 * @returns {{register: Function, handle: Function, ready: Function, findLink: Function}}
 */
function createWatch({
  app,
  runtime,
  config,
  mode,
  log,
  send,
  getWindow,
  gameRunning,
  documentsDir,
}) {
  let busy = false;
  let isReady = false;
  const queued = [];

  /** HKCU\Software\Classes\twelveweeks -> this launcher (the installed copy; a portable run points at its own exe file). */
  function register() {
    if (runtime.isScreenshot || process.env.F2_SHOT || process.env.F2_NO_PROTOCOL) return false;
    try {
      let ok;
      if (process.defaultApp && process.argv[1])
        ok = app.setAsDefaultProtocolClient(watch.PROTOCOL, process.execPath, [
          path.resolve(process.argv[1]),
        ]); // `electron .`
      else if (
        process.platform === 'win32' &&
        process.env.PORTABLE_EXECUTABLE_FILE &&
        !install.isInstalledRun()
      )
        ok = app.setAsDefaultProtocolClient(
          watch.PROTOCOL,
          process.env.PORTABLE_EXECUTABLE_FILE,
          [],
        ); // the temp unpack dir dies with the run
      else ok = app.setAsDefaultProtocolClient(watch.PROTOCOL);
      log(
        `WATCH MATCH: ${watch.PROTOCOL}:// links ${ok ? 'open this launcher' : 'could not be registered'}`,
      );
      return !!ok;
    } catch (e) {
      log(`WATCH MATCH: registering ${watch.PROTOCOL}:// failed: ${e.message}`);
      return false;
    }
  }

  function focus() {
    const w = getWindow();
    if (!w || w.isDestroyed()) return;
    if (w.isMinimized()) w.restore();
    w.show();
    w.focus();
  }

  /** The replays folder the game reads (Windows: Documents; Linux: the game's Proton prefix). */
  function replaysDir() {
    const docs = documentsDir();
    if (!docs)
      throw new watch.WatchError(
        "The game's Documents folder was not found (start the game once with PLAY first).",
      );
    return watch.replaysDir(docs);
  }

  async function run(link) {
    const w = watch.parseWatchUrl(link);
    if (mode.current())
      throw new watch.WatchError(
        'The launcher is in single-player mode. Press SWITCH TO MP, then press WATCH MATCH again.',
      );
    const dir = replaysDir();
    log(`WATCH MATCH: match ${w.mid} from ${w.origin}`);
    let last = 0;
    const r = await watch.download({
      url: w.downloadUrl,
      dir,
      mid: w.mid,
      onProgress: (p) => {
        const now = Date.now();
        if (now - last < 120 && p.got !== p.total) return;
        last = now;
        send('progress', {
          phase: 'play-watch',
          label: 'Downloading the match recording',
          unit: 'bytes',
          done: p.got,
          total: p.total,
        });
      },
    });
    log(`WATCH MATCH: ${path.basename(r.file)} ${r.raw} bytes (${r.gz} downloaded)`);
    const gone = watch.pruneOld(dir, w.mid);
    if (gone.length) log(`WATCH MATCH: older match recordings removed: ${gone.join(', ')}`);
    watch.writeRequest(dir, w.mid);
    const running = await gameRunning().catch(() => false);
    if (running) {
      send('watch', {
        message: 'The match recording is ready. The game opens it at its main menu.',
      });
      return { mid: w.mid, play: false };
    }
    send('watch', {
      play: true,
      message: 'The match recording is ready. The game starts and opens it at its main menu.',
    });
    return { mid: w.mid, play: true };
  }

  /** A twelveweeks:// link from the command line, a second start or open-url. One at a time; queued until the window is up. */
  async function handle(link) {
    if (!link) return null;
    if (!isReady) {
      queued.push(link);
      return null;
    }
    focus();
    if (busy) {
      send('watch', { error: 'A match recording is already being downloaded.' });
      return null;
    }
    busy = true;
    try {
      return await run(link);
    } catch (e) {
      const msg =
        e instanceof watch.WatchError ? e.message : `WATCH MATCH failed: ${(e && e.message) || e}`;
      log(`WATCH MATCH: ${msg}`);
      send('watch', { error: msg });
      return null;
    } finally {
      busy = false;
    }
  }

  /** The window has loaded: links that came in before run now. */
  function ready() {
    isReady = true;
    const l = queued.splice(0);
    for (const x of l) handle(x);
  }

  return { register, handle, ready, findLink: watch.findLink };
}

/**
 * Documents as the game sees it: Windows = the user's Documents; Linux = the Steam Proton prefix of the game
 * (<library>/steamapps/compatdata/2531310/pfx/drive_c/users/steamuser/Documents), else null.
 */
function gameDocumentsDir({ app, runtime, config }) {
  if (!runtime.isLinux) return app.getPath('documents');
  const gameDir = config.values.game_dir;
  if (!gameDir) return null;
  const common = path.dirname(gameDir);
  if (path.basename(common) !== 'common') return null;
  const { APP_ID } = require('../lib/linux/constants');
  const d = path.join(
    path.dirname(common),
    'compatdata',
    APP_ID,
    'pfx',
    'drive_c',
    'users',
    'steamuser',
    'Documents',
  );
  return fs.existsSync(d) ? d : null;
}

module.exports = { createWatch, gameDocumentsDir };
