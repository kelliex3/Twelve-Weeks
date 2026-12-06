#!/usr/bin/env python3
"""partybots.py - replays the party failures players hit (12-05 / 12-06) against a LOCAL test daemon with fake game clients.

Runs on a test box only (loopback, its own port, its own fresh DB; never a live server). Every scenario starts a fresh daemon
(T2R_DEDICATED=2 against a fake match-server region in this script, like the live dedicated-only setup), builds parties through the real
social ops (friend request, accept, invite, join), drives the real session protocol (0x0f login, 0x0e hello, 0x01 FIND MATCH, 0x02 leave
search, 0x05 / 0x15 keepalives, 0x09 loaded) and records every match start (0x04) each fake game receives.

The pass rule for every party in every scenario: in each match start, the party is in the roster whole or not at all, and every member in
the roster received that start on its own socket. Scenario-specific checks are listed with each scenario.

USAGE (Linux test box):  python3 partybots.py DAEMON_BINARY [scenario ...]      (default: all)
  env PB_PORT (7301), PB_DIR (./pb-runs: one dir per scenario with its daemon.log), PB_TOOLS (a tools dir copied into each run, optional). Scenarios: full leave crash race crashload unready nine disband disband_old
Tokens are random per run and never printed; bots are named PB-*.
"""
import json, os, secrets, shutil, socket, sqlite3, struct, subprocess, sys, tempfile, threading, time

HOST = "127.0.0.1"
BASE_PORT = int(os.environ.get("PB_PORT", "7301"))
PORT = BASE_PORT  # (each daemon moves on by 20: a port the last daemon or fake region held may not be free yet)
RPORT = PORT + 10  # fake region control port
PB_DIR = os.path.abspath(os.environ.get("PB_DIR", "pb-runs"))
S = dict(state=1, search=2, add=3, accept=4, remove=5, invite=6, join=7, decline=8, leave=9, kick=10, ready=12, psay=15, pchat=16)
T0 = time.time()


def ts():
    return "%7.2f" % (time.time() - T0)


def say(*a):
    print(ts(), *a, flush=True)


def frame(op, payload=b""):
    body = bytes([op]) + payload
    return struct.pack("<H", len(body)) + body


def read_frame(sock):
    h = b""
    while len(h) < 2:
        d = sock.recv(2 - len(h))
        if not d:
            raise ConnectionError("closed")
        h += d
    n = struct.unpack("<H", h)[0]
    b = b""
    while len(b) < n:
        d = sock.recv(n - len(b))
        if not d:
            raise ConnectionError("closed")
        b += d
    return b[0], b[1:]


def connect():
    assert HOST == "127.0.0.1"
    return socket.create_connection((HOST, PORT), timeout=8)


# ------------------------------------------------------------------ fake region (the match server's control link)
class FakeRegion:
    def __init__(self, port):
        self.srv = socket.socket()
        self.srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        self.srv.bind((HOST, port))
        self.srv.listen(8)
        self.lines = []
        self.conns = []
        threading.Thread(target=self.accept, daemon=True).start()

    def accept(self):
        while True:
            try:
                c, _ = self.srv.accept()
            except OSError:
                return
            self.conns.append(c)
            threading.Thread(target=self.serve, args=(c,), daemon=True).start()

    def serve(self, c):
        f = c.makefile("r")
        first = True
        try:
            for line in f:
                try:
                    v = json.loads(line)
                except Exception:
                    continue
                if first:
                    first = False
                    continue
                if v.get("op") == "ping":
                    c.sendall((json.dumps({"ev": "pong", "t": v.get("t"), "matches": 0}) + "\n").encode())
                    continue
                self.lines.append(v)
        except Exception:
            pass

    def close(self):
        for c in [self.srv] + self.conns:
            try:
                c.close()
            except Exception:
                pass


