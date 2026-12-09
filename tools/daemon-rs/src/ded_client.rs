//! dedicated.py: the daemon's client of the dedicated match servers (matchd): region links, region pick, capability + ping reports, the per-match
//! flag, the control commands. No daemon state in here (the daemon's side is d/dedicated.rs), so the verify/ded_test crate builds it on its own.
//! Python names kept; `// py:` lines give the file and name of the Python (srv202-1126: dedicated.py, daemon.py).
//!
//! T2R_DEDICATED (default 0 = off): `enabled()` is false then and every dedicated branch of the daemon is its off branch. With a region
//! configured and the switch on, a match can be formed as a dedicated one (per-match flag, `DED.assign`); the preference store
//! (op 0xC4) runs in both cases.
use crate::c_util::Now;
use crate::dlog;
use crate::{clock, py};
use parking_lot::Mutex;
use serde_json::{json, Map, Value};
use std::collections::{BTreeMap, HashMap, HashSet};
use std::io::{ErrorKind, Read, Write};
use std::net::{TcpStream, ToSocketAddrs};
use std::sync::atomic::{AtomicBool, AtomicI64, Ordering};
use std::sync::{Arc, LazyLock};
use std::time::Duration;

// py: dedicated.py:30 MAX_PLAYERS (every seat is a player: the server takes no seat; 8 on the 8-slot winmm, 9 on the 9-slot one)
pub static MAX_PLAYERS: LazyLock<i64> = LazyLock::new(|| crate::env_parse("T2R_ENGINE_SLOTS", 8i64));
pub const OP_CAPS: u8 = 0xC4;
pub const OP_CAPS_REPLY: u8 = 0xC5;
pub const CAP_DEDICATED: u8 = 1;
// py: dedicated.py:36 CAPS_FRESH_S, HEALTH_PING_S, HEALTH_DEAD_S, RESYNC_S
pub const CAPS_FRESH_S: f64 = 180.0;
/// 12-06: a report older than CAPS_FRESH_S still counts for this long (T2R_CAPS_STICKY_S, default 6 h). The live client stops sending op 0xC4
/// for the session after 3 unanswered reports, so a daemon outage left its players with a stale record, and DEDICATED-ONLY held them and their
/// whole party in the queue until they restarted the game.
pub static CAPS_STICKY_S: LazyLock<f64> = LazyLock::new(|| crate::env_parse("T2R_CAPS_STICKY_S", 21600.0f64).max(CAPS_FRESH_S));
/// 12-06: a player with no usable report (its game gave up asking before a daemon restart) is taken in mode 1 with unknown RTTs, but only on a
/// server region of its own matchmaking area. T2R_CAPS_NONE_OK=0 holds such players in the queue as before.
pub static CAPS_NONE_OK: LazyLock<bool> = LazyLock::new(|| crate::env_str("T2R_CAPS_NONE_OK", "1") != "0");
pub const HEALTH_PING_S: f64 = 2.0;
pub const HEALTH_DEAD_S: f64 = 7.0;
/// an unchanged match is sent again this often
pub const RESYNC_S: f64 = 30.0;

/// py: dedicated.py:31 lock_on (T2R_REGION_LOCK=0: every preference is ignored)
pub static REGION_LOCK_ON: LazyLock<bool> = LazyLock::new(|| crate::env_str("T2R_REGION_LOCK", "1") != "0");

/// T2R_DEDICATED_ONLY (default ON): while dedicated servers are enabled, a match no region can host is not formed; its players stay
/// in the queue. No player-hosted match is ever formed. T2R_DEDICATED_ONLY=0 brings back the player-hosted fallback (it was the default
/// while far regions had no match server).
pub static DED_ONLY: LazyLock<bool> = LazyLock::new(|| crate::env_str("T2R_DEDICATED_ONLY", "1") == "1");

/// py: dedicated.py:45 region_area: area (EU / NA / APAC / None) of a T2R_REGIONS name: fra / eu / ams / lon = EU, nyc / sfo / tor / na / us = NA,
/// sgp / sin / apac / tyo / syd = APAC (11-29: the Singapore box).
/// South American boxes (sao / gru / scl / eze / lim / bog) count as NA: the region preference offers only NA / EU / APAC, so a
/// South American player locks to NA, and an area-less box would only ever host lobbies where every player is ANY.
pub fn region_area(name: &str) -> Option<&'static str> {
    let n = name.to_lowercase();
    if ["fra", "eu", "ams", "lon"].iter().any(|k| n.contains(k)) {
        return Some("EU");
    }
    if ["nyc", "sfo", "tor", "na", "us", "sao", "gru", "scl", "eze", "lim", "bog"].iter().any(|k| n.contains(k)) {
        return Some("NA");
    }
    if ["sgp", "sin", "apac", "tyo", "syd"].iter().any(|k| n.contains(k)) {
        return Some("APAC");
    }
    None
}

// py: dedicated.py:53 region_collision
pub fn region_collision(ip: &str, udp: i64) -> Option<String> {
    let pub_ip = crate::env_str("T2R_PUB_IP", "209.25.141.16");
    let pub_udp = crate::env_parse("T2R_PUB_UDP_PORT", 15389i64);
    if ip == pub_ip && udp == pub_udp {
        return Some(format!("equals the daemon's own P2P relay endpoint {}:{}", pub_ip, pub_udp));
    }
    if ip == "127.0.0.1" && crate::env_str("T2R_DED_ALLOW_LOOPBACK", "") != "1" {
        return Some("is 127.0.0.1, the endpoint of a Steam helper".to_string());
    }
    None
}

// py: dedicated.py:62 parse_regions: name=ip:udp port:control port[@control host]
pub fn parse_regions(spec: &str) -> Vec<Region> {
    let mut out = Vec::new();
    for part in spec.split(',') {
        let part = py::strip(part);
        if part.is_empty() || !part.contains('=') {
            continue;
        }
        let (name, addr) = part.split_once('=').unwrap_or((part, ""));
        let (addr, ctl_host) = match addr.split_once('@') {
            Some((a, h)) => (a, h),
            None => (addr, ""),
        };
        let bits: Vec<&str> = addr.split(':').collect();
        let ip = bits[0].to_string();
        let udp = if bits.len() > 1 { bits[1].trim().parse::<i64>().unwrap_or(7001) } else { 7001 };
        let ctl = if bits.len() > 2 { bits[2].trim().parse::<i64>().unwrap_or(7003) } else { 7003 };
        let ch = py::strip(ctl_host);
        out.push(Region::new(py::strip(name), &ip, udp, ctl, if ch.is_empty() { None } else { Some(ch.to_string()) }));
    }
    out
}

/// py: dedicated.py:78 Region (one matchd: its game endpoint, its control link)
pub struct Region {
    pub name: String,
    pub ip: String,
    pub udp: i64,
    pub ctl: i64,
    /// the control link's host (default: the game ip)
    pub ctl_host: String,
    sock: Mutex<Option<TcpStream>>,
    pub last_pong: Mutex<f64>,
    pub rtt_ms: Mutex<Option<f64>>,
}

impl Region {
    pub fn new(name: &str, ip: &str, udp: i64, ctl: i64, ctl_host: Option<String>) -> Region {
        Region {
            name: name.to_string(),
            ip: ip.to_string(),
            udp,
            ctl,
            ctl_host: ctl_host.unwrap_or_else(|| ip.to_string()),
            sock: Mutex::new(None),
            last_pong: Mutex::new(0.0),
            rtt_ms: Mutex::new(None),
        }
    }

    // py: dedicated.py:93 healthy
    pub fn healthy(&self) -> bool {
        clock::now() - *self.last_pong.lock() < HEALTH_DEAD_S
    }

    /// (tests) mark the link as answered just now / `age` seconds ago
    pub fn set_pong_age(&self, age: f64) {
        *self.last_pong.lock() = clock::now() - age;
    }

    // py: dedicated.py:96 send: one JSON line; False when there is no link (or the write failed: the link is dropped and comes back)
    pub fn send(&self, obj: &Value) -> bool {
        let mut g = self.sock.lock();
        let Some(s) = g.as_mut() else { return false };
        let mut line = obj.to_string();
        line.push('\n');
        match s.write_all(line.as_bytes()) {
            Ok(()) => true,
            Err(_) => {
                *g = None;
                false
            }
        }
    }

