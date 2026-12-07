# Contributing and building

Thanks for helping. Bug reports and pull requests are welcome.

## Ground rules

- Never commit game files or anything extracted from them (paks, textures, audio, animation data,
  string tables, generated headers listed in `tools/ext/GENERATED.md`). `.gitignore` blocks the common
  cases; check `git status` before you commit.
- No binaries (DLLs, executables, archives) in the repository.
- No personal data: no Steam IDs, IP addresses, player names, local paths, tokens or keys. Server
  addresses and secrets come from command-line options, environment variables or files next to the
  database that are not checked in.
- Comments explain why the code does what it does (engine behaviour, offsets, invariants). Keep them
  technical.

## Requirements

- Node.js 20 or newer (launcher)
- Python 3.10 or newer (servers, build tools, tests). The servers use the standard library only.
- MinGW-w64 GCC 13 or newer (the in-game extension and the client helpers), on Windows or as a cross
  compiler on Linux
- For the data-build tools and the extension: your own install of The Last of Us Part II Remastered (PC)

## Launcher (`release/launcher`)

```bash
cd release/launcher
npm ci
npm test
npm start          # run from source
npm run dist       # portable Windows exe (needs the art in assets/, see below)
```

`assets/` (art, music, UI sounds, icon) is not in the repository. `npm test` and `npm start` work
without it; `npm run dist` needs at least `assets/icon.ico` and `assets/icon.png`.
Server addresses are in `defaults.js`; `node scripts/stamp-defaults.js <host:port> <http://host:port>`
stamps others for a build. For local testing set `F2_SERVER` and `F2_FILE_HOST` instead.

## Game server (`tools/daemon.py`)

```bash
python tools/daemon.py
```

Listens on TCP + UDP port 7001 (`T2R_PORT`), stores players, clans and loadouts in a SQLite database
(`T2R_DB`). Other settings are environment variables named `T2R_*`, documented where they are read.

## Update server (`tools/update_server`)

```bash
python tools/update_server/server.py --data <data folder> --port 7002
python tools/update_server/publish.py <client folder> --data <data folder> --channel stable --version <n>
```

See `tools/update_server/README.md` for the endpoints and `release/launcher/API.md` for the contract
with the launcher.

## Admin page and website

- `python tools/admin_site/admin.py --db <t2r.db> ...` - local admin page on 127.0.0.1 (see its README).
- `python tools/web/web.py --db <t2r.db> --news <news.json>` - serves `site/` with leaderboards and player
  pages. The site images (`site/assets/`) are not in the repository.

## Client (`winmm.dll`)

The shipped `winmm.dll` is built from source. The current client source is on the **`winmm-source`** branch
(newer client work branches off it, for example `winmm204-1201`). `winmm/` on `main` is an older copy from
before the client was built from source, and it does not hold the current netcode yet.

You do not need a prebuilt DLL from anyone. On `winmm-source`:

```bash
git checkout winmm-source
python tools/winmm_abi/build_winmm.py --slots 8 --out build/winmm
```

`build_winmm.py` needs no game files. Its docstring lists the toolchain: LLVM 19.1.7 (`clang-cl`, `lld-link`, ...)
and an xwin Windows sysroot under `T2R_TOOLS` (or `T2R_LLVM_BIN` / `T2R_WINSYSROOT`), plus `cmake` and `ninja`
on PATH. The build fetches safetyhook from GitHub. To run the DLL in game you also need a data build of your own
install (`t2r-data.bin`); `tools/winmm_abi/stamp_pack.py` writes that build's values into the DLL.

Where the multiplayer movement sync lives (on `winmm-source`):

- `winmm/src/net/game/net-replication.cpp`: `CaptureLocalState` builds the per-player State (position, rotation,
  root motion, health, weapon) that every peer sends each tick; `ApplyRemote` moves a remote player's puppet from
  the State it received. Damage, death and respawn are here too.
- `winmm/src/net/match/net-player.cpp`: remote players as puppets (spawn, teleport, reset).
- `winmm/src/net/protocol/net-protocol.hpp`, `net-state2.hpp`: the wire layout (`net-state2.hpp` = the packed State).
- `winmm/src/net/anim/`: animation sync. `anim-tx.cpp` captures the local player's animation commands,
  `anim-codec.cpp` is the bitstream, `anim-rx.cpp` replays them on the remote puppet.
- `winmm/src/net/online/net-transport.cpp`, `net-session.cpp`: sockets, peers, the relay.
- `tools/ext/netsmooth.c`: smoothing of remote players' motion in the in-game extension.

`tools/fetch_base_dll.py` and the byte patches in `tools/features/` belong to the old prebuilt-binary build.

## In-game extension (`tools/ext`)

```bash
python tools/ext/build_ext.py t2r-ext.dll --mode release
```

Generate the headers listed in `tools/ext/GENERATED.md` first. `--mode dev` builds faster for smoke tests.

## Tests

```bash
python tools/update_server/test_update_server.py
python tools/update_server/test_robustness.py
python tools/admin_site/test_admin.py
cd release/launcher && npm test
```

Each Python test file runs on its own (`python <file>`). Many tests in `tools/tests/` need a game
install or built data and skip or fail without them.