# ------------------------------------------------------------------ the fake game
class Bot:
    ALL = []

    def __init__(self, name, load=True):
        self.name, self.token, self.load = name, secrets.token_hex(32), load
        self.sock, self.starts, self.closes, self.ka = None, [], 0, True
        self.cancelled = []  # starts the daemon called off before the countdown (0x03 back to searching right after)
        self.lk = threading.Lock()
        Bot.ALL.append(self)

    def hello(self):
        s = connect()
        s.settimeout(None)
        nm = self.name.encode()[:31].ljust(32, b"\0")
        s.sendall(frame(0x0F, b"\x1c" + self.token.encode() + b"\x01\x02\x07") + frame(0x0E, b"\x1c" + secrets.token_bytes(8) + nm))
        self.sock = s
        threading.Thread(target=self.reader, args=(s,), daemon=True).start()
        threading.Thread(target=self.keepalive, args=(s,), daemon=True).start()

    def send(self, data):
        try:
            self.sock.sendall(data)
        except Exception as e:
            say(self.name, "send failed", type(e).__name__)

    def search(self):
        nm = self.name.encode()[:31].ljust(32, b"\0")
        self.send(frame(0x01, b"\x1c" + secrets.token_bytes(8) + nm))

    def leave_search(self):
        self.send(frame(0x02))

    def crash(self):
        s, self.sock = self.sock, None
        try:
            s.setsockopt(socket.SOL_SOCKET, socket.SO_LINGER, struct.pack("ii", 1, 0))  # RST, like a killed process
            s.shutdown(socket.SHUT_RDWR)  # (wakes this bot's reader blocked in recv: on Linux the close waits for it otherwise)
            s.close()
        except Exception:
            pass

    def keepalive(self, s):
        while self.sock is s:
            time.sleep(1.5)
            if self.ka and self.sock is s:
                try:
                    s.sendall(frame(0x05) + frame(0x15))
                except Exception:
                    return

    def reader(self, s):
        try:
            while True:
                op, pl = read_frame(s)
                if op == 0x04:
                    roster = tuple(sorted(b.name for b in Bot.ALL if b.name.encode() in pl))
                    with self.lk:
                        self.starts.append((time.time(), roster))
                    if self.load:
                        threading.Timer(1.0, lambda: self.sock is s and self._loaded(s)).start()
                elif op == 0x03:
                    with self.lk:
                        if self.starts and time.time() - self.starts[-1][0] < 15.0:
                            self.cancelled.append(self.starts.pop())
                elif op == 0x0D:
                    self.closes += 1
        except Exception:
            pass

    def _loaded(self, s):
        try:
            s.sendall(frame(0x09))
        except Exception:
            pass

    def social(self, sub, arg="", timeout=10.0):
        """one 0xD8 request on its own short connection -> (reply dict or None on no answer, seconds)"""
        t = time.time()
        s = connect()
        try:
            s.sendall(frame(0xD8, self.token.encode() + bytes([1, 0, S[sub]]) + arg.encode()))
            s.settimeout(timeout)
            while True:
                op, pl = read_frame(s)
                if op == 0xD9:
                    return json.loads(pl.decode("utf-8", "replace")), time.time() - t
        except (socket.timeout, ConnectionError, OSError):
            return None, time.time() - t
        finally:
            s.close()

    def me_id(self):
        r, _ = self.social("state")
        return ((r or {}).get("me") or {}).get("id")

    def roster_starts(self):
        with self.lk:
            return list(self.starts)


def make_party(lead, mates):
    lid = lead.me_id()
    for m in mates:
        mid = m.me_id()
        r1, _ = lead.social("add", mid)
        r2, _ = m.social("accept", lid)
        r3, _ = lead.social("invite", mid)
        r4, _ = m.social("join", lid)
        if not (r4 or {}).get("ok"):
            raise RuntimeError("party join failed for %s: add %s accept %s invite %s join %s" % (
                m.name, (r1 or {}).get("err"), (r2 or {}).get("err"), (r3 or {}).get("err"), (r4 or {}).get("err")))
    r, _ = lead.social("state")
    n = len(((r or {}).get("party") or {}).get("members") or [])
    if n != 1 + len(mates):
        raise RuntimeError("party of %s has %d members, wanted %d" % (lead.name, n, 1 + len(mates)))
    return [lead] + list(mates)