    /// (tests) is a control link registered
    pub fn linked(&self) -> bool {
        self.sock.lock().is_some()
    }
}

/// the link thread of one region. py: dedicated.py:108 Region.run: connect, auth, read events, ping every 2 s; reconnect after a loss.
fn run_link(d: Arc<Dedicated>, r: Arc<Region>) {
    let secret = d.secret.clone();
    let (etx, erx) = std::sync::mpsc::channel::<Value>();
    {
        let (d, r) = (d.clone(), r.clone());
        let _ = std::thread::Builder::new().name(format!("matchd-ev-{}", r.name)).stack_size(1 << 20).spawn(move || {
            for ev in erx {
                if std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| d.event(&r, &ev))).is_err() {
                    dlog!("DEDICATED", r.name, "event handler panicked:", ev.get("ev").and_then(|v| v.as_str()).unwrap_or(""));
                }
            }
        });
    }
    while !d.stop.load(Ordering::SeqCst) {
        let res = link_once(&d, &r, &secret, &etx);
        if let Err(e) = res {
            dlog!("DEDICATED link", r.name, "down:", crate::pyfmt::os_error_repr(&e));
        }
        if let Some(s) = r.sock.lock().take() {
            let _ = s.shutdown(std::net::Shutdown::Both);
        }
        for _ in 0..30 {
            if d.stop.load(Ordering::SeqCst) {
                return;
            }
            std::thread::sleep(Duration::from_millis(100));
        }
    }
}

fn link_once(d: &Arc<Dedicated>, r: &Arc<Region>, secret: &str, etx: &std::sync::mpsc::Sender<Value>) -> std::io::Result<()> {
    let addr = (r.ctl_host.as_str(), r.ctl as u16)
        .to_socket_addrs()?
        .next()
        .ok_or_else(|| std::io::Error::new(ErrorKind::NotFound, "no address"))?;
    let mut s = TcpStream::connect_timeout(&addr, Duration::from_secs(5))?;
    s.set_read_timeout(Some(Duration::from_secs(1)))?;
    s.set_write_timeout(Some(Duration::from_secs(1)))?;
    let _ = s.set_nodelay(true);
    let mut auth = json!({ "auth": secret }).to_string();
    auth.push('\n');
    s.write_all(auth.as_bytes())?;
    *r.sock.lock() = Some(s.try_clone()?);
    dlog!("DEDICATED link up", r.name, format!("{}:{}", r.ip, r.ctl));
    // (a matchd that restarted lost its matches: every match of this region is created again by the next 1 s sync, not after RESYNC_S)
    d.relink(r);
    let up_at = clock::now();
    let mut buf: Vec<u8> = Vec::new();
    let mut last_ping = 0.0f64;
    let mut chunk = vec![0u8; 65536];
    while !d.stop.load(Ordering::SeqCst) {
        let now = clock::now();
        // a half-open link (box gone, no FIN / RST): writes still succeed into the socket buffer, so a missing pong is the only sign
        let lp = *r.last_pong.lock();
        if now - lp.max(up_at) > HEALTH_DEAD_S * 2.0 {
            return Err(std::io::Error::new(ErrorKind::TimedOut, format!("no pong for {:.0} s", now - lp.max(up_at))));
        }
        if now - last_ping >= HEALTH_PING_S {
            last_ping = now;
            if !r.send(&json!({ "op": "ping", "t": now })) {
                break;
            }
        }
        match s.read(&mut chunk) {
            Ok(0) => break,
            Ok(n) => buf.extend_from_slice(&chunk[..n]),
            Err(e) if matches!(e.kind(), ErrorKind::WouldBlock | ErrorKind::TimedOut) => continue,
            Err(e) => return Err(e),
        }
        while let Some(p) = buf.iter().position(|b| *b == b'\n') {
            let line: Vec<u8> = buf.drain(..=p).collect();
            let Ok(ev) = serde_json::from_slice::<Value>(&line) else { continue };
            if ev.get("ev").and_then(|v| v.as_str()) == Some("pong") {
                let now = clock::now();
                *r.last_pong.lock() = now;
                if let Some(t) = ev.get("t").and_then(|v| v.as_f64()) {
                    *r.rtt_ms.lock() = Some((now - t) * 1000.0);
                }
            } else if let Err(std::sync::mpsc::SendError(ev)) = etx.send(ev) {
                d.event(r, &ev);
            }
        }
    }
    Ok(())
}

type ResultHook = Arc<dyn Fn(u32, i64, &Value) + Send + Sync>;
type ClosedHook = Arc<dyn Fn(u32, Option<&str>) + Send + Sync>;

#[derive(Default)]
struct St {
    /// sids of the dedicated matches (the per-match flag; survives a restart through export / adopt)
    flagged: HashSet<u32>,
    /// token -> (flags, {region index: ms}, at)
    caps: HashMap<String, (u8, HashMap<usize, u16>, f64)>,
    /// 12-06: tokens already logged as taken without a capability report
    none_logged: HashSet<String>,
    /// sid -> region name
    by_sid: HashMap<u32, String>,
    /// sid -> (last create payload, time) sent
    sent: HashMap<u32, (String, f64)>,
    /// sid -> generation of the match formed under it (a new one per assign)
    gen: HashMap<u32, u32>,
    ended: HashSet<u32>,
    /// sid -> (last intstate payload, time) sent to its matchd
    int_sent: HashMap<u32, (String, f64)>,
    /// sid -> the daemon's match id (sent in "create": matchd names the match's voice files by it)
    mids: HashMap<u32, String>,
    /// match voice of reported players: (mid, slot) -> (report codes asked for, asked at), waiting for the matchd's parts
    vwant: HashMap<(String, i64), (Vec<String>, f64)>,
    /// (mid, slot) -> (parts received, the first part's fields)
    vparts: HashMap<(String, i64), (Vec<Option<Vec<u8>>>, Value)>,
    /// match recordings of reported matches: mid -> (report codes asked for, asked at), waiting for the matchd's parts
    rwant: HashMap<String, (Vec<String>, f64)>,
    /// mid -> the recording being written (parts arrive in order on one link; compressed as they come)
    rstream: HashMap<String, RecStream>,
    /// mid -> (tokens of every player that was in the dedicated match, last seen): which matches a player was in lately
    mid_players: HashMap<String, (HashSet<String>, f64)>,
}

/// A recording on its way in: gzip writer on <mid>.t2rr.gz.part, the next part number, the first part's fields.
struct RecStream {
    enc: flate2::write::GzEncoder<std::fs::File>,
    next: i64,
    raw: u64,
    first: Value,
}

/// py: dedicated.py:154 Dedicated
pub struct Dedicated {
    pub mode: AtomicI64,
    pub regions: Vec<Arc<Region>>,
    secret: String,
    clock: Now,
    /// set by the daemon: players list -> session id (match_sid)
    pub sid_of: fn(&[String]) -> u32,
    /// set by the daemon: the token whose REGION PREFERENCE counts for this player (the party leader; itself when not in a party)
    lead_of: Mutex<Option<Arc<dyn Fn(&str) -> String + Send + Sync>>>,
    /// set by the daemon (12-06): the matchmaking area (EU / NA / APAC) of a token from its search pings, for players with no capability report
    area_of: Mutex<Option<Arc<dyn Fn(&str) -> Option<&'static str> + Send + Sync>>>,
    /// the party REGION setting of a token (0 ANY, 1 NA, 2 EU, 3 APAC; None = the leader's own pick) and "does any party set one"
    #[allow(clippy::type_complexity)]
    party_pref: Mutex<Option<(Arc<dyn Fn(&str) -> Option<u8> + Send + Sync>, Arc<dyn Fn() -> bool + Send + Sync>)>>,
    /// token -> region preference byte (1 NA / 2 EU) from its last op 0xC4; kept with T2R_DEDICATED=0 too
    pub prefs: Mutex<HashMap<String, u8>>,
    st: Mutex<St>,
    on_result: Mutex<Option<ResultHook>>,
    on_closed: Mutex<Option<ClosedHook>>,
    pub stop: AtomicBool,
}

