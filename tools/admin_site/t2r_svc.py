#!/usr/bin/env python3
"""Server controls for the admin site (SERVERS tab).

Runs on the game host as the service user and drives systemd through `sudo -n` (the service user has a NOPASSWD rule).
The admin site calls it with fixed arguments only; every service name is checked against the table below.

  t2r_svc.py status  [--env live|test]                      health of every service as JSON (read-only)
  t2r_svc.py start   ACTION [SVC] [--env E] [--who NAME]    starts a background job, prints {"ok", "job"}
  t2r_svc.py job     ID                                     progress of a job as JSON
  t2r_svc.py actions                                        the last actions as JSON

ACTION: fix | restart SVC | restart-all | snapshot | checkpoint
Only one job runs at a time (flock). Every action is written to <home>/svc-actions.log with who asked for it.
"""
import fcntl
import glob
import json
import os
import re
import shutil
import socket
import sqlite3
import struct
import subprocess
import sys
import time

HOME = os.path.expanduser("~")

# name -> unit, label, what it is, when a restart helps, what a restart interrupts, delayed (the admin site itself goes down)
LIVE = {
    "home": os.path.join(HOME, "t2r-live"),
    "port": 7001,
    "units": [
        ("daemon", "t2r-daemon", "GAME SERVER",
         "Login, matchmaking, parties, friends, clans, chat. Every player talks to it.",
         "Players see NO ANSWER FROM THE SERVER, cannot queue, parties cannot ready up, or this page shows it jammed (thousands of threads, players turned away).",
         "About 40 s of title loop for everyone online. Running matches keep going and are picked up again; searches restart.", False),
        ("files", "t2r-files", "UPDATE + FILE SERVER",
         "Launcher updates, game downloads, clan pages, report uploads (play.twelve-weeks.com).",
         "Launcher stuck on CHECKING / downloads fail, or the database log (WAL) keeps growing because this server holds it open.",
         "Downloads and report clip uploads in progress are cut (the launcher retries downloads; a clip upload is lost).", False),
        ("relay", "t2r-relay", "UDP RELAY",
         "Carries game traffic for matches whose players cannot connect to each other directly.",
         "Relay matches lag badly (pings of 20000 ms on the scoreboard) or the relay log went silent.",
         "Every relay match running right now loses its connection. Direct and dedicated matches are not touched.", False),
        ("matchd", "t2r-matchd", "DEDICATED SERVER (EU)",
         "Runs dedicated matches in the EU region on this machine.",
         "EU dedicated matches do not start, freeze, or players time out loading into them.",
         "Every EU dedicated match running right now ends.", False),
        ("mdtun@nyc", "t2r-mdtun@nyc", "LINK TO NEW YORK",
         "Control link from the game server to the New York dedicated server.",
         "New York dedicated matches stop starting while players in that region queue.",
         "Nothing for running matches (control link only). New York matches cannot start for a few seconds.", False),
        ("mdtun@sfo", "t2r-mdtun@sfo", "LINK TO SAN FRANCISCO",
         "Control link from the game server to the San Francisco dedicated server.",
         "San Francisco dedicated matches stop starting.",
         "Nothing for running matches (control link only).", False),
        ("mdtun@sgp", "t2r-mdtun@sgp", "LINK TO SINGAPORE",
         "Control link from the game server to the Singapore dedicated server.",
         "Singapore dedicated matches stop starting.",
         "Nothing for running matches (control link only).", False),
        ("mdtun@sao", "t2r-mdtun@sao", "LINK TO SAO PAULO",
         "Control link from the game server to the Sao Paulo dedicated server.",
         "Sao Paulo dedicated matches stop starting.",
         "Nothing for running matches (control link only).", False),
        ("caddy", "t2r-caddy", "HTTPS FRONT",
         "The HTTPS door in front of the update server.",
         "The launcher reports certificate / HTTPS errors while the update server itself is up.",
         "A few seconds of failed launcher requests.", False),
        ("web", "t2r-web", "WEBSITE",
         "twelve-weeks.com, the player pages, the social editor.",
         "The website shows errors or old data while the tunnel is up.",
         "The website is down for a few seconds.", False),
        ("tunnel", "t2r-tunnel", "WEBSITE TUNNEL",
         "Carries twelve-weeks.com and this admin page to the internet.",
         "The website and this page do not load from outside although the website service runs.",
         "This page disconnects for ~10 s and reloads. The website is unreachable meanwhile.", True),
        ("admin", "t2r-admin", "ADMIN SITE",
         "This page.",
         "This page is slow or shows stale data.",
         "This page reloads after ~5 s. Nothing for players.", True),
    ],
}
TEST = {
    "home": os.path.join(HOME, "t2r-test"),
    "port": 7101,
    "units": [
        ("daemon", "t2r-test-daemon", "TEST GAME SERVER", "The test server's login and matchmaking.", "Test clients cannot connect or queue.", "Test players only.", False),
        ("relay", "t2r-test-relay", "TEST UDP RELAY", "Relay for test matches.", "Test relay matches lag.", "Test relay matches only.", False),
        ("matchd", "t2r-test-matchd", "TEST DEDICATED SERVER", "Dedicated matches on the test server.", "Test dedicated matches do not start.", "Test dedicated matches only.", False),
        ("update", "t2r-test-update", "TEST UPDATE SERVER", "Update server of the test build.", "Test launcher cannot update.", "Test downloads only.", False),
    ],
}
JOBS = os.path.join(HOME, "t2r-live", "svc-jobs")
ACTLOG = os.path.join(HOME, "t2r-live", "svc-actions.log")
DIAG = os.path.join(HOME, "t2r-live", "diag")
TS_RE = re.compile(rb"^\[(\d\d):(\d\d):(\d\d)\]")