# ------------------------------------------------------------------ the daemon under test
class Daemon:
    N = 0

    def __init__(self, binary, tag, extra=None):
        global PORT, RPORT
        PORT = BASE_PORT + 20 * Daemon.N  # (a fresh port pair per daemon)
        RPORT = PORT + 10
        Daemon.N += 1
        self.dir = tempfile.mkdtemp(prefix="pb-%s-" % tag, dir=PB_DIR)
        self.region = FakeRegion(RPORT)
        env = dict(os.environ)
        env.update({
            "T2R_HOST": HOST, "T2R_PORT": str(PORT), "T2R_DB": os.path.join(self.dir, "t2r.db"),
            "T2R_TOOLS_DIR": os.path.join(self.dir, "tools"),
            "T2R_DEDICATED": "2", "T2R_REGIONS": "loc=127.0.0.1:%d:%d" % (PORT + 11, RPORT), "T2R_MATCHD_SECRET": secrets.token_hex(16),
            "T2R_DED_ALLOW_LOOPBACK": "1", "T2R_PUB_IP": HOST, "T2R_STEAM_ONLY": "0", "T2R_SP_GATE": "0", "T2R_AFK_KICK_S": "0",
            "T2R_HWID_REQUIRE": "0", "T2R_PING_MAX": "0", "T2R_PING_KICK_MS": "0", "T2R_MAP_VOTE": "0", "T2R_PRE_COUNTDOWN": "1",
            "T2R_COUNTDOWN": "3", "T2R_MM_SIMPLE_WAIT_S": "6", "T2R_JIP_GAP_ONLY": "0", "T2R_JIP_MAX_PROG": "0.4",
        })
        env.update(extra or {})
        os.makedirs(env["T2R_TOOLS_DIR"], exist_ok=True)
        src_tools = os.environ.get("PB_TOOLS", "")
        if src_tools and os.path.isdir(src_tools):
            shutil.rmtree(env["T2R_TOOLS_DIR"])
            shutil.copytree(src_tools, env["T2R_TOOLS_DIR"])
        self.env = env
        self.log = open(os.path.join(self.dir, "daemon.log"), "w")
        self.p = subprocess.Popen([binary, "serve"], env=env, stdout=self.log, stderr=subprocess.STDOUT, cwd=self.dir)
        for _ in range(100):
            try:
                socket.create_connection((HOST, PORT), timeout=1).close()
                break
            except OSError:
                time.sleep(0.2)
        time.sleep(1.5)

    def text(self):
        self.log.flush()
        return open(os.path.join(self.dir, "daemon.log"), errors="replace").read()

    def stop(self):
        self.p.terminate()  # (this child's PID only)
        try:
            self.p.wait(10)
        except subprocess.TimeoutExpired:
            self.p.kill()
        self.region.close()
        self.log.close()


# ------------------------------------------------------------------ checks
class Result:
    def __init__(self):
        self.ok, self.fail = [], []

    def check(self, cond, what):
        (self.ok if cond else self.fail).append(what)
        say("ok  " if cond else "FAIL", what)


def party_whole(res, party, label):
    """every start any bot got: the party is in it whole or not at all, and every member in it got that start itself"""
    names = {b.name for b in party}
    seen = {}
    for b in Bot.ALL:
        for t, r in b.roster_starts():
            seen.setdefault(r, set()).add(b.name)
    bad = []
    for r, got in seen.items():
        inr = names & set(r)
        if inr and inr != names:
            bad.append("split roster %s" % (",".join(r)))
        miss = inr - got
        if miss:
            bad.append("start never reached %s (roster %s)" % (",".join(sorted(miss)), ",".join(r)))
    res.check(not bad, "%s: party %s whole in every match start, start reached every member%s" % (label, "+".join(sorted(names)), (" - " + "; ".join(bad)) if bad else ""))
    return not bad


def got_start(bots, after=0.0):
    return all(any(t >= after for t, _ in b.roster_starts()) for b in bots)


def none_start(bots, after=0.0):
    return not any(any(t >= after for t, _ in b.roster_starts()) for b in bots)


def wait(cond, secs):
    t = time.time()
    while time.time() - t < secs:
        if cond():
            return True
        time.sleep(0.25)
    return cond()


def bots(prefix, n, **kw):
    out = [Bot("PB-%s%d" % (prefix, i), **kw) for i in range(n)]
    for b in out:
        b.hello()
    return out


# ------------------------------------------------------------------ scenarios
def sc_full(binary, res):
    """baseline: party of 4 + 4 solos = a full lobby: one start, all 8, the party whole"""
    d = Daemon(binary, "full")
    try:
        p = bots("L", 4)
        s = bots("S", 4)
        time.sleep(1)
        party = make_party(p[0], p[1:])
        p[0].search()
        time.sleep(0.5)
        for b in p[1:] + s:
            b.search()
        res.check(wait(lambda: got_start(p + s), 25), "full: all 8 got the match start")
        party_whole(res, party, "full")
    finally:
        d.stop()


def sc_leave(binary, res):
    """a mate's game leaves the search page in the same second the lobby fills, then keeps sending keepalives from the menu"""
    d = Daemon(binary, "leave")
    try:
        p = bots("L", 4)
        s = bots("S", 4)
        time.sleep(1)
        party = make_party(p[0], p[1:])
        p[0].search()
        time.sleep(0.5)
        for b in p[1:] + s[:3]:
            b.search()
        time.sleep(4)  # (settle)
        p[2].leave_search()
        s[3].search()  # the 8th searcher in the same second
        time.sleep(14)  # keepalives from the menu keep coming (Bot.keepalive)
        res.check(none_start(party), "leave: no party member got a start while the mate was off the search page (14 s of its keepalives)")
        # (the 4 solos may have started without the party: a party of 4 alone has no match, 4 new solos come)
        t = time.time()
        s2 = bots("T", 4)
        p[2].search()
        time.sleep(0.5)
        for b in s2:
            b.search()
        ok = wait(lambda: got_start(party, t), 30)
        res.check(ok, "leave: the mate searches again - the whole party gets its start")
        party_whole(res, party, "leave")
        lg = d.text()
        res.check("PARTY-GATE" in lg or "off the searching page" in lg or "left the searching page" in lg, "leave: the daemon logged why the party waited")
    finally:
        d.stop()