impl Dedicated {
    /// py: dedicated.py:155 __init__ (a region that collides with the daemon's own relay endpoint is refused with a log line)
    pub fn new(mode: i64, regions: Vec<Region>, secret: String, clock: Now, sid_of: fn(&[String]) -> u32) -> Dedicated {
        let mut ok = Vec::new();
        for r in regions {
            match region_collision(&r.ip, r.udp) {
                Some(why) => dlog!("DEDICATED region", r.name, format!("{}:{}", r.ip, r.udp), "REFUSED:", why),
                None => ok.push(Arc::new(r)),
            }
        }
        Dedicated {
            mode: AtomicI64::new(mode),
            regions: ok,
            secret,
            clock,
            sid_of,
            prefs: Mutex::new(HashMap::new()),
            lead_of: Mutex::new(None),
            area_of: Mutex::new(None),
            party_pref: Mutex::new(None),
            st: Mutex::new(St::default()),
            on_result: Mutex::new(None),
            on_closed: Mutex::new(None),
            stop: AtomicBool::new(false),
        }
    }

    pub fn set_hooks(&self, res: ResultHook, closed: ClosedHook) {
        *self.on_result.lock() = Some(res);
        *self.on_closed.lock() = Some(closed);
    }

    /// the party REGION setting (PARTY SETTINGS): `f` maps a token to its party's region code, `any` says whether any party sets one
    pub fn set_party_pref(&self, f: Arc<dyn Fn(&str) -> Option<u8> + Send + Sync>, any: Arc<dyn Fn() -> bool + Send + Sync>) {
        *self.party_pref.lock() = Some((f, any));
    }

    /// the party leader's preference counts for every member (11-29): `f` maps a token to its party leader (itself outside a party)
    pub fn set_lead_of(&self, f: Arc<dyn Fn(&str) -> String + Send + Sync>) {
        *self.lead_of.lock() = Some(f);
    }

    /// 12-06: `f` maps a token to its matchmaking area (EU / NA / APAC), None when not known
    pub fn set_area_of(&self, f: Arc<dyn Fn(&str) -> Option<&'static str> + Send + Sync>) {
        *self.area_of.lock() = Some(f);
    }

    /// 12-06: `token` has no usable capability report (none in this daemon process, or one older than CAPS_STICKY_S)
    fn no_report(&self, token: &str) -> bool {
        let now = self.now();
        !self.st.lock().caps.get(token).is_some_and(|c| now - c.2 < *CAPS_STICKY_S)
    }

    /// 12-06: may `token`, which has no usable report, go to a match on `region` with an unknown RTT: CAPS_NONE_OK and the region is in the
    /// token's matchmaking area (an unknown area passes). Logged once per token.
    fn unknown_ok(&self, token: &str, region: &Region) -> bool {
        if self.mode() != 1 {
            return true;
        }
        if !*CAPS_NONE_OK || !self.no_report(token) {
            return false;
        }
        let f = self.area_of.lock().clone();
        let area = f.and_then(|f| f(token));
        let ok = match area {
            Some(a) => region_area(&region.name) == Some(a),
            None => true,
        };
        if ok && self.st.lock().none_logged.insert(token.to_string()) {
            dlog!("DEDICATED caps:", token.get(..8).unwrap_or(token), "has no capability report - taken on", region.name, "with an unknown ping (area", area.unwrap_or("unknown"), ")");
        }
        ok
    }

    pub fn mode(&self) -> i64 {
        self.mode.load(Ordering::SeqCst)
    }

    /// py: dedicated.py:186 enabled
    pub fn enabled(&self) -> bool {
        matches!(self.mode(), 1 | 2) && !self.regions.is_empty()
    }

    /// py: dedicated.py:189 start_links
    pub fn start_links(self: &Arc<Self>) {
        if !self.enabled() {
            return;
        }
        if self.secret.is_empty() {
            dlog!("DEDICATED off: T2R_MATCHD_SECRET is not set");
            self.mode.store(0, Ordering::SeqCst);
            return;
        }
        for r in &self.regions {
            let (d, r2) = (self.clone(), r.clone());
            let _ = std::thread::Builder::new().name(format!("matchd-{}", r.name)).stack_size(1 << 20).spawn(move || run_link(d, r2));
        }
        let regs: Vec<String> = self.regions.iter().map(|r| format!("{}={}:{}", r.name, r.ip, r.udp)).collect();
        dlog!("DEDICATED mode", self.mode(), "regions", regs.join(", "));
    }

    /// (tests) stop the link threads
    pub fn stop_links(&self) {
        self.stop.store(true, Ordering::SeqCst);
    }

    fn now(&self) -> f64 {
        (self.clock)()
    }

    // ---------------------------------------------------------------- client reports (op 0xC4)
    /// py: dedicated.py:201 caps_report: payload after the token: [flags][n][n x (region, u16 ms)][pref]. Returns the 0xC5 reply payload. The
    /// trailing preference byte is new (old clients send none = ANY); a short or odd frame never fails. Switched off (no region): only the
    /// preference is kept and the reply is the region list, so the capability record can never switch a dedicated match on.
    pub fn caps_report(&self, token: &str, payload: &[u8]) -> Vec<u8> {
        let n = if payload.len() >= 2 { payload[1] as usize } else { 0 };
        let pref = if payload.len() > 2 + 3 * n { payload[2 + 3 * n] } else { 0 };
        {
            let mut p = self.prefs.lock();
            if p.len() > 20000 {
                p.clear();
            }
            if (1..=3).contains(&pref) {
                p.insert(token.to_string(), pref);
            } else {
                p.remove(token); // ANY is not stored: an empty map lets matchmaking skip every lock check
            }
        }
        if !self.enabled() {
            return self.region_list();
        }
        if payload.len() >= 2 {
            let flags = payload[0];
            let mut pings: HashMap<usize, u16> = HashMap::new();
            for i in 0..n {
                let o = 2 + 3 * i;
                if o + 3 > payload.len() {
                    break;
                }
                let (ri, ms) = (payload[o] as usize, u16::from_le_bytes([payload[o + 1], payload[o + 2]]));
                if ri < self.regions.len() && ms != 0xFFFF {
                    pings.insert(ri, ms);
                }
            }
            let at = self.now();
            self.st.lock().caps.insert(token.to_string(), (flags, pings, at));
        }
        self.region_list()
    }

    /// (tests) make the report of `token` `secs` older
    pub fn caps_backdate(&self, token: &str, secs: f64) {
        if let Some(c) = self.st.lock().caps.get_mut(token) {
            c.2 -= secs;
        }
    }

    /// `DED.caps[token]` (tests)
    pub fn caps_of(&self, token: &str) -> Option<(u8, HashMap<usize, u16>)> {
        self.st.lock().caps.get(token).map(|c| (c.0, c.1.clone()))
    }