def env_cfg(name):
    return TEST if name == "test" else LIVE


def unit_of(cfg, name):
    for u in cfg["units"]:
        if u[0] == name:
            return u
    return None


def sh(args, timeout=20):
    try:
        p = subprocess.run(args, capture_output=True, timeout=timeout)
        return p.returncode, p.stdout.decode("utf-8", "replace"), p.stderr.decode("utf-8", "replace")
    except subprocess.TimeoutExpired:
        return 124, "", "timed out after %d s" % timeout
    except OSError as e:
        return 127, "", str(e)


def readf(path, default=""):
    try:
        with open(path) as f:
            return f.read()
    except OSError:
        return default


# ---------------------------------------------------------------- facts

def daemon_log(cfg):
    logs = glob.glob(os.path.join(cfg["home"], "host*", "daemon.log"))
    return max(logs, key=lambda p: os.path.getmtime(p)) if logs else None


def unit_show(unit):
    rc, out, _ = sh(["systemctl", "show", unit, "-p", "ActiveState,SubState,NRestarts,ActiveEnterTimestampMonotonic,MainPID,LoadState"], 8)
    d = {}
    for ln in out.splitlines():
        k, _, v = ln.partition("=")
        d[k] = v
    return d


def unit_pids(unit):
    for base in ("/sys/fs/cgroup/system.slice", "/sys/fs/cgroup/systemd/system.slice"):
        p = os.path.join(base, unit + ".service", "cgroup.procs")
        if os.path.exists(p):
            return [int(x) for x in readf(p).split() if x.isdigit()]
    return []


def proc_ticks(pid):
    s = readf("/proc/%d/stat" % pid)
    if not s:
        return 0
    f = s.rsplit(")", 1)[-1].split()
    return int(f[11]) + int(f[12])  # utime + stime (fields 14, 15)


def proc_status(pid):
    d = {}
    for ln in readf("/proc/%d/status" % pid).splitlines():
        k, _, v = ln.partition(":")
        d[k] = v.strip()
    return d