def sc_crash(binary, res):
    """a mate's game crashes while searching (socket reset, still listed in the queue), the lobby fills; it restarts and searches again"""
    d = Daemon(binary, "crash")
    try:
        p = bots("L", 4)
        s = bots("S", 4)
        time.sleep(1)
        party = make_party(p[0], p[1:])
        p[0].search()
        time.sleep(0.5)
        for b in p[1:]:
            b.search()
        time.sleep(4)
        p[3].crash()
        time.sleep(1)  # (the reset reaches the daemon; a crash and the 8th searcher in the same few ms is not this case)
        for b in s:
            b.search()
        time.sleep(8)
        res.check(none_start(party), "crash: nobody of the party got a start while a mate's game was gone (8 s)")
        t = time.time()
        s2 = bots("T", 4)
        p[3].hello()  # restarted game: new socket, menu presence, then its search
        time.sleep(1)
        p[3].search()
        for b in s2:
            b.search()
        ok = wait(lambda: got_start(party, t), 40)
        res.check(ok, "crash: the restarted mate searches - the whole party gets its start")
        party_whole(res, party, "crash")
    finally:
        d.stop()


def sc_race(binary, res):
    """party start race (report pass): a mate's game searches, leaves and closes its socket in the same moment the 8th searcher fills the
    lobby (ops 0x1 / 0x2, then a broken pipe on START-MATCH). Three rounds. Pass: the party is never split, no party member starts while the
    mate is gone, and the party starts whole once the mate is back (with 4 new solos)."""
    for rnd_i in range(3):
        Bot.ALL.clear()
        d = Daemon(binary, "race%d" % rnd_i)
        try:
            p = bots("L", 4)
            s = bots("S", 4)
            time.sleep(1)
            party = make_party(p[0], p[1:])
            p[0].search()
            time.sleep(0.5)
            for b in p[1:] + s[:3]:
                b.search()
            time.sleep(4)
            p[1].search()
            p[1].leave_search()
            s[3].search()
            p[1].crash()
            time.sleep(8)
            res.check(none_start(party), "race%d: no party member started while the mate was gone" % rnd_i)
            t = time.time()
            s2 = bots("T", 4)
            p[1].hello()
            time.sleep(1)
            p[1].search()
            for b in s2:
                b.search()
            res.check(wait(lambda: got_start(party, t), 30), "race%d: the mate is back - the whole party gets its start" % rnd_i)
            party_whole(res, party, "race%d" % rnd_i)
        finally:
            d.stop()


def sc_crashload(binary, res):
    """a mate's game crashes while the level loads (after the start); it restarts and searches: the start of the SAME match comes again"""
    d = Daemon(binary, "crashload")
    try:
        p = bots("L", 4)
        s = bots("S", 4)
        p[3].load = False
        time.sleep(1)
        party = make_party(p[0], p[1:])
        p[0].search()
        time.sleep(0.5)
        for b in p[1:] + s:
            b.search()
        if not wait(lambda: got_start(p + s), 25):
            res.check(False, "crashload: the first match started")
            return
        first = p[0].roster_starts()[-1][1]
        p[3].crash()
        time.sleep(2)
        t = time.time()
        p[3].load = True
        p[3].hello()
        time.sleep(1)
        p[3].search()
        ok = wait(lambda: got_start([p[3]], t), 20)
        again = [r for tt, r in p[3].roster_starts() if tt >= t]
        res.check(ok and again and again[-1] == first, "crashload: the restarted mate gets the start of its party's match again (%s)" % (",".join(again[-1]) if again else "none"))
        party_whole(res, party, "crashload")
    finally:
        d.stop()