    // py: dedicated.py:230 pref_of: the area (EU / NA / APAC) the player is locked to, or None (ANY, no report, or T2R_REGION_LOCK=0).
    // A party member takes the leader's preference (11-29), so a party is always locked to one area or to none.
    pub fn pref_of(&self, token: &str) -> Option<&'static str> {
        if !*REGION_LOCK_ON {
            return None;
        }
        // the party's REGION setting (PARTY SETTINGS) beats every member's own pick; "the leader's pick" falls through to the leader below
        let pp = self.party_pref.lock().clone();
        if let Some(code) = pp.and_then(|(f, _)| f(token)) {
            return Self::area_of_code(code);
        }
        let f = self.lead_of.lock().clone();
        let who = f.map(|f| f(token)).unwrap_or_else(|| token.to_string());
        match self.prefs.lock().get(&who).copied().unwrap_or(0) {
            1 => Some("NA"),
            2 => Some("EU"),
            3 => Some("APAC"),
            _ => None,
        }
    }

    fn area_of_code(code: u8) -> Option<&'static str> {
        match code {
            1 => Some("NA"),
            2 => Some("EU"),
            3 => Some("APAC"),
            _ => None,
        }
    }

    /// The player's own pick (OPTIONS > MULTIPLAYER), parties left out (the friends page shows it as the party's AUTO region).
    pub fn own_pref(&self, token: &str) -> Option<&'static str> {
        if !*REGION_LOCK_ON {
            return None;
        }
        Self::area_of_code(self.prefs.lock().get(token).copied().unwrap_or(0))
    }

    /// `DED.prefs` truthiness (or a party that sets a region)
    pub fn has_prefs(&self) -> bool {
        !self.prefs.lock().is_empty() || self.party_pref.lock().clone().is_some_and(|(_, any)| any())
    }

    // py: dedicated.py:236 region_ok: may a match server of `region` host these players: every locked player needs a region of its area
    // (a region of unknown area only hosts players who are all ANY)
    pub fn region_ok(&self, region: &Region, players: &[String]) -> bool {
        let need: HashSet<&'static str> = players.iter().filter_map(|t| self.pref_of(t)).collect();
        if need.is_empty() {
            return true;
        }
        match region_area(&region.name) {
            Some(a) => need.len() == 1 && need.contains(a),
            None => false,
        }
    }

    // py: dedicated.py:243 region_list
    pub fn region_list(&self) -> Vec<u8> {
        let mut out = vec![self.regions.len() as u8];
        for r in &self.regions {
            let ip = r.ip.as_bytes();
            out.push(ip.len() as u8);
            out.extend_from_slice(ip);
            out.extend_from_slice(&(r.udp as u16).to_le_bytes());
        }
        out
    }

    // ---------------------------------------------------------------- match formation
    // py: dedicated.py:251 pick_region: lowest worst-player RTT among the healthy regions (unknown pings ignored)
    pub fn pick_region(&self, players: &[String]) -> Option<Arc<Region>> {
        let now = self.now();
        let caps: Vec<Option<(u8, HashMap<usize, u16>, f64)>> = {
            let g = self.st.lock();
            players.iter().map(|t| g.caps.get(t).cloned()).collect()
        };
        let mut best: Option<(Arc<Region>, u32)> = None;
        // (12-06) first only regions every player without a report may take (its own area), then any healthy one
        for area_pass in [true, false] {
            for (i, r) in self.regions.iter().enumerate() {
                if !r.healthy() || !self.region_ok(r, players) {
                    continue;
                }
                if area_pass && self.mode() == 1 && players.iter().any(|t| self.no_report(t) && !self.unknown_ok(t, r)) {
                    continue;
                }
                let known: Vec<u32> = caps.iter().flatten().filter(|c| now - c.2 < *CAPS_STICKY_S).filter_map(|c| c.1.get(&i).map(|v| *v as u32)).collect();
                let cost = known.into_iter().max().unwrap_or(0);
                if best.as_ref().is_none_or(|b| cost < b.1) {
                    best = Some((r.clone(), cost));
                }
            }
            if best.is_some() {
                break;
            }
        }
        best.map(|b| b.0)
    }

    // py: dedicated.py:266 wants: Region for a dedicated match of these players, or None (player host as before)
    pub fn wants(&self, players: &[String]) -> Option<Arc<Region>> {
        if !self.enabled() || players.is_empty() || players.len() as i64 > *MAX_PLAYERS {
            return None;
        }
        if !self.caps_ok(players) {
            return None;
        }
        self.pick_region(players)
    }

    // ---------------------------------------------------------------- lobby cap + ping gate (RTT to the region, never peer-pair pings)
    // py: dedicated.py:278 region_up: True when a dedicated match can be formed right now
    pub fn region_up(&self) -> bool {
        self.enabled() && self.regions.iter().any(|r| r.healthy())
    }

    /// 12-01: a healthy match server region of `area` (EU / NA / APAC) is up
    pub fn area_up(&self, area: &str) -> bool {
        self.enabled() && self.regions.iter().any(|r| r.healthy() && region_area(&r.name) == Some(area))
    }

    // py: dedicated.py:282 caps_ok: mode 1 needs every player's ext to have reported the capability lately; mode 2 (test) takes everybody
    pub fn caps_ok(&self, tokens: &[String]) -> bool {
        if self.mode() != 1 {
            return true;
        }
        // 12-06: a stale report counts for CAPS_STICKY_S; no usable report at all = CAPS_NONE_OK (an opted-out game still reports, without the bit)
        let now = self.now();
        let g = self.st.lock();
        tokens.iter().all(|t| match g.caps.get(t) {
            Some(c) if now - c.2 < *CAPS_STICKY_S => c.0 & CAP_DEDICATED != 0,
            _ => *CAPS_NONE_OK,
        })
    }

    /// dedicated servers are enabled and no player-hosted match is formed (T2R_DEDICATED_ONLY)
    pub fn only(&self) -> bool {
        self.enabled() && *DED_ONLY
    }

    /// the `tokens` a dedicated match cannot take in mode 1 (no fresh capability report), each with its party mates among `tokens`
    pub fn caps_missing(&self, tokens: &[String], units_fn: Option<&dyn Fn(&str) -> Vec<String>>) -> Vec<String> {
        let mut out: HashSet<String> = tokens.iter().filter(|t| !self.caps_ok(std::slice::from_ref(*t))).cloned().collect();
        if let Some(uf) = units_fn {
            for t in out.clone() {
                out.extend(uf(&t).into_iter().filter(|m| tokens.contains(m)));
            }
        }
        tokens.iter().filter(|t| out.contains(*t)).cloned().collect()
    }

    // py: dedicated.py:290 lobby_cap: seats of a lobby holding `tokens`: MAX_PLAYERS while a dedicated match can form from all of them, else `normal`
    pub fn lobby_cap(&self, tokens: &[String], normal: i64, limit_ms: Option<i64>, units_fn: Option<&dyn Fn(&str) -> Vec<String>>) -> i64 {
        if !self.region_up() || tokens.is_empty() {
            return normal;
        }
        match self.plan(tokens, limit_ms, units_fn) {
            Some(p) if p.2.is_empty() => normal.min(*MAX_PLAYERS),
            _ => normal,
        }
    }

    // py: dedicated.py:299 rtt: fresh RTT (ms) of `token` to `region` from its op 0xC4 report, or None (unknown / stale / no answer)
    pub fn rtt(&self, token: &str, region: &Arc<Region>) -> Option<i64> {
        let i = self.regions.iter().position(|r| Arc::ptr_eq(r, region))?;
        let g = self.st.lock();
        let c = g.caps.get(token)?;
        if self.now() - c.2 >= *CAPS_STICKY_S {
            return None; // (12-06: the last ping list counts while the report is sticky: the game stopped reporting, the network did not change)
        }
        c.1.get(&i).map(|v| *v as i64)
    }

    /// py: dedicated.py:310 plan: the dedicated plan of `tokens`: (region, kept, dropped) or None (-> player-hosted match as before: switched off,
    /// no healthy region, a player without the capability in mode 1, or no healthy region with anybody within `limit_ms`). Per healthy region the
    /// tokens whose RTT to it is over the limit are dropped (a party with one such member drops whole); unknown RTTs pass. The region keeping the
    /// most players wins, then the lowest worst RTT, then the first listed. limit_ms None / <= 0 = no ping limit.
    /// 11-27 (pre-mortem item 1): in mode 1 an UNKNOWN RTT to a region is dropped like one over the limit (the ext got no UDP answer from that
    /// matchd: a blocked port would leave the player outside the match). Mode 2 (test) keeps players without a report.
    pub fn plan(&self, tokens: &[String], limit_ms: Option<i64>, units_fn: Option<&dyn Fn(&str) -> Vec<String>>) -> Option<(Arc<Region>, Vec<String>, Vec<String>)> {
        if !self.enabled() || tokens.is_empty() || !self.caps_ok(tokens) {
            return None;
        }
        let mut best: Option<((i64, i64, usize), Arc<Region>, Vec<String>, Vec<String>)> = None;
        for (i, r) in self.regions.iter().enumerate() {
            if !r.healthy() || !self.region_ok(r, tokens) {
                continue; // (a locked player: only a server region of its area)
            }
            let lim = limit_ms.filter(|l| *l > 0);
            let strict = self.mode() == 1;
            let mut over: HashSet<String> = tokens
                .iter()
                .filter(|t| match self.rtt(t, r) {
                    Some(ms) => lim.is_some_and(|l| ms > l),
                    None => strict && !self.unknown_ok(t, r),
                })
                .cloned()
                .collect();
            {
                if !over.is_empty() {
                    if let Some(uf) = units_fn {
                        for t in over.clone() {
                            over.extend(uf(&t).into_iter().filter(|m| tokens.contains(m)));
                        }
                    }
                }
            }
            let kept: Vec<String> = tokens.iter().filter(|t| !over.contains(*t)).cloned().collect();
            if kept.is_empty() {
                continue;
            }
            let cost = kept.iter().filter_map(|t| self.rtt(t, r)).max().unwrap_or(0);
            let key = (-(kept.len() as i64), cost, i);
            if best.as_ref().is_none_or(|b| key < b.0) {
                best = Some((key, r.clone(), kept, tokens.iter().filter(|t| over.contains(*t)).cloned().collect()));
            }
        }
        best.map(|b| (b.1, b.2, b.3))
    }

    /// 11-27 (pre-mortem item 3): may `token` join the running dedicated match `sid` in progress: the capability (mode 1) and a known RTT to the
    /// match's region (the ping limit itself is dedicated_rtt_block). Err = why not.
    pub fn jip_ok(&self, token: &str, sid: u32) -> Result<(), &'static str> {
        if !self.caps_ok(&[token.to_string()]) {
            return Err("no fresh dedicated capability report from its game (older build or t2r-no-dedicated.txt)");
        }
        let Some(r) = self.region_of(sid) else { return Err("the match's region is not configured") };
        if self.mode() == 1 && self.rtt(token, &r).is_none() && !self.unknown_ok(token, &r) {
            return Err("no UDP answer from the match server region in its last report");
        }
        Ok(())
    }

    /// 11-27 (pre-mortem item 2): the link of `region` came (back) up: forget what was sent there, so the 1 s dedicated_loop sends every match
    /// of that region again at once (a restarted matchd holds none; for one that kept them the create is an unchanged update).
    pub fn relink(&self, region: &Region) {
        let mut g = self.st.lock();
        let sids: Vec<u32> = g.by_sid.iter().filter(|(_, n)| **n == region.name).map(|(s, _)| *s).collect();
        for s in &sids {
            g.sent.remove(s);
            g.int_sent.remove(s);
        }
        drop(g);
        if !sids.is_empty() {
            dlog!("DEDICATED", region.name, "link up:", sids.len(), "match(es) sent again on the next sync");
        }
    }

    /// py: dedicated.py:341 export: {"region", "gen"} of a live dedicated match for the daemon's live state (None for a match that is not
    /// dedicated). The flag is saved even when its region is not known any more (region null).
    pub fn export(&self, sid: u32) -> Option<Value> {
        let g = self.st.lock();
        if !g.flagged.contains(&sid) {
            return None;
        }
        Some(json!({ "region": g.by_sid.get(&sid), "gen": g.gen.get(&sid) }))
    }

    /// py: dedicated.py:350 adopt: a dedicated match re-adopted after a daemon restart: the flag, its region and its SAME generation (a new one
    /// would make the matchd drop the running match as 'a new match under that sid'); nothing is sent until the next sync, which is an update
    /// of the match it still holds. Returns the Region, or None when the region is not configured any more (the match is flagged all the same).
    pub fn adopt(&self, sid: u32, region_name: Option<&str>, gen: Option<i64>) -> Option<Arc<Region>> {
        let r = region_name.and_then(|n| self.regions.iter().find(|x| x.name == n).cloned());
        let mut g = self.st.lock();
        g.flagged.insert(sid);
        if let Some(r) = &r {
            g.by_sid.insert(sid, r.name.clone());
        }
        if let Some(gen) = gen {
            g.gen.insert(sid, gen as u32);
        }
        g.sent.remove(&sid);
        g.ended.remove(&sid);
        r
    }

    /// py: dedicated.py:366 assign (a fresh gen per formed match tells matchd it is a new match, not an update of the old one still held there:
    /// the sid is a hash of the player list, so the same lineup queuing again gets the same sid)
    pub fn assign(&self, sid: u32, region: &Arc<Region>) {
        let gen = crate::rnd::randbits("dedicated:assign", 32) as u32;
        let mut g = self.st.lock();
        g.flagged.insert(sid);
        g.by_sid.insert(sid, region.name.clone());
        g.gen.insert(sid, gen);
        g.sent.remove(&sid);
        g.int_sent.remove(&sid);
        g.ended.remove(&sid);
    }

    pub fn gen_of(&self, sid: u32) -> Option<u32> {
        self.st.lock().gen.get(&sid).copied()
    }

    // py: dedicated.py:377 region_of
    pub fn region_of(&self, sid: u32) -> Option<Arc<Region>> {
        let name = self.st.lock().by_sid.get(&sid).cloned()?;
        self.regions.iter().find(|r| r.name == name).cloned()
    }

    // py: dedicated.py:382 is_dedicated: the per-match flag of the match of this player list (looked up by its session id)
    pub fn is_dedicated(&self, players: &[String]) -> bool {
        if players.is_empty() {
            return false;
        }
        {
            if self.st.lock().flagged.is_empty() {
                return false;
            }
        }
        let sid = (self.sid_of)(players);
        self.st.lock().flagged.contains(&sid)
    }

    /// any dedicated match flagged at all (a cheap guard: with T2R_DEDICATED=0 nothing is ever flagged)
    pub fn is_flagged_any(&self) -> bool {
        !self.st.lock().flagged.is_empty()
    }

    pub fn is_flagged(&self, sid: u32) -> bool {
        self.st.lock().flagged.contains(&sid)
    }

    // py: dedicated.py:390 unflag: a match formed under this sid is not dedicated (a lineup that played dedicated before and queues again hashes to the same sid)
    pub fn unflag(&self, sid: u32) {
        let mut g = self.st.lock();
        if g.flagged.is_empty() {
            return;
        }
        g.flagged.remove(&sid);
    }

    // ---------------------------------------------------------------- matchd control
    /// py: dedicated.py:396 sync: create / update the match on its matchd (idempotent; only changes are sent). roster: slot -> (name, team)
    /// `left`: seconds left on the match clock (the players' clock reports) once it runs; sent as "duration", which matchd reads only when it
    /// creates the match (a restarted matchd), never on an update; not part of the change key (it moves every second).
    pub fn sync(&self, sid: u32, roster: &BTreeMap<i64, (String, i64)>, map_idx: i64, spawns: i64, mode: &str, left: Option<f64>) -> bool {
        let Some(r) = self.region_of(sid) else { return false };
        let gen = self.st.lock().gen.get(&sid).copied().unwrap_or(0);
        let mut ro = Map::new();
        for (k, (name, team)) in roster {
            ro.insert(k.to_string(), json!({ "name": name, "team": team }));
        }
        let mut req = json!({ "op": "create", "sid": sid, "gen": gen, "roster": Value::Object(ro), "map": map_idx, "spawns": spawns, "mode": mode });
        if let Some(mid) = self.st.lock().mids.get(&sid) {
            req["mid"] = json!(mid); // (the matchd names the match's voice files by it: a report finds them by the daemon match id)
        }
        let key = req.to_string();
        let now = self.now();
        let mut req = req;
        if let Some(l) = left.filter(|l| *l > 0.0) {
            req["duration"] = json!(l.round());
        }
        let quiet;
        {
            let g = self.st.lock();
            let last = g.sent.get(&sid);
            if last.is_some_and(|l| l.0 == key && now - l.1 < RESYNC_S) {
                return true;
            }
            quiet = last.is_some_and(|l| l.0 == key); // an unchanged refresh (keeps the matchd's empty-match timer fresh): not logged
        }
        let ok = r.send(&req);
        if ok {
            self.st.lock().sent.insert(sid, (key, now));
            if !quiet {
                let ro: Vec<String> = roster.iter().map(|(k, (n, t))| format!("{}: ({}, {})", k, crate::pyfmt::str_repr(n), t)).collect();
                dlog!("DEDICATED sync", format!("{:08x}", sid), r.name, "map", map_idx, "mode", if mode.is_empty() { "-" } else { mode }, "roster", format!("{{{}}}", ro.join(", ")));
            }
        }
        ok
    }

    /// py: dedicated.py:420 join: join in progress: tell the matchd about the joiner BEFORE its game's Hello can arrive (without it the slot is
    /// outside the roster). True when the command went out; the reply {"ev": "joined"} is checked in event().
    pub fn join(&self, sid: u32, slot: i64, name: &str, team: i64) -> bool {
        let Some(r) = self.region_of(sid) else { return false };
        let ok = r.send(&json!({ "op": "join", "sid": sid, "slot": slot, "name": name, "team": team }));
        if ok {
            dlog!("DEDICATED join", format!("{:08x}", sid), r.name, "slot", slot, name, "team", team);
        }
        ok
    }

    /// py: dedicated.py:431 intstate: interrogation progress for the matchd's time-out decision: sent on every change, and again every RESYNC_S
    pub fn intstate(&self, sid: u32, stages: [i64; 2], progress: [i64; 2], need: i64) -> bool {
        let Some(r) = self.region_of(sid) else { return false };
        let req = json!({ "op": "intstate", "sid": sid, "stages": stages, "progress": progress, "need": need });
        let key = req.to_string();
        let now = self.now();
        {
            let g = self.st.lock();
            if g.int_sent.get(&sid).is_some_and(|l| l.0 == key && now - l.1 < RESYNC_S) {
                return true;
            }
        }
        let ok = r.send(&req);
        if ok {
            self.st.lock().int_sent.insert(sid, (key, now));
        }
        ok
    }

    /// py: dedicated.py:447 end: one end per match (a doubled lockbox win sends nothing the second time)
    pub fn end(&self, sid: u32, winner: i64, why: &str) {
        let r = self.region_of(sid);
        {
            let mut g = self.st.lock();
            if !g.ended.insert(sid) {
                return;
            }
        }
        if let Some(r) = r {
            r.send(&json!({ "op": "end", "sid": sid, "winner": winner, "why": why }));
        }
    }

    // py: dedicated.py:455 forget
    pub fn forget(&self, sid: u32) {
        if let Some(r) = self.region_of(sid) {
            r.send(&json!({ "op": "close", "sid": sid }));
        }
        let mut g = self.st.lock();
        g.flagged.remove(&sid);
        g.by_sid.remove(&sid);
        g.gen.remove(&sid);
        g.sent.remove(&sid);
        g.int_sent.remove(&sid);
        g.ended.remove(&sid);
        g.mids.remove(&sid);
    }

    /// The daemon match id of a dedicated match (sent along with its next "create").
    pub fn note_mid(&self, sid: u32, mid: &str) {
        if !mid.is_empty() {
            self.st.lock().mids.insert(sid, mid.to_string());
        }
    }

    // ---------------------------------------------------------------- match recordings of reported matches (player reports and bug reports)
    /// Where the kept recordings go: T2R_REC_DIR, else replay-reports next to the daemon's database (the admin site reads it there).
    pub fn rec_dir() -> std::path::PathBuf {
        if let Ok(d) = std::env::var("T2R_REC_DIR") {
            if !d.is_empty() {
                return d.into();
            }
        }
        let db = std::env::var("T2R_DB").ok().filter(|p| !p.is_empty()).map(std::path::PathBuf::from).unwrap_or_else(|| std::env::current_dir().unwrap_or_default().join("t2r.db"));
        db.parent().map(|p| p.to_path_buf()).unwrap_or_default().join("replay-reports")
    }

    pub fn rec_enabled() -> bool {
        std::env::var("T2R_REC_KEEP").map(|v| v != "0").unwrap_or(true)
    }

    /// The tokens of a dedicated match (called with every sync: the union over the match's life, leavers included).
    pub fn note_players(&self, mid: &str, tokens: &[String]) {
        if mid.len() != 8 {
            return;
        }
        let now = self.now();
        let mut g = self.st.lock();
        if g.mid_players.len() > 4000 {
            g.mid_players.retain(|_, v| now - v.1 < 12.0 * 3600.0);
        }
        let e = g.mid_players.entry(mid.to_string()).or_insert_with(|| (HashSet::new(), now));
        e.1 = now;
        for t in tokens {
            e.0.insert(t.clone());
        }
    }

    /// The newest `n` dedicated matches (ids, newest first) seen within `within_s` that any of `tokens` played in (the match they are in now included).
    pub fn recent_mids(&self, tokens: &HashSet<String>, n: usize, within_s: f64) -> Vec<String> {
        let now = self.now();
        let g = self.st.lock();
        let mut v: Vec<(&String, f64)> = g.mid_players.iter().filter(|(_, p)| now - p.1 < within_s && p.0.iter().any(|t| tokens.contains(t))).map(|(m, p)| (m, p.1)).collect();
        v.sort_by(|a, b| b.1.partial_cmp(&a.1).unwrap_or(std::cmp::Ordering::Equal));
        v.into_iter().take(n).map(|x| x.0.clone()).collect()
    }

    /// A report (code `tag`: player report R<n>, bug report R-XXXX) names match `mid`: keep its recording. The match server that hosted it
    /// (every linked one is asked; the region is not known after the match) sends the file; one stored already only gets the code added.
    /// T2R_REC_KEEP=0: nothing is asked. Returns how many match servers were asked.
    pub fn rec_keep(&self, mid: &str, tag: &str) -> usize {
        if !Self::rec_enabled() || mid.len() != 8 || !mid.bytes().all(|c| c.is_ascii_hexdigit()) || tag.is_empty() {
            return 0;
        }
        let mid = mid.to_ascii_lowercase();
        let tag: String = tag.chars().filter(|c| c.is_ascii_alphanumeric() || *c == '-').take(24).collect();
        if voice_tag_add(&Self::rec_dir().join(format!("{}.json", mid)), &tag) {
            dlog!("REC keep", mid, tag, "- already stored, code added");
            return 0;
        }
        {
            let now = self.now();
            let mut g = self.st.lock();
            g.rwant.retain(|_, w| now - w.1 < 3.0 * 3600.0);
            let w = g.rwant.entry(mid.clone()).or_insert_with(|| (Vec::new(), now));
            if !w.0.iter().any(|t| *t == tag) {
                w.0.push(tag.clone());
            }
        }
        let mut n = 0;
        for r in &self.regions {
            if r.linked() && r.send(&json!({ "op": "rec_keep", "mid": mid, "tag": tag })) {
                n += 1;
            }
        }
        dlog!("REC keep", mid, tag, "- asked", n, "match server(s)");
        n
    }

    /// One "rec" event line: a part of a kept recording, appended to <mid>.t2rr.gz.part as it comes; the file is renamed and its sidecar
    /// written when the last part is in.
    fn rec_part(&self, region: &Region, ev: &Value) {
        let mid = ev.get("mid").and_then(|v| v.as_str()).unwrap_or("").to_ascii_lowercase();
        let (part, parts) = (ev.get("part").and_then(|v| v.as_i64()).unwrap_or(-1), ev.get("parts").and_then(|v| v.as_i64()).unwrap_or(0));
        if mid.len() != 8 || !mid.bytes().all(|c| c.is_ascii_hexdigit()) || !(1..=8192).contains(&parts) || part < 0 || part >= parts {
            dlog!("REC", region.name, "bad part", ev.to_string().chars().take(160).collect::<String>());
            return;
        }
        let dir = Self::rec_dir();
        let tmp = dir.join(format!("{}.t2rr.gz.part", mid));
        let data = b64_decode(ev.get("data").and_then(|v| v.as_str()).unwrap_or(""));
        let mut s = {
            let mut g = self.st.lock();
            if part == 0 {
                g.rstream.remove(&mid);
                let _ = std::fs::create_dir_all(&dir);
                match std::fs::File::create(&tmp) {
                    Ok(f) => Some(RecStream { enc: flate2::write::GzEncoder::new(f, flate2::Compression::new(5)), next: 0, raw: 0, first: ev.clone() }),
                    Err(e) => {
                        dlog!("REC", mid, "cannot write", tmp.display(), e.to_string());
                        None
                    }
                }
            } else {
                g.rstream.remove(&mid)
            }
        };
        let Some(st) = s.as_mut() else {
            if part != 0 {
                dlog!("REC", mid, "part", part, "without its start - dropped");
                let _ = std::fs::remove_file(&tmp);
            }
            return;
        };
        if st.next != part {
            dlog!("REC", mid, "part", part, "out of order (expected", st.next, ") - dropped");
            let _ = std::fs::remove_file(&tmp);
            return;
        }
        {
            use std::io::Write as _;
            if let Err(e) = st.enc.write_all(&data) {
                dlog!("REC", mid, "write failed:", e.to_string());
                let _ = std::fs::remove_file(&tmp);
                return;
            }
        }
        st.next += 1;
        st.raw += data.len() as u64;
        if st.next < parts {
            self.st.lock().rstream.insert(mid, s.unwrap());
            return;
        }
        let st = s.unwrap();
        let (raw, first) = (st.raw, st.first);
        if let Err(e) = st.enc.finish() {
            dlog!("REC", mid, "gzip finish failed:", e.to_string());
            let _ = std::fs::remove_file(&tmp);
            return;
        }
        let dest = dir.join(format!("{}.t2rr.gz", mid));
        if let Err(e) = std::fs::rename(&tmp, &dest) {
            dlog!("REC", mid, "rename failed:", e.to_string());
            return;
        }
        let mut tags = self.st.lock().rwant.remove(&mid).map(|w| w.0).unwrap_or_default();
        let mut add = |t: &str| {
            if !t.is_empty() && !tags.iter().any(|x| x == t) {
                tags.push(t.to_string());
            }
        };
        if let Some(Value::Array(a)) = first.get("tags") {
            for t in a {
                add(t.as_str().unwrap_or(""));
            }
        }
        add(first.get("tag").and_then(|v| v.as_str()).unwrap_or(""));
        let gz = std::fs::metadata(&dest).map(|m| m.len()).unwrap_or(0);
        let f = |k: &str| first.get(k).cloned().unwrap_or(Value::Null);
        let side = json!({
            "mid": mid, "sid": f("sid"), "gen": f("gen"), "map": f("map"), "mode": f("mode"), "duration": f("duration"), "roster": f("roster"),
            "t0": f("t0"), "bytes": raw, "gz": gz, "region": region.name, "tags": tags, "stored": clock::now(),
        });
        let _ = std::fs::write(dir.join(format!("{}.json", mid)), serde_json::to_string_pretty(&side).unwrap_or_default());
        dlog!("REC stored", mid, "from", region.name, format!("{} KB raw, {} KB gz", raw / 1024, gz / 1024), "for", tags.join(","));
        rec_trim(&dir);
    }

    // ---------------------------------------------------------------- reported players' match voice
    /// Where the kept voice goes: T2R_VOICE_DIR, else voice-reports next to the daemon's database (the admin site reads it there).
    pub fn voice_dir() -> std::path::PathBuf {
        if let Ok(d) = std::env::var("T2R_VOICE_DIR") {
            if !d.is_empty() {
                return d.into();
            }
        }
        let db = std::env::var("T2R_DB").ok().filter(|p| !p.is_empty()).map(std::path::PathBuf::from).unwrap_or_else(|| std::env::current_dir().unwrap_or_default().join("t2r.db"));
        db.parent().map(|p| p.to_path_buf()).unwrap_or_default().join("voice-reports")
    }

    /// A player report was filed (report code `tag`) against `slot` of match `mid`: keep that player's voice of that match. The match
    /// server that hosted it (the region is not known any more once the match is over: every linked one is asked) sends the file;
    /// one already stored here only gets the code added. T2R_VOICE_KEEP=0: nothing is asked.
    pub fn voice_keep(&self, mid: &str, slot: i64, tag: &str) -> usize {
        if std::env::var("T2R_VOICE_KEEP").map(|v| v == "0").unwrap_or(false) || mid.len() != 8 || !(0..64).contains(&slot) {
            return 0;
        }
        let base = Self::voice_dir().join(format!("{}-s{}", mid, slot));
        if voice_tag_add(&base.with_extension("json"), tag) {
            dlog!("VOICE keep", mid, "slot", slot, tag, "- already stored, code added");
            return 0;
        }
        {
            let now = self.now();
            let mut g = self.st.lock();
            g.vwant.retain(|_, w| now - w.1 < 3.0 * 3600.0);
            let w = g.vwant.entry((mid.to_string(), slot)).or_insert_with(|| (Vec::new(), now));
            if !w.0.iter().any(|t| t == tag) {
                w.0.push(tag.to_string());
            }
        }
        let mut n = 0;
        for r in &self.regions {
            if r.linked() && r.send(&json!({ "op": "voice_keep", "mid": mid, "slot": slot, "tag": tag })) {
                n += 1;
            }
        }
        dlog!("VOICE keep", mid, "slot", slot, tag, "- asked", n, "match server(s)");
        n
    }

    /// One "voice" event line: a part of a kept file. The file is written once every part is in.
    fn voice_part(&self, region: &Region, ev: &Value) {
        let mid = ev.get("mid").and_then(|v| v.as_str()).unwrap_or("").to_ascii_lowercase();
        let slot = ev.get("slot").and_then(|v| v.as_i64()).unwrap_or(-1);
        let (part, parts) = (ev.get("part").and_then(|v| v.as_i64()).unwrap_or(0), ev.get("parts").and_then(|v| v.as_i64()).unwrap_or(0));
        if mid.len() != 8 || !mid.bytes().all(|c| c.is_ascii_hexdigit()) || !(0..64).contains(&slot) || !(0..=4096).contains(&parts) || part < 0 || (parts > 0 && part >= parts) {
            dlog!("VOICE", region.name, "bad part", ev.to_string().chars().take(160).collect::<String>());
            return;
        }
        let key = (mid.clone(), slot);
        let done: Option<(Vec<u8>, Value)> = {
            let mut g = self.st.lock();
            if parts == 0 {
                Some((Vec::new(), ev.clone()))
            } else {
                let e = g.vparts.entry(key.clone()).or_insert_with(|| (vec![None; parts as usize], ev.clone()));
                if e.0.len() != parts as usize {
                    *e = (vec![None; parts as usize], ev.clone());
                }
                e.0[part as usize] = Some(b64_decode(ev.get("data").and_then(|v| v.as_str()).unwrap_or("")));
                if e.0.iter().all(|p| p.is_some()) {
                    let (ps, first) = g.vparts.remove(&key).unwrap();
                    Some((ps.into_iter().flatten().flatten().collect(), first))
                } else {
                    None
                }
            }
        };
        let Some((body, first)) = done else { return };
        let mut tags = self.st.lock().vwant.remove(&key).map(|w| w.0).unwrap_or_default();
        if let Some(t) = first.get("tag").and_then(|v| v.as_str()).filter(|t| !t.is_empty()) {
            if !tags.iter().any(|x| x == t) {
                tags.push(t.to_string());
            }
        }
        let dir = Self::voice_dir();
        let _ = std::fs::create_dir_all(&dir);
        let base = dir.join(format!("{}-s{}", mid, slot));
        let f = |k: &str| first.get(k).cloned().unwrap_or(Value::Null);
        let side = json!({
            "mid": mid, "slot": slot, "sid": f("sid"), "gen": f("gen"), "name": f("name"), "team": f("team"), "t0": f("t0"),
            "bytes": body.len(), "region": region.name, "tags": tags, "stored": clock::now(),
        });
        if !body.is_empty() {
            let mut b = b"T2RV\x01".to_vec();
            b.extend_from_slice(&body);
            if let Err(e) = std::fs::write(base.with_extension("t2rv"), &b) {
                dlog!("VOICE", mid, "slot", slot, "write failed:", e.to_string());
                return;
            }
        }
        let _ = std::fs::write(base.with_extension("json"), serde_json::to_string_pretty(&side).unwrap_or_default());
        dlog!("VOICE stored", mid, "slot", slot, "from", region.name, format!("{} KB", body.len() / 1024), "for", tags.join(","), if body.is_empty() { "(said nothing anyone heard)" } else { "" });
        voice_trim(&dir);
    }

    /// py: dedicated.py:467 _event: an event line of a region's matchd
    pub fn event(&self, region: &Arc<Region>, ev: &Value) {
        let kind = ev.get("ev").and_then(|v| v.as_str()).unwrap_or("");
        let sid = ev.get("sid").and_then(|v| v.as_i64().or_else(|| v.as_str().and_then(|s| i64::from_str_radix(s, 16).ok()))).unwrap_or(0) as u32; // (a number, or 8 hex digits)
        if kind == "result" || kind == "closed" || kind == "ac" {
            let cur = self.st.lock().gen.get(&sid).copied();
            if let (Some(cur), Some(g)) = (cur, ev.get("gen").and_then(|v| v.as_i64())) {
                if g as u32 != cur {
                    dlog!("DEDICATED", region.name, "ignored", kind, "of an older match under sid", format!("{:08x}", sid));
                    return;
                }
            }
        }
        match kind {
            "result" => {
                let hook = self.on_result.lock().clone();
                if let Some(h) = hook {
                    let winner = ev.get("winner").and_then(|v| v.as_i64()).unwrap_or(-1);
                    // (the matchd's generation rides along as "_gen": a result held for a match not yet re-adopted is booked only under it)
                    let mut info = ev.get("info").cloned().unwrap_or(Value::Null);
                    if let (Some(o), Some(g)) = (info.as_object_mut(), ev.get("gen").and_then(|v| v.as_i64())) {
                        o.insert("_gen".into(), json!(g as u32));
                    }
                    h(sid, winner, &info);
                }
            }
            "closed" => {
                {
                    let mut g = self.st.lock();
                    g.sent.remove(&sid); // a live match is created again by the next sync (daemon dedicated_loop)
                    g.int_sent.remove(&sid);
                }
                let hook = self.on_closed.lock().clone();
                if let Some(h) = hook {
                    h(sid, ev.get("why").and_then(|v| v.as_str()));
                }
            }
            "joined" if !ev.get("ok").and_then(|v| v.as_bool()).unwrap_or(false) => {
                // the matchd does not know the match (restarted) or refused the slot: the next sync creates the match with the full roster
                dlog!("DEDICATED", region.name, "refused the join of slot", ev.get("slot").map(|v| v.to_string()).unwrap_or_else(|| "None".into()), "in", format!("{:08x}", sid));
                self.st.lock().sent.remove(&sid);
            }
            "ac" => {
                // a finding of the match server about one slot (slot -> token through the match roster)
                let slot = ev.get("slot").and_then(|v| v.as_i64()).unwrap_or(-1);
                let num = |k: &str| ev.get(k).and_then(|v| v.as_f64()).unwrap_or(0.0);
                let txt = |k: &str| ev.get(k).and_then(|v| v.as_str()).unwrap_or("");
                let Some((mid, players)) = crate::d::dedicated_players(sid) else { return };
                let Some(token) = usize::try_from(slot).ok().and_then(|i| players.get(i)) else { return };
                crate::d::ext_k5::matchd_finding(token, &mid, &format!("{:08x}", sid), slot, txt("kind"), ev.get("n").and_then(|v| v.as_i64()).unwrap_or(1), num("v1"), num("v2"), txt("w"), txt("act"), txt("detail"));
            }
            "voice" => self.voice_part(region, ev),
            "rec" => self.rec_part(region, ev),
            "rec_keep" => {
                if ev.get("ok").and_then(|v| v.as_bool()).unwrap_or(false) {
                    dlog!("REC keep", region.name, "has", ev.get("mid").and_then(|v| v.as_str()).unwrap_or(""), ev.get("state").and_then(|v| v.as_str()).unwrap_or(""));
                }
            }
            "voice_keep" => {
                // every linked region is asked: only the one that hosted the match answers ok
                if ev.get("ok").and_then(|v| v.as_bool()).unwrap_or(false) {
                    dlog!("VOICE keep", region.name, "has", ev.get("mid").and_then(|v| v.as_str()).unwrap_or(""), "slot", ev.get("slot").map(|v| v.to_string()).unwrap_or_default(), ev.get("state").and_then(|v| v.as_str()).unwrap_or(""));
                }
            }
            "error" => {
                dlog!("DEDICATED", region.name, "error:", ev.get("why").map(|v| v.as_str().map(|s| s.to_string()).unwrap_or_else(|| v.to_string())).unwrap_or_else(|| "None".into()));
            }
            _ => {}
        }
    }
}