def db_fds(pid, db):
    n = 0
    try:
        for fd in os.listdir("/proc/%d/fd" % pid):
            try:
                if os.readlink("/proc/%d/fd/%s" % (pid, fd)) == db:
                    n += 1
            except OSError:
                pass
    except OSError:
        pass
    return n


def cpu_sample():
    f = readf("/proc/stat").splitlines()[0].split()[1:]
    v = [int(x) for x in f]
    return sum(v), v[3] + v[4], v[7] if len(v) > 7 else 0  # total, idle+iowait, steal


def wal_info(db):
    """WAL frames in use (mxFrame) and frames already copied into the database (nBackfill), from the -shm header."""
    out = {"wal_mb": None, "used_mb": None, "lag_mb": None}
    try:
        out["wal_mb"] = round(os.path.getsize(db + "-wal") / 1048576, 1)
        with open(db + "-shm", "rb") as f:
            h = f.read(136)
        page = struct.unpack_from("<H", h, 14)[0]
        page = 65536 if page == 1 else page
        mx = struct.unpack_from("<I", h, 16)[0]
        nb = struct.unpack_from("<I", h, 96)[0]
        out["used_mb"] = round(mx * page / 1048576, 1)
        out["lag_mb"] = round(max(0, mx - nb) * page / 1048576, 1)
    except (OSError, struct.error):
        pass
    return out


def log_tail(path, nbytes):
    try:
        with open(path, "rb") as f:
            f.seek(0, 2)
            n = f.tell()
            f.seek(max(0, n - nbytes))
            return f.read().split(b"\n")[1:] if n > nbytes else f.read().split(b"\n")
    except OSError:
        return []


def recent(lines, window):
    """Lines of the last `window` seconds (log times are local wall clock HH:MM:SS, no date)."""
    t = time.localtime()
    now = t.tm_hour * 3600 + t.tm_min * 60 + t.tm_sec
    out = []
    for ln in reversed(lines):
        m = TS_RE.match(ln)
        if not m:
            continue
        s = int(m.group(1)) * 3600 + int(m.group(2)) * 60 + int(m.group(3))
        age = (now - s) % 86400
        if age > window and age < 43200:
            break
        if age <= window:
            out.append(ln)
    return out


def daemon_facts(cfg):
    d = {"log": None, "log_age_s": None, "refused_2m": 0, "db_wait_max_ms": 0, "db_lock": None, "conns": None, "close_wait": None, "accepts": None}
    path = daemon_log(cfg)
    if path:
        d["log"] = os.path.relpath(path, HOME)
        d["log_age_s"] = round(time.time() - os.path.getmtime(path))
        lines = log_tail(path, 4 << 20)
        for ln in recent(lines, 120):
            if b"too many connections" in ln:
                d["refused_2m"] += 1
            elif b"DB-WAIT" in ln:
                m = re.search(rb"DB-WAIT (\d+) ms", ln)
                if m:
                    d["db_wait_max_ms"] = max(d["db_wait_max_ms"], int(m.group(1)))
        for ln in reversed(lines[-20000:]):
            if b" DB-LOCK " in ln:
                m = re.search(rb"DB-LOCK (\d+) s: (\d+) locks held (\d+) ms \((\d+)%\) waited (\d+) ms", ln)
                if m:
                    d["db_lock"] = {"span_s": int(m.group(1)), "locks": int(m.group(2)), "held_pct": int(m.group(4)), "waited_ms": int(m.group(5))}
                break
    port = cfg["port"]
    rc, out, _ = sh(["ss", "-Htn", "state", "established", "( sport = :%d )" % port], 8)
    if rc == 0:
        d["conns"] = len([x for x in out.splitlines() if x.strip()])
    rc, out, _ = sh(["ss", "-Htn", "state", "close-wait", "( sport = :%d )" % port], 8)
    if rc == 0:
        d["close_wait"] = len([x for x in out.splitlines() if x.strip()])
    try:
        socket.create_connection(("127.0.0.1", port), timeout=2).close()
        d["accepts"] = True
    except OSError:
        d["accepts"] = False
    return d