def sc_unready(binary, res):
    """a mate stays unready (never searches); the lead and the rest search with 4 solos: the party waits, the solos are not blocked"""
    d = Daemon(binary, "unready")
    try:
        p = bots("L", 4)
        s = bots("S", 4)
        time.sleep(1)
        party = make_party(p[0], p[1:])
        p[0].search()
        time.sleep(0.5)
        for b in [p[1], p[3]] + s:
            b.search()
        ok_s = wait(lambda: got_start(s), 45)
        res.check(none_start(party), "unready: no party member got a start while one mate was not searching")
        res.check(ok_s, "unready: the 4 solos started without the waiting party")
        t = time.time()
        s2 = bots("T", 4)
        p[2].search()
        time.sleep(0.5)
        for b in s2:
            b.search()
        ok = wait(lambda: got_start(party, t), 40)
        res.check(ok, "unready: the mate searches - the party starts with 4 new solos")
        party_whole(res, party, "unready")
    finally:
        d.stop()


def sc_nine(binary, res):
    """a full lobby and one more: party of 3 + 6 solos; then party of 4 + 5 solos"""
    for n_party, n_solo, tag in ((3, 6, "nine3"), (4, 5, "nine4")):
        Bot.ALL.clear()
        d = Daemon(binary, tag)
        try:
            p = bots("L", n_party)
            s = bots("S", n_solo)
            time.sleep(1)
            party = make_party(p[0], p[1:])
            p[0].search()
            time.sleep(0.5)
            for b in p[1:] + s:
                b.search()
            res.check(wait(lambda: sum(1 for b in p + s if b.roster_starts()) >= 8, 40), "%s: a match of 8 started" % tag)
            time.sleep(2)
            party_whole(res, party, tag)
        finally:
            d.stop()


def _disband(binary, res, fast):
    tag = "disband" if fast else "disband_old"
    d = Daemon(binary, tag, None if fast else {"T2R_PARTY_FAST": "0"})
    try:
        p = bots("L", 4)
        time.sleep(1)
        make_party(p[0], p[1:])
        # load: 40 pollers on social state + chat writes, and the database write lock held from outside for 25 s (the 04:0x jam)
        stop = [False]

        def poll(b):
            while not stop[0]:
                b.social("state", timeout=15)
                time.sleep(0.2)
        crowd = bots("C", 20)
        for b in crowd:
            for _ in range(2):
                threading.Thread(target=poll, args=(b,), daemon=True).start()
        db = sqlite3.connect(d.env["T2R_DB"], timeout=30, isolation_level=None)
        db.execute("BEGIN IMMEDIATE")
        say(tag, "database write lock held from outside")
        time.sleep(1)
        r1, t1 = p[1].social("ready", "0")
        r2, t2 = p[2].social("leave")
        r3, t3 = p[0].social("leave")  # the leader: DISBAND
        db.execute("ROLLBACK")
        db.close()
        stop[0] = True
        time.sleep(1)
        st, _ = p[3].social("state")
        gone = not (st or {}).get("party")
        line = "unready %s in %.1f s, leave %s in %.1f s, disband %s in %.1f s, party gone afterwards %s" % (
            "ok" if (r1 or {}).get("ok") else ("NO ANSWER" if r1 is None else r1.get("err")), t1,
            "ok" if (r2 or {}).get("ok") else ("NO ANSWER" if r2 is None else r2.get("err")), t2,
            "ok" if (r3 or {}).get("ok") else ("NO ANSWER" if r3 is None else r3.get("err")), t3, gone)
        if fast:
            res.check(all((r or {}).get("ok") for r in (r1, r2, r3)) and max(t1, t2, t3) < 3.0 and gone, "disband: under a database jam " + line)
        else:
            say("disband_old (T2R_PARTY_FAST=0, the old path, for comparison):", line)
            res.ok.append("disband_old (reference, old path): " + line)
    finally:
        d.stop()


def sc_disband(binary, res):
    _disband(binary, res, True)


def sc_disband_old(binary, res):
    _disband(binary, res, False)


SCEN = dict(full=sc_full, leave=sc_leave, crash=sc_crash, race=sc_race, crashload=sc_crashload, unready=sc_unready, nine=sc_nine, disband=sc_disband, disband_old=sc_disband_old)


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    binary = os.path.abspath(sys.argv[1])
    os.makedirs(PB_DIR, exist_ok=True)
    names = sys.argv[2:] or list(SCEN)
    res = Result()
    for n in names:
        Bot.ALL.clear()
        say("=== scenario", n)
        try:
            SCEN[n](binary, res)
        except Exception as e:
            res.check(False, "%s: crashed: %s %s" % (n, type(e).__name__, e))
        time.sleep(1)
    say("=== %d ok, %d FAIL" % (len(res.ok), len(res.fail)))
    for f in res.fail:
        say("FAIL", f)
    return 1 if res.fail else 0


if __name__ == "__main__":
    sys.exit(main())