/// Standard base64 (the matchd's "voice" parts); padding and anything outside the alphabet is skipped.
pub fn b64_decode(s: &str) -> Vec<u8> {
    let val = |c: u8| -> Option<u32> {
        Some(match c {
            b'A'..=b'Z' => c - b'A',
            b'a'..=b'z' => c - b'a' + 26,
            b'0'..=b'9' => c - b'0' + 52,
            b'+' => 62,
            b'/' => 63,
            _ => return None,
        } as u32)
    };
    let mut out = Vec::with_capacity(s.len() / 4 * 3);
    let (mut acc, mut n) = (0u32, 0u32);
    for c in s.bytes() {
        let Some(v) = val(c) else { continue };
        acc = (acc << 6 | v) & 0xFF_FFFF;
        n += 6;
        if n >= 8 {
            n -= 8;
            out.push((acc >> n) as u8);
        }
    }
    out
}

/// Add a report code to a stored voice file's sidecar; false when there is no stored file.
fn voice_tag_add(side: &std::path::Path, tag: &str) -> bool {
    let Ok(txt) = std::fs::read_to_string(side) else { return false };
    let Ok(mut v) = serde_json::from_str::<Value>(&txt) else { return false };
    if let Some(Value::Array(t)) = v.get_mut("tags") {
        if !t.iter().any(|x| x.as_str() == Some(tag)) {
            t.push(json!(tag));
        }
    } else {
        v["tags"] = json!([tag]);
    }
    let _ = std::fs::write(side, serde_json::to_string_pretty(&v).unwrap_or_default());
    true
}