def status(envname):
    cfg = env_cfg(envname)
    db = os.path.join(cfg["home"], "data", "t2r.db")
    up = float(readf("/proc/uptime", "0 0").split()[0])
    hz = os.sysconf("SC_CLK_TCK")
    units = []
    for name, unit, label, what, when, cost, delayed in cfg["units"]:
        s = unit_show(unit)
        if s.get("LoadState") == "not-found":
            continue
        pids = unit_pids(unit)
        mono = int(s.get("ActiveEnterTimestampMonotonic") or 0)
        units.append({"name": name, "unit": unit, "label": label, "what": what, "when": when, "cost": cost, "delayed": delayed,
                      "active": s.get("ActiveState", "?"), "sub": s.get("SubState", "?"), "restarts": int(s.get("NRestarts") or 0),
                      "uptime_s": round(up - mono / 1e6) if mono and s.get("ActiveState") == "active" else None, "pids": pids})
    c0 = cpu_sample()
    t0 = {p: proc_ticks(p) for u in units for p in u["pids"]}
    time.sleep(0.5)
    c1 = cpu_sample()
    tot = max(1, c1[0] - c0[0])
    for u in units:
        thr = rss = fds = ticks = 0
        for p in u["pids"]:
            st = proc_status(p)
            thr += int(st.get("Threads", "0") or 0)
            rss += int((st.get("VmRSS", "0 kB").split() or ["0"])[0])
            fds += db_fds(p, db)
            ticks += proc_ticks(p) - t0.get(p, 0)
        u.update({"threads": thr, "rss_mb": round(rss / 1024), "db_handles": fds, "cpu_pct": round(ticks / hz / 0.5 * 100)})
        del u["pids"]
    la = readf("/proc/loadavg", "0 0 0").split()[:3]
    mem = {}
    for ln in readf("/proc/meminfo").splitlines():
        k, _, v = ln.partition(":")
        mem[k] = int(v.split()[0]) if v.split() else 0
    du = shutil.disk_usage(cfg["home"] if os.path.isdir(cfg["home"]) else HOME)
    host = {"load": [float(x) for x in la], "cpus": os.cpu_count(), "busy_pct": round(100 * (tot - (c1[1] - c0[1])) / tot),
            "steal_pct": round(100 * (c1[2] - c0[2]) / tot), "mem_avail_mb": round(mem.get("MemAvailable", 0) / 1024),
            "mem_total_mb": round(mem.get("MemTotal", 0) / 1024), "disk_free_gb": round(du.free / 1e9, 1)}
    dbi = {"size_mb": round(os.path.getsize(db) / 1048576) if os.path.exists(db) else None}
    dbi.update(wal_info(db))
    dm = daemon_facts(cfg)
    relay_log = os.path.join(cfg["home"], "relay.log")
    # (the test relay is quiet without test matches: its log age says nothing there)
    relay_age = round(time.time() - os.path.getmtime(relay_log)) if os.path.exists(relay_log) and cfg is LIVE else None
    res = {"ok": True, "env": envname, "time": time.time(), "host": host, "db": dbi, "daemon": dm, "relay_log_age_s": relay_age, "units": units}
    res["verdicts"] = verdicts(res)
    res["job"] = running_job()
    return res