/// Kept voice older than T2R_VOICE_KEEP_DAYS (default 30) is deleted.
fn voice_trim(dir: &std::path::Path) {
    let days: f64 = std::env::var("T2R_VOICE_KEEP_DAYS").ok().and_then(|v| v.parse().ok()).unwrap_or(30.0);
    let Ok(rd) = std::fs::read_dir(dir) else { return };
    for e in rd.flatten() {
        let old = e.metadata().ok().and_then(|m| m.modified().ok()).and_then(|t| std::time::SystemTime::now().duration_since(t).ok()).map(|d| d.as_secs_f64() > days * 86400.0).unwrap_or(false);
        if old {
            let _ = std::fs::remove_file(e.path());
        }
    }
}

/// Kept recordings older than T2R_REC_KEEP_DAYS (default 30) are deleted (the .t2rr.gz and its .json).
fn rec_trim(dir: &std::path::Path) {
    let days: f64 = std::env::var("T2R_REC_KEEP_DAYS").ok().and_then(|v| v.parse().ok()).unwrap_or(30.0);
    let Ok(rd) = std::fs::read_dir(dir) else { return };
    for e in rd.flatten() {
        let old = e.metadata().ok().and_then(|m| m.modified().ok()).and_then(|t| std::time::SystemTime::now().duration_since(t).ok()).map(|d| d.as_secs_f64() > days * 86400.0).unwrap_or(false);
        if old {
            let _ = std::fs::remove_file(e.path());
        }
    }
}

#[cfg(test)]
mod region_area_tests {
    use super::region_area;

    #[test]
    fn areas() {
        assert_eq!(region_area("fra"), Some("EU"));
        assert_eq!(region_area("nyc"), Some("NA"));
        assert_eq!(region_area("sfo"), Some("NA"));
        assert_eq!(region_area("sgp"), Some("APAC"));
        // South American boxes count as NA (the preference has no SA choice)
        assert_eq!(region_area("sao"), Some("NA"));
        assert_eq!(region_area("gru"), Some("NA"));
        assert_eq!(region_area("scl"), Some("NA"));
        assert_eq!(region_area("xyz"), None);
    }
}