def verdicts(st):
    v = []
    add = lambda lvl, text, fix=None: v.append({"level": lvl, "text": text, "fix": fix})
    u = {x["name"]: x for x in st["units"]}
    d = st["daemon"]
    dmn = u.get("daemon")
    for x in st["units"]:
        if x["active"] != "active":
            add("bad", "%s is %s." % (x["label"], x["active"] if x["active"] != "activating" else "restarting over and over"), "restart:" + x["name"])
    if dmn and dmn["active"] == "active":
        if dmn["threads"] > 1500:
            add("bad", "Game server is jammed: %d threads waiting (healthy is a few hundred)." % dmn["threads"], "restart:daemon")
        if d["refused_2m"]:
            add("bad", "Game server turned players away %d times in the last 2 minutes (connection limit full)." % d["refused_2m"], "restart:daemon")
        if not d["accepts"]:
            add("bad", "Game server does not accept new connections.", "restart:daemon")
        if d["log_age_s"] is not None and d["log_age_s"] > 90:
            add("bad", "Game server log silent for %d s." % d["log_age_s"], "restart:daemon")
        w = d["db_wait_max_ms"]
        if w > 60000:
            add("bad", "Requests waited up to %d s for the database in the last 2 minutes." % (w // 1000), "restart:daemon")
        elif w > 5000:
            add("warn", "Requests waited up to %.1f s for the database in the last 2 minutes." % (w / 1000))
        if d["db_lock"] and d["db_lock"]["held_pct"] > 80:
            add("warn", "Database busy %d%% of the time (over 80%% queues every request)." % d["db_lock"]["held_pct"])
    used = st["db"].get("used_mb")
    if used is not None and used > 256:
        add("warn", "Database log (WAL) holds %d MB that cannot be folded back: every database write is slower. Usually the update server keeps it open." % used, "restart:files")
    if "relay" in u and u["relay"]["active"] == "active" and st["relay_log_age_s"] is not None and st["relay_log_age_s"] > 180:
        add("bad", "Relay log silent for %d s." % st["relay_log_age_s"], "restart:relay")
    h = st["host"]
    if h["steal_pct"] > 25:
        add("warn", "The cloud provider is taking %d%% of this machine's CPU (steal). Everything runs slower; a restart does not help. A bigger / dedicated-CPU droplet does." % h["steal_pct"])
    if h["load"][0] > 4 * (h["cpus"] or 1):
        add("warn", "Machine overloaded: load %.0f on %d CPUs." % (h["load"][0], h["cpus"]))
    if h["mem_avail_mb"] < 300:
        add("warn", "Only %d MB memory free." % h["mem_avail_mb"])
    if h["disk_free_gb"] < 5:
        add("warn", "Only %.1f GB disk free." % h["disk_free_gb"])
    if not v:
        add("ok", "Everything looks healthy.")
    return v


# ---------------------------------------------------------------- jobs

def running_job():
    try:
        with open(os.path.join(JOBS, ".lock"), "a+") as f:
            try:
                fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
                fcntl.flock(f, fcntl.LOCK_UN)
                return None
            except OSError:
                f.seek(0)
                return f.read().strip() or "?"
    except OSError:
        return None


class Job:
    def __init__(self, jid, action, svc, envname, who):
        self.path = os.path.join(JOBS, jid + ".json")
        self.d = {"id": jid, "action": action, "svc": svc, "env": envname, "who": who, "started": time.time(), "done": False, "ok": None, "steps": []}
        self.save()

    def save(self):
        tmp = self.path + ".tmp"
        with open(tmp, "w") as f:
            json.dump(self.d, f)
        os.replace(tmp, self.path)

    def step(self, text, level="info"):
        self.d["steps"].append({"t": time.time(), "text": text, "level": level})
        self.save()

    def finish(self, ok):
        self.d["done"] = True
        self.d["ok"] = ok
        self.d["ended"] = time.time()
        self.save()


def actlog(who, envname, text):
    with open(ACTLOG, "a") as f:
        f.write("%s\t%s\t%s\t%s\n" % (time.strftime("%Y-%m-%d %H:%M:%S"), who, envname, text))


def wait_active(unit, secs):
    end = time.time() + secs
    while time.time() < end:
        if unit_show(unit).get("ActiveState") == "active":
            return True
        time.sleep(1)
    return False


def restart_unit(job, cfg, name):
    u = unit_of(cfg, name)
    if not u:
        job.step("Unknown service %s." % name, "bad")
        return False
    _, unit, label, _, _, _, delayed = u
    if delayed:
        rc, _, err = sh(["sudo", "-n", "systemd-run", "--quiet", "--on-active=4", "--unit=t2r-svc-%s-%d" % (re.sub(r"[^a-z0-9]", "-", name), time.time()),
                         "/bin/systemctl", "restart", unit], 20)
        job.step("%s restarts in 4 s (this page reloads)." % label if rc == 0 else "%s: restart could not be scheduled: %s" % (label, err.strip()[-200:]), "ok" if rc == 0 else "bad")
        return rc == 0
    if name == "daemon":
        db = os.path.join(cfg["home"], "data", "t2r.db")
        try:
            open(db + ".skipcheck", "a").close()  # a planned restart: the start skips the long database check
        except OSError:
            pass
    job.step("Restarting %s ..." % label)
    t0 = time.time()
    rc, _, err = sh(["sudo", "-n", "systemctl", "restart", unit], 120)
    if rc != 0:
        job.step("%s: restart failed: %s" % (label, err.strip()[-300:]), "bad")
        return False
    if not wait_active(unit, 30):
        job.step("%s did not come back as active within 30 s." % label, "bad")
        return False
    if name == "daemon":
        end = time.time() + 60
        ok = False
        while time.time() < end:
            try:
                socket.create_connection(("127.0.0.1", cfg["port"]), timeout=2).close()
                ok = True
                break
            except OSError:
                time.sleep(1)
        if not ok:
            job.step("%s runs but does not accept connections yet (60 s)." % label, "warn")
            return False
    job.step("%s is back (%.0f s)." % (label, time.time() - t0), "ok")
    return True


def checkpoint(job, cfg):
    db = os.path.join(cfg["home"], "data", "t2r.db")
    w0 = wal_info(db)
    job.step("Database log before: %s MB in use, %s MB not yet folded back." % (w0["used_mb"], w0["lag_mb"]))
    try:
        c = sqlite3.connect(db, timeout=5)
        busy, log, done = c.execute("PRAGMA wal_checkpoint(PASSIVE)").fetchone()
        if log >= 0 and done >= log:
            c.execute("PRAGMA busy_timeout=800")
            c.execute("PRAGMA wal_checkpoint(TRUNCATE)").fetchone()
        c.close()
    except sqlite3.Error as e:
        job.step("Folding back failed: %s" % e, "bad")
        return False
    w1 = wal_info(db)
    lvl = "ok" if (w1["used_mb"] or 0) < 64 else "warn"
    job.step("Database log after: %s MB in use, file %s MB." % (w1["used_mb"], w1["wal_mb"]), lvl)
    return True


def snapshot(job, cfg, envname, st=None):
    d = os.path.join(DIAG, "svc-" + time.strftime("%m%d-%H%M%S"))
    os.makedirs(d, exist_ok=True)
    st = st or status(envname)
    with open(os.path.join(d, "status.json"), "w") as f:
        json.dump(st, f, indent=1)
    for u in cfg["units"]:
        if u[0] in ("daemon", "files"):
            hist = {}
            for p in unit_pids(u[1]):
                for t in glob.glob("/proc/%d/task/*/wchan" % p):
                    w = readf(t) or "?"
                    hist[w] = hist.get(w, 0) + 1
            with open(os.path.join(d, "wchan-%s.txt" % u[0]), "w") as f:
                f.write("\n".join("%6d %s" % (n, w) for w, n in sorted(hist.items(), key=lambda x: -x[1])))
    dl = daemon_log(cfg)
    if dl:
        with open(os.path.join(d, "daemon-tail.log"), "wb") as f:
            f.write(b"\n".join(log_tail(dl, 2 << 20)))
    rl = os.path.join(cfg["home"], "relay.log")
    if os.path.exists(rl):
        with open(os.path.join(d, "relay-tail.log"), "wb") as f:
            f.write(b"\n".join(log_tail(rl, 128 << 10)))
    for name, args in (("top.txt", ["top", "-b", "-n1", "-w", "200"]), ("ss.txt", ["ss", "-s"]), ("vmstat.txt", ["vmstat", "1", "3"])):
        with open(os.path.join(d, name), "w") as f:
            f.write(sh(args, 10)[1])
    old = sorted(glob.glob(os.path.join(DIAG, "svc-*")))[:-30]
    for o in old:
        shutil.rmtree(o, ignore_errors=True)
    job.step("Diagnostics saved: %s" % os.path.relpath(d, HOME), "ok")
    return st


def do_fix(job, cfg, envname):
    st = snapshot(job, cfg, envname)
    u = {x["name"]: x for x in st["units"]}
    d = st["daemon"]
    did = False
    ok = True
    dmn = u.get("daemon")
    why = []
    if dmn:
        if dmn["active"] != "active":
            why.append("not running")
        else:
            if dmn["threads"] > 1500:
                why.append("%d threads" % dmn["threads"])
            if d["refused_2m"] >= 5:
                why.append("turned players away %d times" % d["refused_2m"])
            if d["db_wait_max_ms"] > 60000:
                why.append("database waits up to %d s" % (d["db_wait_max_ms"] // 1000))
            if d["log_age_s"] is not None and d["log_age_s"] > 90:
                why.append("log silent %d s" % d["log_age_s"])
            if d["accepts"] is False:
                why.append("not accepting connections")
    if why:
        job.step("Game server jammed (%s)." % ", ".join(why), "warn")
        ok &= restart_unit(job, cfg, "daemon")
        did = True
    else:
        job.step("Game server OK.", "ok")
    used = st["db"].get("used_mb")
    if used is not None and used > 256:
        job.step("Database log holds %d MB." % used, "warn")
        checkpoint(job, cfg)
        if (wal_info(os.path.join(cfg["home"], "data", "t2r.db")).get("used_mb") or 0) > 256 and "files" in u:
            job.step("Still pinned: restarting the update server to let go of the database log.")
            ok &= restart_unit(job, cfg, "files")
            time.sleep(3)
            checkpoint(job, cfg)
        did = True
    for x in st["units"]:
        if x["name"] != "daemon" and x["active"] != "active":
            job.step("%s is %s." % (x["label"], x["active"]), "warn")
            ok &= restart_unit(job, cfg, x["name"])
            did = True
    if "relay" in u and u["relay"]["active"] == "active" and st["relay_log_age_s"] is not None and st["relay_log_age_s"] > 180:
        job.step("Relay log silent for %d s." % st["relay_log_age_s"], "warn")
        ok &= restart_unit(job, cfg, "relay")
        did = True
    if not did:
        job.step("Nothing needed fixing.", "ok")
    else:
        job.step("Checking again in 10 s ...")
        time.sleep(10)
    for v in status(envname)["verdicts"]:
        job.step("Now: " + v["text"], v["level"])
    return ok


def do_restart_all(job, cfg, envname):
    snapshot(job, cfg, envname)
    ok = True
    order = [u[0] for u in cfg["units"] if not u[6]] + [u[0] for u in cfg["units"] if u[6]]
    for name in order:
        if unit_show(unit_of(cfg, name)[1]).get("LoadState") == "not-found":
            continue
        ok &= restart_unit(job, cfg, name)
    return ok


def run_job(jid, action, svc, envname, who):
    cfg = env_cfg(envname)
    job = Job(jid, action, svc, envname, who)
    ok = False
    try:
        if action == "fix":
            ok = do_fix(job, cfg, envname)
        elif action == "restart":
            ok = restart_unit(job, cfg, svc)
        elif action == "restart-all":
            ok = do_restart_all(job, cfg, envname)
        elif action == "snapshot":
            snapshot(job, cfg, envname)
            ok = True
        elif action == "checkpoint":
            ok = checkpoint(job, cfg)
    except Exception as e:  # the page must always see the job end
        job.step("Stopped by an error: %r" % e, "bad")
    job.finish(bool(ok))
    actlog(who, envname, "%s %s -> %s" % (action, svc or "", "ok" if ok else "FAILED"))


def start(action, svc, envname, who):
    if action not in ("fix", "restart", "restart-all", "snapshot", "checkpoint"):
        return {"ok": False, "error": "unknown action"}
    cfg = env_cfg(envname)
    if action == "restart" and not unit_of(cfg, svc):
        return {"ok": False, "error": "unknown service"}
    os.makedirs(JOBS, exist_ok=True)
    lockf = open(os.path.join(JOBS, ".lock"), "a+")
    try:
        fcntl.flock(lockf, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except OSError:
        lockf.seek(0)
        return {"ok": False, "error": "another action is still running", "job": lockf.read().strip()}
    jid = time.strftime("%m%d-%H%M%S") + "-" + action
    lockf.seek(0)
    lockf.truncate()
    lockf.write(jid)
    lockf.flush()
    Job(jid, action, svc, envname, who)  # exists before the reply, so the first poll finds it
    actlog(who, envname, "start %s %s" % (action, svc or ""))
    if os.fork() == 0:
        os.setsid()
        if os.fork() == 0:
            dn = os.open(os.devnull, os.O_RDWR)
            for fd in (0, 1, 2):
                os.dup2(dn, fd)
            try:
                run_job(jid, action, svc, envname, who)
            finally:
                os._exit(0)  # the inherited lock is released with the last descriptor
        os._exit(0)
    os.wait()
    lockf.close()  # this process lets go; the job's copy of the descriptor keeps the lock
    for old in sorted(glob.glob(os.path.join(JOBS, "*.json")))[:-50]:
        try:
            os.remove(old)
        except OSError:
            pass
    return {"ok": True, "job": jid}


def job_get(jid):
    if not re.fullmatch(r"[0-9a-z-]{1,40}", jid or ""):
        return {"ok": False, "error": "bad job id"}
    try:
        with open(os.path.join(JOBS, jid + ".json")) as f:
            d = json.load(f)
        d["ok_read"] = True
        return d
    except (OSError, ValueError):
        return {"ok": False, "error": "no such job"}


def actions():
    lines = readf(ACTLOG).splitlines()[-40:]
    out = []
    for ln in reversed(lines):
        p = ln.split("\t")
        if len(p) == 4:
            out.append({"time": p[0], "who": p[1], "env": p[2], "text": p[3]})
    return {"ok": True, "actions": out}


def main(argv):
    opts = {"--env": "live", "--who": "?"}
    args = []
    i = 0
    while i < len(argv):
        if argv[i] in opts and i + 1 < len(argv):
            opts[argv[i]] = argv[i + 1]
            i += 2
        else:
            args.append(argv[i])
            i += 1
    envname = "test" if opts["--env"] == "test" else "live"
    who = re.sub(r"[^\w .:@()-]", "", opts["--who"])[:60] or "?"
    cmd = args[0] if args else "status"
    if cmd == "status":
        r = status(envname)
    elif cmd == "start" and len(args) >= 2:
        r = start(args[1], args[2] if len(args) > 2 else "", envname, who)
    elif cmd == "job" and len(args) == 2:
        r = job_get(args[1])
    elif cmd == "actions":
        r = actions()
    else:
        r = {"ok": False, "error": "usage: status | start ACTION [SVC] | job ID | actions"}
    sys.stdout.write(json.dumps(r))


if __name__ == "__main__":
    main(sys.argv[1:])
