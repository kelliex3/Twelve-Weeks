//! Tests of src/ded_client.rs = dedicated.py (srv202-1126), ported from tests/test_dedicated.py (the unit part) and tests/test_ded_ctl_real_1124.py.
//! The daemon crate itself builds on Linux only; this crate includes ded_client.rs through a path and gives it the few daemon helpers it uses, so
//! the same tests run anywhere (Windows included):
//!     cargo run --release -- [path of a matchd binary]      (no path: only the fake-matchd tests; with one: also the real-matchd test)
//! The real-matchd test starts the given binary on loopback ports 17001 / 17003 with T2R_MATCHD_SECRET=itest and stops it by PID.
#![allow(dead_code)]
use parking_lot::Mutex;
use serde_json::{json, Value};
use std::collections::BTreeMap;
use std::io::{BufRead, BufReader, Write};
use std::net::{TcpListener, TcpStream};
use std::sync::atomic::{AtomicBool, Ordering};
use std::sync::Arc;
use std::time::{Duration, Instant};

// ---------------------------------------------------------------- the daemon helpers ded_client.rs uses (the daemon's own are in clock.rs / py.rs / pyfmt.rs / rnd.rs / main.rs / log.rs)
static LOG: Mutex<Vec<String>> = Mutex::new(Vec::new());
pub fn log_line(parts: &[&dyn std::fmt::Display]) {
    let l = parts.iter().map(|p| p.to_string()).collect::<Vec<_>>().join(" ");
    LOG.lock().push(l);
}
#[macro_export]
macro_rules! dlog {
    ($($p:expr),+ $(,)?) => { $crate::log_line(&[$(&$p as &dyn ::std::fmt::Display),+]) };
}
pub mod clock {
    pub fn now() -> f64 {
        std::time::SystemTime::now().duration_since(std::time::UNIX_EPOCH).map(|d| d.as_secs_f64()).unwrap_or(0.0)
    }
}
pub mod c_util {
    pub type Now = std::sync::Arc<dyn Fn() -> f64 + Send + Sync>;
}
pub mod py {
    pub fn strip(s: &str) -> &str {
        s.trim()
    }
}
pub mod pyfmt {
    pub fn str_repr(s: &str) -> String {
        format!("'{}'", s)
    }
    pub fn os_error_repr(e: &std::io::Error) -> String {
        format!("{:?}", e)
    }
}
pub mod rnd {
    use std::sync::atomic::{AtomicU64, Ordering};
    static S: AtomicU64 = AtomicU64::new(0x9E3779B97F4A7C15);
    pub fn randbits(_key: &str, k: u32) -> u64 {
        let mut x = S.fetch_add(0x9E3779B97F4A7C15, Ordering::SeqCst);
        x = (x ^ (x >> 30)).wrapping_mul(0xBF58476D1CE4E5B9);
        x = (x ^ (x >> 27)).wrapping_mul(0x94D049BB133111EB);
        (x ^ (x >> 31)) >> (64 - k)
    }
}
pub fn env_parse<T: std::str::FromStr>(key: &str, default: T) -> T {
    std::env::var(key).ok().and_then(|v| v.trim().parse().ok()).unwrap_or(default)
}
pub fn env_str(key: &str, default: &str) -> String {
    std::env::var(key).unwrap_or_else(|_| default.to_string())
}
/// the daemon side of a matchd "ac" finding (ded_client.rs event "ac"): not part of these tests
pub mod d {
    pub fn dedicated_players(_sid: u32) -> Option<(String, Vec<String>)> {
        None
    }
    pub mod ext_k5 {
        #[allow(clippy::too_many_arguments)]
        pub fn matchd_finding(_t: &str, _mid: &str, _sid: &str, _slot: i64, _kind: &str, _n: i64, _v1: f64, _v2: f64, _w: &str, _act: &str, _detail: &str) {}
    }
}

#[path = "../../../src/ded_client.rs"]
mod ded_client;
use ded_client::*;

// ---------------------------------------------------------------- tiny test kit
static FAILS: Mutex<Vec<String>> = Mutex::new(Vec::new());
static CHECKS: Mutex<usize> = Mutex::new(0);
fn check(c: bool, what: &str) {
    *CHECKS.lock() += 1;
    println!("{}{}", if c { "ok   " } else { "FAIL " }, what);
    if !c {
        FAILS.lock().push(what.to_string());
    }
}
fn wait_for(secs: f64, mut f: impl FnMut() -> bool) -> bool {
    let t0 = Instant::now();
    while t0.elapsed().as_secs_f64() < secs {
        if f() {
            return true;
        }
        std::thread::sleep(Duration::from_millis(30));
    }
    f()
}
fn tok(name: &str) -> String {
    let hex: String = name.bytes().map(|b| format!("{:02x}", b)).collect();
    format!("{}{}", hex, "0123456789abcdef".repeat(8))[..64].to_string()
}
fn sys_clock() -> c_util::Now {
    Arc::new(clock::now)
}
fn fake_sid(p: &[String]) -> u32 {
    let mut h: u32 = 2166136261;
    let mut v: Vec<&String> = p.iter().collect();
    v.sort();
    for t in v {
        for b in t.bytes() {
            h = (h ^ b as u32).wrapping_mul(16777619);
        }
    }
    h
}
fn caps_payload(flags: u8, pings: &[(u8, u16)], pref: Option<u8>) -> Vec<u8> {
    let mut v = vec![flags, pings.len() as u8];
    for (r, ms) in pings {
        v.push(*r);
        v.extend_from_slice(&ms.to_le_bytes());
    }
    if let Some(p) = pref {
        v.push(p);
    }
    v
}
fn ded(mode: i64, spec: &str, clk: c_util::Now) -> Dedicated {
    Dedicated::new(mode, parse_regions(spec), "x".into(), clk, fake_sid)
}
fn names(r: &Option<Arc<Region>>) -> String {
    r.as_ref().map(|r| r.name.clone()).unwrap_or_else(|| "None".into())
}
fn logs_take() -> Vec<String> {
    std::mem::take(&mut *LOG.lock())
}

// ---------------------------------------------------------------- a fake matchd: the control link of one region (auth, pongs, every other line recorded, replies injectable)
struct Fake {
    port: u16,
    lines: Arc<Mutex<Vec<Value>>>,
    conn: Arc<Mutex<Option<TcpStream>>>,
    auths: Arc<Mutex<Vec<String>>>,
    stop: Arc<AtomicBool>,
    /// no pongs (a half-open link: the box is gone, writes still succeed)
    mute: Arc<AtomicBool>,
}
impl Fake {
    fn start() -> Fake {
        let l = TcpListener::bind("127.0.0.1:0").unwrap();
        let port = l.local_addr().unwrap().port();
        let f = Fake { port, lines: Default::default(), conn: Default::default(), auths: Default::default(), stop: Arc::new(AtomicBool::new(false)), mute: Arc::new(AtomicBool::new(false)) };
        let (lines, conn, auths, stop, mute) = (f.lines.clone(), f.conn.clone(), f.auths.clone(), f.stop.clone(), f.mute.clone());
        std::thread::spawn(move || {
            l.set_nonblocking(true).unwrap();
            while !stop.load(Ordering::SeqCst) {
                match l.accept() {
                    Ok((s, _)) => {
                        s.set_nonblocking(false).unwrap();
                        *conn.lock() = Some(s.try_clone().unwrap());
                        let (lines, auths, stop2, mute2) = (lines.clone(), auths.clone(), stop.clone(), mute.clone());
                        std::thread::spawn(move || {
                            let mut w = s.try_clone().unwrap();
                            let rd = BufReader::new(s);
                            let mut first = true;
                            for line in rd.lines() {
                                let Ok(line) = line else { break };
                                if stop2.load(Ordering::SeqCst) {
                                    break;
                                }
                                let Ok(v) = serde_json::from_str::<Value>(&line) else { continue };
                                if first {
                                    first = false;
                                    auths.lock().push(v.get("auth").and_then(|a| a.as_str()).unwrap_or("").to_string());
                                    continue;
                                }
                                if v.get("op").and_then(|o| o.as_str()) == Some("ping") {
                                    if mute2.load(Ordering::SeqCst) {
                                        continue;
                                    }
                                    let _ = writeln!(w, "{}", json!({ "ev": "pong", "t": v["t"], "matches": 0 }));
                                    continue;
                                }
                                lines.lock().push(v);
                            }
                        });
                    }
                    Err(_) => std::thread::sleep(Duration::from_millis(20)),
                }
            }
        });
        f
    }
    fn say(&self, v: Value) {
        if let Some(c) = self.conn.lock().as_mut() {
            let _ = writeln!(c, "{}", v);
        }
    }
    fn drop_link(&self) {
        if let Some(c) = self.conn.lock().take() {
            let _ = c.shutdown(std::net::Shutdown::Both);
        }
    }
    fn ops(&self, op: &str) -> Vec<Value> {
        self.lines.lock().iter().filter(|v| v.get("op").and_then(|o| o.as_str()) == Some(op)).cloned().collect()
    }
}

fn main() {
    std::env::set_var("T2R_DED_ALLOW_LOOPBACK", "1");
    let t: Vec<String> = ["Alice", "Bob", "Carol", "Dave", "Eve", "Frank", "Gina", "Hal", "Ivy"].iter().map(|n| tok(n)).collect();
    let args: Vec<String> = std::env::args().collect();

    // ---- unit: region list, caps report, region pick (test_dedicated.py)
    let regs = parse_regions("EU=203.0.113.10:7001:7003, USW=198.51.100.20");
    check(
        regs.iter().map(|r| (r.name.as_str(), r.ip.as_str(), r.udp, r.ctl)).collect::<Vec<_>>() == vec![("EU", "203.0.113.10", 7001, 7003), ("USW", "198.51.100.20", 7001, 7003)],
        "parse_regions: name=ip:udp:ctl, ports default to 7001 / 7003",
    );
    let lo = parse_regions("loc=127.0.0.1:17001:17003@10.0.0.5, eu=1.2.3.4:7001:7003@");
    check(lo[0].ctl_host == "10.0.0.5" && lo[1].ctl_host == "1.2.3.4" && lo[0].ip == "127.0.0.1", "parse_regions: name=ip:udp:ctl@host = where the control link connects (default: the game ip)");
    check(parse_regions("junk, =x").len() == 1 && parse_regions("").is_empty(), "parse_regions: an entry without '=' is skipped");

    let clk = Arc::new(Mutex::new(1000.0f64));
    let c2 = clk.clone();
    let d = ded(1, "EU=203.0.113.10:7001:7003, USW=198.51.100.20", Arc::new(move || *c2.lock()));
    for r in &d.regions {
        r.set_pong_age(0.0);
    }
    let rep = d.caps_report(&t[0], &caps_payload(1, &[(0, 30), (1, 150)], None));
    let il = rep[1] as usize;
    check(rep[0] == 2 && il == "203.0.113.10".len() && &rep[2..2 + il] == b"203.0.113.10" && u16::from_le_bytes([rep[2 + il], rep[3 + il]]) == 7001, "0xC5 reply lists the regions to ping (ip, udp port)");
    d.caps_report(&t[1], &caps_payload(1, &[(0, 120), (1, 90)], None));
    let two = vec![t[0].clone(), t[1].clone()];
    check(names(&d.pick_region(&two)) == "EU", "region pick: lowest worst-player RTT (EU worst 120 ms, USW worst 150 ms) -> EU");
    d.caps_report(&t[0], &caps_payload(1, &[(0, 300), (1, 150)], None));
    check(names(&d.pick_region(&two)) == "USW", "region pick follows new pings (EU worst 300 ms) -> USW");
    d.regions[1].set_pong_age(60.0);
    check(names(&d.pick_region(&two)) == "EU", "a region without a fresh health pong is not used");
    d.regions[1].set_pong_age(0.0);
    d.caps_report(&t[2], &[0, 0]);
    check(d.wants(&[t[0].clone(), t[1].clone(), t[2].clone()]).is_none(), "mode 1: a player whose ext lacks the capability -> player host");
    check(d.wants(&two).is_some(), "mode 1: every player capable -> dedicated");
    *clk.lock() += CAPS_FRESH_S + 1.0;
    check(d.wants(&two).is_none(), "mode 1: stale capability reports -> player host");
    let d2 = ded(2, "EU=203.0.113.10:7001:7003, USW=198.51.100.20", sys_clock());
    for r in &d2.regions {
        r.set_pong_age(0.0);
    }
    check(*MAX_PLAYERS == 8 && d2.wants(&t[..8]).is_some() && d2.wants(&t[..9]).is_none(), "8 players fit a dedicated match (every seat is a player), 9 keep a player host");
    check(ded(0, "EU=203.0.113.10:7001:7003", sys_clock()).wants(&t[..2]).is_none(), "T2R_DEDICATED=0: never dedicated");
    check(!ded(0, "EU=203.0.113.10:7001:7003", sys_clock()).enabled() && !ded(1, "", sys_clock()).enabled() && ded(2, "EU=203.0.113.10", sys_clock()).enabled(), "enabled() = mode 1 / 2 and a region");
    // short / odd frames never fail
    let d0 = ded(0, "EU=203.0.113.10:7001:7003", sys_clock());
    d0.caps_report("a", &[]);
    d0.caps_report("a", &[1]);
    d0.caps_report("a", &[1, 5, 0, 1]);
    check(true, "a short or odd 0xC4 frame never fails");
    // T2R_DEDICATED=0: only the preference is kept and the capability record can never switch a match on
    d0.caps_report(&t[0], &caps_payload(1, &[(0, 30)], Some(2)));
    check(d0.pref_of(&t[0]) == Some("EU") && d0.caps_of(&t[0]).is_none(), "mode 0: the preference is stored (EU), the capability is not");
    d0.caps_report(&t[0], &caps_payload(1, &[(0, 30)], Some(0)));
    d0.caps_report("a", &[]);
    check(d0.pref_of(&t[0]).is_none() && !d0.has_prefs(), "mode 0: ANY is not stored (an empty store lets matchmaking skip every lock check)");

    // ---- the region-collision check
    let (pub_ip, pub_udp) = (env_str("T2R_PUB_IP", "209.25.141.16"), env_parse("T2R_PUB_UDP_PORT", 15389i64));
    logs_take();
    let d3 = Dedicated::new(2, vec![Region::new("PUB", &pub_ip, pub_udp, 7003, None), Region::new("OK", "203.0.113.10", pub_udp, 7003, None), Region::new("OK2", &pub_ip, 7001, 7003, None)], "x".into(), sys_clock(), fake_sid);
    let lg = logs_take();
    check(d3.regions.iter().map(|r| r.name.as_str()).collect::<Vec<_>>() == ["OK", "OK2"] && lg.iter().any(|x| x.contains("PUB") && x.contains("REFUSED")), "a region on the daemon's own P2P relay ip:udp is refused with a log line (same ip, other port is fine)");
    std::env::remove_var("T2R_DED_ALLOW_LOOPBACK");
    let d4 = Dedicated::new(2, vec![Region::new("LO", "127.0.0.1", 7001, 7003, None), Region::new("EU2", "203.0.113.11", 7001, 7003, None)], "x".into(), sys_clock(), fake_sid);
    let lg = logs_take();
    check(d4.regions.iter().map(|r| r.name.as_str()).collect::<Vec<_>>() == ["EU2"] && lg.iter().any(|x| x.contains("LO") && x.contains("REFUSED") && x.contains("127.0.0.1")), "a region at 127.0.0.1 (a Steam helper's address) is refused with a log line");
    std::env::set_var("T2R_DED_ALLOW_LOOPBACK", "1");
    check(Dedicated::new(2, vec![Region::new("LO", "127.0.0.1", 7001, 7003, None)], "x".into(), sys_clock(), fake_sid).regions.len() == 1, "T2R_DED_ALLOW_LOOPBACK=1 lifts the 127.0.0.1 rule");

    // ---- region preference locks the region pick (dedicated.py region_ok / pref_of)
    let dl = ded(2, "fra=203.0.113.10:7001:7003, nyc=198.51.100.20:7001:7003, x1=192.0.2.9:7001:7003", sys_clock());
    for r in &dl.regions {
        r.set_pong_age(0.0);
    }
    dl.caps_report(&t[0], &caps_payload(1, &[(0, 200), (1, 20)], Some(2)));
    dl.caps_report(&t[1], &caps_payload(1, &[(0, 200), (1, 20)], Some(0)));
    let lk = vec![t[0].clone(), t[1].clone()];
    check(names(&dl.pick_region(&lk)) == "fra", "an EU-locked player: only a region of its area (fra) although nyc has the lower RTT");
    dl.caps_report(&t[0], &caps_payload(1, &[(0, 200), (1, 20)], Some(1)));
    check(names(&dl.pick_region(&lk)) == "nyc", "an NA-locked player: nyc");
    dl.caps_report(&t[1], &caps_payload(1, &[], Some(2)));
    check(dl.pick_region(&lk).is_none(), "an NA-locked and an EU-locked player: no region hosts both");
    dl.caps_report(&t[0], &caps_payload(1, &[(0, 200), (1, 20)], Some(0)));
    dl.caps_report(&t[1], &caps_payload(1, &[(0, 200), (1, 20)], Some(0)));
    check(names(&dl.pick_region(&lk)) == "x1", "nobody locked: a region of unknown area may host (and with no ping known it costs 0), unlike for a locked player");
    // 11-29: ASIA-PACIFIC (pref 3) = the sgp box; a party member takes the leader's preference
    let da = ded(2, "fra=203.0.113.10:7001:7003, nyc=198.51.100.20:7001:7003, sgp=192.0.2.30:7001:7003", sys_clock());
    for r in &da.regions {
        r.set_pong_age(0.0);
    }
    da.caps_report(&t[0], &caps_payload(1, &[(0, 20), (1, 30), (2, 180)], Some(3)));
    da.caps_report(&t[1], &caps_payload(1, &[(0, 20), (1, 30), (2, 180)], Some(0)));
    check(da.pref_of(&t[0]) == Some("APAC") && names(&da.pick_region(&lk)) == "sgp", "an APAC-locked player: only sgp, although fra / nyc ping lower");
    check(region_area("sgp1") == Some("APAC") && region_area("SIN") == Some("APAC") && region_area("fra1") == Some("EU") && region_area("sfo3") == Some("NA"), "region_area: sgp / sin = APAC");
    da.caps_report(&t[1], &caps_payload(1, &[(0, 20), (1, 30), (2, 180)], Some(2)));
    check(da.pick_region(&lk).is_none(), "an APAC-locked and an EU-locked player: no region hosts both");
    let (l0, m1) = (t[0].clone(), t[1].clone());
    da.set_lead_of(Arc::new(move |x: &str| if x == m1 { l0.clone() } else { x.to_string() }));
    check(da.pref_of(&t[1]) == Some("APAC") && names(&da.pick_region(&lk)) == "sgp", "a party member (own pick EU) takes the leader's APAC: the party gets sgp");
    da.caps_report(&t[0], &caps_payload(1, &[(0, 20), (1, 30), (2, 180)], Some(0)));
    check(da.pref_of(&t[1]).is_none() && names(&da.pick_region(&lk)) == "fra", "leader ANY: the whole party is ANY (lowest worst RTT, fra), the member's own EU pick does not count");

    // ---- plan: the ping limit drops far players, parties drop whole; lobby_cap
    let dp = ded(2, "EU=203.0.113.10:7001:7003", sys_clock());
    dp.regions[0].set_pong_age(0.0);
    for (i, ms) in [30u16, 40, 300, 50].iter().enumerate() {
        dp.caps_report(&t[i], &caps_payload(1, &[(0, *ms)], None));
    }
    let four: Vec<String> = t[..4].to_vec();
    let p = dp.plan(&four, Some(190), None).unwrap();
    check(p.1 == [t[0].clone(), t[1].clone(), t[3].clone()] && p.2 == [t[2].clone()], "plan: the player over the limit to the region is dropped, the rest kept (order kept)");
    let (t2, t3) = (t[2].clone(), t[3].clone());
    let party = move |x: &str| -> Vec<String> {
        if x == t2 || x == t3 {
            vec![t2.clone(), t3.clone()]
        } else {
            vec![x.to_string()]
        }
    };
    let p = dp.plan(&four, Some(190), Some(&party)).unwrap();
    check(p.1 == [t[0].clone(), t[1].clone()] && p.2 == [t[2].clone(), t[3].clone()], "plan: a party with one member over the limit drops whole");
    check(dp.plan(&four, None, None).unwrap().2.is_empty() && dp.plan(&four, Some(0), None).unwrap().2.is_empty(), "plan: limit None / 0 = no ping limit");
    check(dp.lobby_cap(&four, 6, Some(190), None) == 6 && dp.lobby_cap(&t[..3].to_vec(), 6, Some(190), None) == 6, "lobby_cap: a plan that drops somebody keeps the normal cap");
    check(dp.lobby_cap(&[t[0].clone(), t[1].clone()], 99, Some(190), None) == *MAX_PLAYERS, "lobby_cap: a dedicated match can form from all of them: ENGINE_SLOTS seats");
    dp.regions[0].set_pong_age(60.0);
    check(dp.plan(&four, Some(190), None).is_none() && dp.lobby_cap(&four, 6, None, None) == 6, "plan: no healthy region -> None (player-hosted), cap normal");
    let dm1 = ded(1, "EU=203.0.113.10:7001:7003", sys_clock());
    dm1.regions[0].set_pong_age(0.0);
    dm1.caps_report(&t[0], &caps_payload(1, &[(0, 30)], None));
    dm1.caps_report(&t[1], &caps_payload(0, &[(0, 30)], None));
    check(dm1.plan(&[t[0].clone(), t[1].clone()], None, None).is_none() && dm1.plan(&[t[0].clone()], None, None).is_some(), "plan, mode 1: a player without the capability -> None");
    // 11-27 (pre-mortem item 1): an unknown RTT to the region (no UDP answer: 0xFFFF in the report) is dropped in mode 1, kept in mode 2
    let du = ded(1, "EU=203.0.113.10:7001:7003,NA=203.0.113.20:7001:7003", sys_clock());
    du.regions[0].set_pong_age(0.0);
    du.regions[1].set_pong_age(0.0);
    du.caps_report(&t[0], &caps_payload(1, &[(0, 30), (1, 120)], None));
    du.caps_report(&t[1], &caps_payload(1, &[(0, 0xFFFF), (1, 110)], None));
    du.caps_report(&t[2], &caps_payload(1, &[(0, 40), (1, 0xFFFF)], None));
    let three: Vec<String> = t[..3].to_vec();
    let p = du.plan(&three, Some(190), None).unwrap();
    check(p.1.len() == 2 && !p.2.is_empty(), "plan, mode 1: a player with no RTT to a region is dropped from that region (no region keeps all three)");
    let p = du.plan(&[t[0].clone(), t[1].clone()], None, None).unwrap();
    check(p.0.name == "NA" && p.2.is_empty(), "plan, mode 1, no ping limit: the region both players answered from (NA), not EU where one has no RTT");
    du.caps_report(&t[3], &caps_payload(1, &[], None));
    check(du.plan(&[t[0].clone(), t[3].clone()], None, None).is_some_and(|p| p.2 == [t[3].clone()]), "plan, mode 1: a report with no pings at all = dropped everywhere");
    let d2u = ded(2, "EU=203.0.113.10:7001:7003", sys_clock());
    d2u.regions[0].set_pong_age(0.0);
    check(d2u.plan(&[t[0].clone(), t[1].clone()], Some(190), None).is_some_and(|p| p.2.is_empty()), "plan, mode 2 (test): players without any report are kept");
    // 11-27 (pre-mortem item 3): jip_ok
    let js = 0x5151u32;
    du.assign(js, &du.regions[0].clone());
    check(du.jip_ok(&t[0], js).is_ok(), "jip_ok: capability + RTT to the match's region");
    check(du.jip_ok(&t[1], js).is_err(), "jip_ok: no RTT to the match's region -> refused");
    check(du.jip_ok(&t[5], js).is_err(), "jip_ok: no report at all (201 client) -> refused");
    du.caps_report(&t[6], &caps_payload(0, &[(0, 30)], None));
    check(du.jip_ok(&t[6], js).is_err(), "jip_ok: no capability flag (t2r-no-dedicated.txt) -> refused");
    check(du.jip_ok(&t[0], 0x7777).is_err(), "jip_ok: a sid with no region -> refused");
    check(dm1.rtt(&t[0], &dm1.regions[0]) == Some(30) && dm1.rtt(&t[1], &dm1.regions[0]) == Some(30) && dm1.rtt(&t[5], &dm1.regions[0]).is_none(), "rtt: from the op 0xC4 report, None when unknown");

    // ---- per-match flag, gen, export / adopt, stale events
    let g = ded(2, "EU=203.0.113.10:7001:7003", sys_clock());
    let r0 = g.regions[0].clone();
    g.assign(0x55, &r0);
    let g1 = g.gen_of(0x55).unwrap();
    g.assign(0x55, &r0);
    let g2 = g.gen_of(0x55).unwrap();
    check(g1 != g2, "a new assign under the same sid gets a new gen");
    let got: Arc<Mutex<Vec<String>>> = Default::default();
    let (ga, gb) = (got.clone(), got.clone());
    g.set_hooks(Arc::new(move |sid, w, _| ga.lock().push(format!("result {:x} {}", sid, w))), Arc::new(move |sid, _| gb.lock().push(format!("closed {:x}", sid))));
    g.event(&r0, &json!({"ev": "result", "sid": 0x55, "gen": g1, "winner": 1}));
    g.event(&r0, &json!({"ev": "closed", "sid": 0x55, "gen": g1, "why": "replaced"}));
    check(got.lock().is_empty(), "result / close of the older match under the same sid are ignored");
    g.event(&r0, &json!({"ev": "result", "sid": 0x55, "gen": g2, "winner": 1}));
    check(*got.lock() == ["result 55 1"], "the current match's result is taken");
    check(g.is_flagged(0x55), "flag set by assign");
    let ex = g.export(0x55).unwrap();
    check(ex == json!({"region": "EU", "gen": g2}) && g.export(0x66).is_none(), "export: {region, gen} of a flagged match, None for another");
    let g3 = ded(2, "EU=203.0.113.10:7001:7003", sys_clock());
    let a = g3.adopt(0x55, Some("EU"), Some(g2 as i64));
    check(a.is_some() && g3.is_flagged(0x55) && g3.gen_of(0x55) == Some(g2) && g3.region_of(0x55).is_some(), "adopt: flag, region and the SAME generation back after a restart");
    check(g3.adopt(0x77, Some("GONE"), None).is_none() && g3.is_flagged(0x77) && g3.region_of(0x77).is_none(), "adopt with a region that is not configured any more: flagged all the same, no region");
    g3.unflag(0x77);
    check(!g3.is_flagged(0x77), "unflag: a lineup that played dedicated before and queues again is not dedicated");
    check(!g3.sync(0x77, &BTreeMap::new(), 1, 8, "", None), "sync on a match without a region: false (nothing sent)");
    // is_dedicated looks the match up by its session id
    let pl = vec![t[0].clone(), t[1].clone()];
    let g4 = ded(2, "EU=203.0.113.10:7001:7003", sys_clock());
    check(!g4.is_dedicated(&pl) && !g4.is_dedicated(&[]), "is_dedicated: nothing flagged = false");
    g4.assign(fake_sid(&pl), &g4.regions[0].clone());
    check(g4.is_dedicated(&pl) && !g4.is_dedicated(&[t[2].clone()]), "is_dedicated: by the session id of the player list");

    // ---- a fake matchd: link, auth, sync dedupe, join, intstate, end once, forget, events, reconnect
    let f = Fake::start();
    let dd = Arc::new(Dedicated::new(2, vec![Region::new("loc", "127.0.0.1", 17999, f.port as i64, None)], "s3cret".into(), sys_clock(), fake_sid));
    let res: Arc<Mutex<Vec<(u32, i64, String)>>> = Default::default();
    let clo: Arc<Mutex<Vec<(u32, Option<String>)>>> = Default::default();
    let (r1, c1) = (res.clone(), clo.clone());
    dd.set_hooks(
        Arc::new(move |sid, w, info| r1.lock().push((sid, w, info.get("why").and_then(|v| v.as_str()).unwrap_or("").to_string()))),
        Arc::new(move |sid, why| c1.lock().push((sid, why.map(|s| s.to_string())))),
    );
    dd.start_links();
    let r = dd.regions[0].clone();
    check(wait_for(8.0, || r.healthy()), "fake matchd: link up + pong");
    check(*f.auths.lock() == ["s3cret"], "the first line of a link is {auth: secret}");
    let sid = 0x1234abcdu32;
    dd.assign(sid, &r);
    let mut ro: BTreeMap<i64, (String, i64)> = BTreeMap::new();
    ro.insert(0, ("A".into(), 0));
    ro.insert(1, ("B".into(), 1));
    check(dd.sync(sid, &ro, 5, 8, "interrogation", None), "create sent");
    check(wait_for(3.0, || f.ops("create").len() == 1), "the fake got it");
    let c = f.ops("create")[0].clone();
    check(
        c["sid"] == json!(sid) && c["gen"] == json!(dd.gen_of(sid).unwrap()) && c["map"] == json!(5) && c["spawns"] == json!(8) && c["mode"] == json!("interrogation")
            && c["roster"] == json!({"0": {"name": "A", "team": 0}, "1": {"name": "B", "team": 1}}),
        "create {op, sid, gen, roster {slot: {name, team}}, map, spawns, mode}",
    );
    check(c["spawns"].is_i64() && c["map"].is_i64(), "spawns and map are JSON integers");
    dd.sync(sid, &ro, 5, 8, "interrogation", None);
    std::thread::sleep(Duration::from_millis(300));
    check(f.ops("create").len() == 1, "an unchanged match is not sent again (inside RESYNC_S)");
    ro.insert(3, ("C".into(), 1));
    dd.sync(sid, &ro, 5, 8, "interrogation", None);
    check(wait_for(3.0, || f.ops("create").len() == 2), "a changed roster is sent");
    check(dd.join(sid, 3, "C", 1), "join sent");
    check(wait_for(3.0, || !f.ops("join").is_empty()), "the fake got the join");
    check(f.ops("join")[0] == json!({"op": "join", "sid": sid, "slot": 3, "name": "C", "team": 1}), "join {op, sid, slot, name, team}");
    check(!dd.join(0x99, 3, "C", 1), "join for a sid with no region: false");
    // a refused join clears the dedupe: the next sync creates the match again
    f.say(json!({"ev": "joined", "sid": sid, "slot": 3, "ok": false}));
    std::thread::sleep(Duration::from_millis(300));
    dd.sync(sid, &ro, 5, 8, "interrogation", None);
    check(wait_for(3.0, || f.ops("create").len() == 3), "a refused join (ev joined ok false) makes the next sync re-create the match");
    check(logs_take().iter().any(|l| l.contains("refused the join of slot 3")), "...and logs it");
    // intstate: sent on change, not again unchanged
    check(dd.intstate(sid, [2, 1], [3, 0], 5), "intstate sent");
    dd.intstate(sid, [2, 1], [3, 0], 5);
    std::thread::sleep(Duration::from_millis(300));
    check(
        f.ops("intstate").len() == 1 && f.ops("intstate")[0] == json!({"op": "intstate", "sid": sid, "stages": [2, 1], "progress": [3, 0], "need": 5}),
        "intstate {op, sid, stages, progress, need}, an unchanged state is not sent again",
    );
    dd.intstate(sid, [3, 1], [3, 0], 5);
    check(wait_for(3.0, || f.ops("intstate").len() == 2), "a change (stage 3) is sent at once");
    // end: once per match
    dd.end(sid, 1, "interrogation");
    dd.end(sid, 1, "interrogation");
    std::thread::sleep(Duration::from_millis(300));
    check(f.ops("end").len() == 1 && f.ops("end")[0] == json!({"op": "end", "sid": sid, "winner": 1, "why": "interrogation"}), "a doubled interrogation end sends one {op: end, sid, winner, why}");
    // result / closed events reach the hooks
    f.say(json!({"ev": "result", "sid": sid, "gen": dd.gen_of(sid).unwrap(), "winner": 1, "info": {"why": "interrogation"}}));
    check(wait_for(3.0, || res.lock().len() == 1) && res.lock()[0] == (sid, 1, "interrogation".to_string()), "a result event reaches on_result (sid, winner, info)");
    f.say(json!({"ev": "closed", "sid": sid, "gen": dd.gen_of(sid).unwrap(), "why": "empty"}));
    check(wait_for(3.0, || clo.lock().len() == 1) && clo.lock()[0] == (sid, Some("empty".to_string())), "a closed event reaches on_closed");
    dd.sync(sid, &ro, 5, 8, "interrogation", None);
    check(wait_for(3.0, || f.ops("create").len() == 4), "after a closed event the next sync creates the match again");
    // reconnect: the matchd drops the link, the daemon comes back (3 s later) and authenticates again
    let n_auth = f.auths.lock().len();
    f.drop_link();
    check(wait_for(15.0, || f.auths.lock().len() > n_auth), "reconnect: the link comes back and authenticates again");
    check(wait_for(8.0, || r.linked()), "reconnect: a control link is registered again");
    check(wait_for(6.0, || r.healthy()), "reconnect: pongs again");
    // 11-27 (pre-mortem item 2): after a reconnect the next sync sends the (unchanged) match at once, not after RESYNC_S
    let nc = f.ops("create").len();
    dd.sync(sid, &ro, 5, 8, "interrogation", None);
    check(wait_for(3.0, || f.ops("create").len() == nc + 1), "reconnect: an unchanged match is created again on the next sync (a restarted matchd has none)");
    check(logs_take().iter().any(|l| l.contains("match(es) sent again on the next sync")), "...and the link-up line says so");
    // the time left rides along as duration; it is not part of the change key
    ro.insert(5, ("D".into(), 1));
    dd.sync(sid, &ro, 5, 8, "interrogation", Some(312.4));
    check(wait_for(3.0, || f.ops("create").len() == nc + 2) && f.ops("create").last().unwrap()["duration"] == json!(312.0), "sync with the time left: duration in the create");
    dd.sync(sid, &ro, 5, 8, "interrogation", Some(300.0));
    std::thread::sleep(Duration::from_millis(300));
    check(f.ops("create").len() == nc + 2, "a sync whose only change is the time left is not sent again");
    // 11-27 (pre-mortem item 13): a half-open link (no pongs, writes still succeed) is dropped and connected again
    let n_auth = f.auths.lock().len();
    f.mute.store(true, Ordering::SeqCst);
    check(wait_for(10.0, || !r.healthy()), "half-open: the region turns unhealthy without pongs");
    check(wait_for(25.0, || f.auths.lock().len() > n_auth), "half-open: the link is dropped after 2 x HEALTH_DEAD_S without a pong and comes back");
    f.mute.store(false, Ordering::SeqCst);
    check(logs_take().iter().any(|l| l.contains("no pong for")), "...with a 'no pong' line");
    check(wait_for(8.0, || r.healthy()), "half-open: pongs again after the reconnect");
    // forget: close sent, every record gone
    dd.forget(sid);
    check(wait_for(3.0, || f.ops("close").len() == 1) && f.ops("close")[0] == json!({"op": "close", "sid": sid}), "forget sends {op: close, sid}");
    check(!dd.is_flagged(sid) && dd.gen_of(sid).is_none() && dd.region_of(sid).is_none(), "forget drops flag, gen and region");
    dd.stop_links();
    f.stop.store(true, Ordering::SeqCst);

    let fb = Fake::start();
    let bd = Arc::new(Dedicated::new(2, vec![Region::new("blk", "127.0.0.1", 17998, fb.port as i64, None)], "s3cret".into(), sys_clock(), fake_sid));
    let gate = Arc::new(AtomicBool::new(false));
    let seen: Arc<Mutex<Vec<u32>>> = Default::default();
    let (g2, s2) = (gate.clone(), seen.clone());
    bd.set_hooks(
        Arc::new(move |sid, _, _| {
            while !g2.load(Ordering::SeqCst) {
                std::thread::sleep(Duration::from_millis(20));
            }
            s2.lock().push(sid);
        }),
        Arc::new(|_, _| {}),
    );
    bd.start_links();
    let rb = bd.regions[0].clone();
    check(wait_for(8.0, || rb.healthy()), "blocked hook: link up + pong");
    logs_take();
    for s in [0x51u32, 0x52] {
        fb.say(json!({"ev": "result", "sid": s, "winner": 0, "info": {}}));
    }
    let t0 = Instant::now();
    let mut up = true;
    while t0.elapsed() < Duration::from_secs(18) {
        if !rb.healthy() {
            up = false;
            break;
        }
        std::thread::sleep(Duration::from_millis(200));
    }
    check(up && !logs_take().iter().any(|l| l.contains("no pong for")), "a result hook blocked for 18 s (database lock) does not stop the pongs: the link stays up");
    gate.store(true, Ordering::SeqCst);
    check(wait_for(3.0, || *seen.lock() == [0x51, 0x52]), "...and the held events are handled in order once it returns");
    bd.stop_links();
    fb.stop.store(true, Ordering::SeqCst);

    // ---- no secret: T2R_DEDICATED switches itself off with a line
    logs_take();
    let ns = Arc::new(Dedicated::new(2, vec![Region::new("loc", "127.0.0.1", 17999, 1, None)], String::new(), sys_clock(), fake_sid));
    ns.start_links();
    check(ns.mode() == 0 && !ns.enabled() && logs_take().iter().any(|l| l.contains("T2R_MATCHD_SECRET is not set")), "T2R_MATCHD_SECRET not set: dedicated switches itself off with a log line");

    // ---- a REAL matchd on loopback (test_ded_ctl_real_1124.py)
    if let Some(exe) = args.get(1) {
        real_matchd(exe);
        real_voice(exe);
        real_rec(exe);
    } else {
        println!("(no matchd binary given: the real-matchd test is skipped)");
    }

    let fails = FAILS.lock().clone();
    println!("\n{} checks, {} FAIL(s)", *CHECKS.lock(), fails.len());
    for f in &fails {
        println!("  FAILED: {}", f);
    }
    std::process::exit(if fails.is_empty() { 0 } else { 1 });
}

/// create, join (ok / slot 0 free / slot 9 refused / unknown match refused), intstate, one result for a doubled interrogation end
fn spawn_matchd(exe: &str) -> std::process::Child {
    let c = std::process::Command::new(exe)
        .env("T2R_MATCHD_SECRET", "itest")
        .env("T2R_MATCHD_UDP", "17001")
        .env("T2R_MATCHD_CTL", "17003")
        .env("T2R_MATCHD_BIND", "127.0.0.1")
        .env("T2R_MATCHD_REC", "0")
        .stdout(std::process::Stdio::null())
        .stderr(std::process::Stdio::null())
        .spawn()
        .expect("start matchd");
    std::thread::sleep(Duration::from_millis(1500));
    c
}

/// one {"op": "status"} on a control link of its own
fn ctl_status(port: u16, secret: &str) -> Value {
    let Ok(mut s) = TcpStream::connect(("127.0.0.1", port)) else { return Value::Null };
    let _ = s.set_read_timeout(Some(Duration::from_secs(3)));
    let _ = writeln!(s, "{}", json!({ "auth": secret }));
    let _ = writeln!(s, "{}", json!({ "op": "status" }));
    let rd = BufReader::new(s);
    for line in rd.lines() {
        let Ok(line) = line else { break };
        if let Ok(v) = serde_json::from_str::<Value>(&line) {
            if v["ev"] == json!("status") {
                return v;
            }
        }
    }
    Value::Null
}

fn real_matchd(exe: &str) {
    let mut child = spawn_matchd(exe);
    let d = Arc::new(Dedicated::new(1, parse_regions("loc=127.0.0.1:17001:17003"), "itest".into(), sys_clock(), fake_sid));
    let res: Arc<Mutex<Vec<(u32, i64, Value)>>> = Default::default();
    let r1 = res.clone();
    d.set_hooks(Arc::new(move |sid, w, info| r1.lock().push((sid, w, info.clone()))), Arc::new(|_, _| {}));
    d.start_links();
    let r = d.regions[0].clone();
    let sid = 0x1234abcdu32;
    logs_take();
    check(wait_for(10.0, || r.healthy()), &format!("REAL matchd: link up + pong (rtt {:?} ms)", r.rtt_ms.lock().map(|x| (x * 10.0).round() / 10.0)));
    d.assign(sid, &r);
    let mut ro: BTreeMap<i64, (String, i64)> = BTreeMap::new();
    ro.insert(0, ("A".into(), 0));
    ro.insert(1, ("B".into(), 1));
    check(d.sync(sid, &ro, 5, 8, "interrogation", None), "REAL matchd: create sent");
    std::thread::sleep(Duration::from_millis(500));
    // the replies come back as events on the link thread: a refused join is logged by event() ("refused the join of slot N"), an accepted one is silent
    check(d.join(sid, 3, "C", 1), "REAL matchd: join sent");
    std::thread::sleep(Duration::from_millis(500));
    check(!logs_take().iter().any(|l| l.contains("refused the join of slot 3")), "REAL matchd: join slot 3 accepted (no 'refused' line)");
    ro.remove(&0);
    ro.insert(3, ("C".into(), 1));
    d.sync(sid, &ro, 5, 8, "interrogation", None); // player 0 left
    std::thread::sleep(Duration::from_millis(500));
    check(d.join(sid, 0, "Z", 0), "REAL matchd: join into the freed slot 0 sent");
    std::thread::sleep(Duration::from_millis(500));
    check(!logs_take().iter().any(|l| l.contains("refused the join of slot 0")), "REAL matchd: slot 0 is a joinable seat (a freed player slot)");
    check(d.join(sid, 9, "X", 0), "REAL matchd: join slot 9 sent");
    std::thread::sleep(Duration::from_millis(500));
    check(logs_take().iter().any(|l| l.contains("refused the join of slot 9")), "REAL matchd: slot 9 refused");
    check(r.send(&json!({"op": "join", "sid": 0x99, "slot": 4, "name": "Y", "team": 0})), "REAL matchd: join unknown match sent (raw)");
    std::thread::sleep(Duration::from_millis(500));
    check(logs_take().iter().any(|l| l.contains("refused the join of slot 4") && l.contains("00000099")), "REAL matchd: an unknown match is refused");
    check(d.intstate(sid, [1, 0], [2, 0], 5), "REAL matchd: intstate sent");
    std::thread::sleep(Duration::from_millis(500));
    check(logs_take().iter().all(|l| !l.contains("error:")), "REAL matchd: intstate accepted (no error event)");
    d.end(sid, 1, "interrogation");
    d.end(sid, 1, "interrogation");
    check(wait_for(5.0, || !res.lock().is_empty()), "REAL matchd: a result came back");
    std::thread::sleep(Duration::from_millis(1500));
    let rv = res.lock().clone();
    check(rv.len() == 1 && rv[0].1 == 1, &format!("REAL matchd: ONE result for the doubled interrogation end, winner 1: {:?}", rv.iter().map(|x| (x.0, x.1)).collect::<Vec<_>>()));
    check(rv.first().map(|x| x.2.get("why").and_then(|v| v.as_str()) == Some("interrogation")).unwrap_or(false), "REAL matchd: why = interrogation");
    // 11-27 (pre-mortem item 2): the matchd restarts mid-match: the link comes back, the next sync creates the match again with the time left
    let sid2 = 0x2222_0001u32;
    d.assign(sid2, &r);
    let mut ro2: BTreeMap<i64, (String, i64)> = BTreeMap::new();
    ro2.insert(0, ("A".into(), 0));
    ro2.insert(1, ("B".into(), 1));
    check(d.sync(sid2, &ro2, 5, 8, "", None), "REAL matchd restart: the match is created");
    let pid = child.id();
    let _ = child.kill();
    let _ = child.wait();
    println!("(matchd pid {} killed for the restart test)", pid);
    let mut child = spawn_matchd(exe);
    check(wait_for(20.0, || r.linked() && r.healthy()), "REAL matchd restart: the link is up again");
    check(logs_take().iter().any(|l| l.contains("match(es) sent again on the next sync")), "REAL matchd restart: link-up says the matches go again");
    check(d.sync(sid2, &ro2, 5, 8, "", Some(212.0)), "REAL matchd restart: the next sync goes out at once (not after RESYNC_S)");
    std::thread::sleep(Duration::from_millis(500));
    let st = ctl_status(17003, "itest");
    let m = st.get("matches").and_then(|v| v.as_array()).and_then(|a| a.iter().find(|m| m["sid"] == json!("22220001")).cloned());
    check(m.as_ref().is_some_and(|m| m["remaining"].as_f64() == Some(212.0)), &format!("REAL matchd restart: the new matchd holds the match with the time left (212 s): {:?}", m.map(|m| m["remaining"].clone())));
    d.stop_links();
    let pid = child.id();
    let _ = child.kill();
    let _ = child.wait();
    println!("(matchd pid {} stopped)", pid);
}

/// A reported player's match voice, end to end with a REAL matchd: voice A -> B through matchd, a report (voice_keep) while the
/// match runs, the match closes, the matchd sends the file, the daemon stores it with the report code; a second report adds its code;
/// the unreported player's file stays on the match server only until a report after the match asks for it.
fn real_voice(exe: &str) {
    use std::net::UdpSocket;
    let base = std::env::temp_dir().join(format!("ded-voice-{}", std::process::id()));
    let (mdv, dv) = (base.join("matchd"), base.join("daemon"));
    let _ = std::fs::remove_dir_all(&base);
    std::env::set_var("T2R_VOICE_DIR", &dv);
    let mut child = std::process::Command::new(exe)
        .env("T2R_MATCHD_SECRET", "itest")
        .env("T2R_MATCHD_UDP", "17101")
        .env("T2R_MATCHD_CTL", "17103")
        .env("T2R_MATCHD_BIND", "127.0.0.1")
        .env("T2R_MATCHD_VOICE_DIR", &mdv)
        .env("T2R_MATCHD_REC", "0")
        .stdout(std::process::Stdio::null())
        .stderr(std::process::Stdio::null())
        .spawn()
        .expect("start matchd");
    std::thread::sleep(Duration::from_millis(1500));
    let d = Arc::new(Dedicated::new(2, vec![Region::new("loc", "127.0.0.1", 17101, 17103, None)], "itest".into(), sys_clock(), fake_sid));
    d.start_links();
    let r = d.regions[0].clone();
    check(wait_for(10.0, || r.linked() && r.healthy()), "VOICE: link to the real matchd");
    let sid = 0x3333_0001u32;
    let mid = "0a1b2c3d";
    d.assign(sid, &r);
    d.note_mid(sid, mid);
    let mut ro: BTreeMap<i64, (String, i64)> = BTreeMap::new();
    ro.insert(0, ("A".into(), 0));
    ro.insert(1, ("B".into(), 1));
    check(d.sync(sid, &ro, 5, 8, "", None), "VOICE: create (with the daemon match id) sent");
    std::thread::sleep(Duration::from_millis(400));
    let md = "127.0.0.1:17101";
    let sock = || {
        let s = UdpSocket::bind("127.0.0.1:0").unwrap();
        s.set_read_timeout(Some(Duration::from_millis(300))).unwrap();
        s
    };
    let (ag, bg, av, bv) = (sock(), sock(), sock(), sock());
    let sb = sid.to_le_bytes();
    let frame = |t: u8, slot: u8, dst: Option<u8>, pl: &[u8]| {
        let mut v = vec![t];
        v.extend_from_slice(&sb);
        v.push(slot);
        if let Some(d) = dst {
            v.push(d);
        }
        v.extend_from_slice(pl);
        v
    };
    ag.send_to(&frame(0x00, 0, None, &[]), md).unwrap();
    bg.send_to(&frame(0x00, 1, None, &[]), md).unwrap();
    std::thread::sleep(Duration::from_millis(200));
    av.send_to(&frame(0x05, 0, Some(0xFF), &[]), md).unwrap();
    bv.send_to(&frame(0x05, 1, Some(0xFF), &[]), md).unwrap();
    let mut b1 = [0u8; 2048];
    let acked = matches!(av.recv_from(&mut b1), Ok((1, _))) && b1[0] == 0x06 && matches!(bv.recv_from(&mut b1), Ok((1, _))) && b1[0] == 0x06;
    check(acked, "VOICE: both voice sockets bound (0x06)");
    // A talks: 10 packets (2 frames each, IMA ADPCM 16 kHz layout) to B
    for i in 0..10u16 {
        let mut pkt = vec![0x11];
        pkt.extend_from_slice(&(i * 2).to_le_bytes());
        pkt.extend_from_slice(&[2, 0]);
        pkt.extend(std::iter::repeat(i as u8).take(2 * 163));
        av.send_to(&frame(0x05, 0, Some(1), &pkt), md).unwrap();
        std::thread::sleep(Duration::from_millis(5));
    }
    // B says one packet to A
    bv.send_to(&frame(0x05, 1, Some(0), &[0x11, 0, 0, 2, 0, 7, 7, 7]), md).unwrap();
    let mut got = 0;
    while let Ok((n, _)) = bv.recv_from(&mut b1) {
        if n > 7 && b1[0] == 0x05 {
            got += 1;
        }
    }
    check(got == 10, &format!("VOICE: B heard A's 10 packets ({})", got));
    // the report while the match runs
    check(d.voice_keep(mid, 0, "R77") == 1, "VOICE: report -> voice_keep asked the linked match server");
    std::thread::sleep(Duration::from_millis(300));
    check(!dv.join("0a1b2c3d-s0.t2rv").exists(), "VOICE: nothing stored while the match runs");
    d.forget(sid); // the daemon closes the match
    check(wait_for(8.0, || dv.join("0a1b2c3d-s0.json").exists()), "VOICE: the reported player's voice is stored after the match closed");
    let side: Value = serde_json::from_str(&std::fs::read_to_string(dv.join("0a1b2c3d-s0.json")).unwrap_or_default()).unwrap_or(Value::Null);
    check(side["name"] == json!("A") && side["tags"] == json!(["R77"]) && side["region"] == json!("loc"), &format!("VOICE: sidecar name / code / region: {}", side));
    let body = std::fs::read(dv.join("0a1b2c3d-s0.t2rv")).unwrap_or_default();
    let mut recs = 0;
    let mut i = 5;
    while i + 6 <= body.len() {
        let n = u16::from_le_bytes([body[i + 4], body[i + 5]]) as usize;
        recs += 1;
        i += 6 + n;
    }
    check(body.starts_with(b"T2RV") && recs == 10 && i == body.len(), &format!("VOICE: the stored file has A's 10 packets ({} records, {} bytes)", recs, body.len()));
    check(!mdv.join("0a1b2c3d-s0.t2rv").exists(), "VOICE: sent = deleted from the match server");
    // a second report of A in that match: only the code is added
    check(d.voice_keep(mid, 0, "R78") == 0, "VOICE: second report: no new request");
    let side: Value = serde_json::from_str(&std::fs::read_to_string(dv.join("0a1b2c3d-s0.json")).unwrap_or_default()).unwrap_or(Value::Null);
    check(side["tags"] == json!(["R77", "R78"]), &format!("VOICE: second report code added: {}", side["tags"]));
    // B was not reported: the file stays on the match server (until the hold time), nothing on the daemon
    check(mdv.join("0a1b2c3d-s1.t2rv").exists() && !dv.join("0a1b2c3d-s1.t2rv").exists(), "VOICE: unreported B: kept only on the match server, not stored");
    // a report of B after the match: sent from the closed match's file
    check(d.voice_keep(mid, 1, "R79") == 1, "VOICE: report after the match asked");
    check(wait_for(8.0, || dv.join("0a1b2c3d-s1.json").exists()), "VOICE: B's voice stored after a report made after the match");
    let pid = child.id();
    d.stop_links();
    let _ = child.kill();
    let _ = child.wait();
    println!("(voice matchd pid {} stopped)", pid);
    let _ = std::fs::remove_dir_all(&base);
}

/// Match recordings of reported matches, end to end with a REAL matchd: a match is recorded from its first packet, a player report
/// (rec_keep) while it runs, the match closes, the matchd streams the file back in parts, the daemon stores it gzip-compressed with
/// the report code and the roster; a second report adds its code; a report after the match asks the closed match's file; a bug report
/// finds the reporter's recent matches by identity.
fn real_rec(exe: &str) {
    use flate2::read::GzDecoder;
    use std::io::Read;
    use std::net::UdpSocket;
    let base = std::env::temp_dir().join(format!("ded-rec-{}", std::process::id()));
    let (mdv, dv) = (base.join("matchd"), base.join("daemon"));
    let _ = std::fs::remove_dir_all(&base);
    std::env::set_var("T2R_REC_DIR", &dv);
    // (no T2R_MATCHD_REC set: recording is ON by default, in rec next to the voice dir)
    let mut child = std::process::Command::new(exe)
        .env("T2R_MATCHD_SECRET", "itest")
        .env("T2R_MATCHD_UDP", "17201")
        .env("T2R_MATCHD_CTL", "17203")
        .env("T2R_MATCHD_BIND", "127.0.0.1")
        .env("T2R_MATCHD_VOICE_DIR", mdv.join("voice"))
        .stdout(std::process::Stdio::null())
        .stderr(std::process::Stdio::null())
        .spawn()
        .expect("start matchd");
    std::thread::sleep(Duration::from_millis(1500));
    let d = Arc::new(Dedicated::new(2, vec![Region::new("loc", "127.0.0.1", 17201, 17203, None)], "itest".into(), sys_clock(), fake_sid));
    d.start_links();
    let r = d.regions[0].clone();
    check(wait_for(10.0, || r.linked() && r.healthy()), "REC: link to the real matchd");
    let md = "127.0.0.1:17201";
    let sock = || {
        let s = UdpSocket::bind("127.0.0.1:0").unwrap();
        s.set_read_timeout(Some(Duration::from_millis(300))).unwrap();
        s
    };
    let mut ro: BTreeMap<i64, (String, i64)> = BTreeMap::new();
    ro.insert(0, ("Alice".into(), 0));
    ro.insert(1, ("Bob".into(), 1));
    // two matches: the first is reported while it runs, the second after it closed
    let (sid1, mid1) = (0x4444_0001u32, "0a1b2c3d");
    let (sid2, mid2) = (0x4444_0002u32, "1f2e3d4c");
    let mut socks = Vec::new();
    for (sid, mid) in [(sid1, mid1), (sid2, mid2)] {
        d.assign(sid, &r);
        d.note_mid(sid, mid);
        d.note_players(mid, &["tokA".to_string(), "tokB".to_string()]);
        check(d.sync(sid, &ro, 5, 8, "", None), "REC: create (with the daemon match id) sent");
        std::thread::sleep(Duration::from_millis(400));
        let (ag, bg) = (sock(), sock());
        let sb = sid.to_le_bytes();
        let frame = |t: u8, slot: u8, dst: Option<u8>, pl: &[u8]| {
            let mut v = vec![t];
            v.extend_from_slice(&sb);
            v.push(slot);
            if let Some(d) = dst {
                v.push(d);
            }
            v.extend_from_slice(pl);
            v
        };
        ag.send_to(&frame(0x00, 0, None, &[]), md).unwrap();
        bg.send_to(&frame(0x00, 1, None, &[]), md).unwrap();
        std::thread::sleep(Duration::from_millis(200));
        // 400 uplink packets, 200 bytes each (the recording keeps what arrived)
        for i in 0..400u32 {
            let s = (i % 2) as u8;
            let pl: Vec<u8> = (0..200u32).map(|k| ((k * 7 + i) % 251) as u8).collect();
            if s == 0 { &ag } else { &bg }.send_to(&frame(0x02, s, Some(0), &pl), md).unwrap();
            if i % 40 == 0 {
                std::thread::sleep(Duration::from_millis(5));
            }
        }
        socks.push((ag, bg));
    }
    std::thread::sleep(Duration::from_millis(400));
    // the bug-report path: the reporter's recent matches by token
    let toks: std::collections::HashSet<String> = ["tokA".to_string()].into_iter().collect();
    let recent = d.recent_mids(&toks, 3, 3600.0);
    check(recent.len() == 2 && recent.contains(&mid1.to_string()) && recent.contains(&mid2.to_string()), &format!("REC: the reporter's recent matches by identity: {:?}", recent));
    check(d.recent_mids(&["nobody".to_string()].into_iter().collect(), 3, 3600.0).is_empty(), "REC: another identity has none");
    // a player report while match 1 runs
    check(d.rec_keep(mid1, "R77") == 1, "REC: report -> rec_keep asked the linked match server");
    std::thread::sleep(Duration::from_millis(300));
    check(!dv.join(format!("{}.t2rr.gz", mid1)).exists(), "REC: nothing stored while the match runs");
    d.forget(sid1);
    check(wait_for(15.0, || dv.join(format!("{}.json", mid1)).exists()), "REC: the recording is stored after the match closed");
    let side: Value = serde_json::from_str(&std::fs::read_to_string(dv.join(format!("{}.json", mid1))).unwrap_or_default()).unwrap_or(Value::Null);
    check(side["tags"] == json!(["R77"]) && side["region"] == json!("loc") && side["roster"][0]["name"] == json!("Alice"), &format!("REC: sidecar code / region / roster: {}", side));
    let mut raw = Vec::new();
    let gz = std::fs::read(dv.join(format!("{}.t2rr.gz", mid1))).unwrap_or_default();
    let ok = GzDecoder::new(&gz[..]).read_to_end(&mut raw).is_ok();
    // count the UP (kind 2) records
    let (mut up, mut meta, mut end) = (0, 0, 0);
    let mut i = 6;
    while i + 8 <= raw.len() {
        let n = u16::from_le_bytes([raw[i + 2], raw[i + 3]]) as usize;
        match raw[i] {
            1 => meta += 1,
            2 => up += 1,
            5 => end += 1,
            _ => {}
        }
        i += 8 + n;
    }
    check(ok && raw.starts_with(b"T2RR") && up == 400 && meta == 1 && end == 1 && i == raw.len(), &format!("REC: stored file = gzip of the match's own recording ({} B raw, {} UP, meta {}, end {})", raw.len(), up, meta, end));
    check(gz.len() < raw.len(), &format!("REC: compressed ({} -> {} B)", raw.len(), gz.len()));
    check(side["bytes"] == json!(raw.len()), "REC: sidecar raw size matches");
    check(std::fs::read_dir(mdv.join("rec")).map(|rd| rd.flatten().all(|e| !e.file_name().to_string_lossy().starts_with(mid1))).unwrap_or(false), "REC: sent = deleted from the match server");
    // a second report of the same match: only the code is added
    check(d.rec_keep(mid1, "R-ABCD") == 0, "REC: second report: no new request");
    let side: Value = serde_json::from_str(&std::fs::read_to_string(dv.join(format!("{}.json", mid1))).unwrap_or_default()).unwrap_or(Value::Null);
    check(side["tags"] == json!(["R77", "R-ABCD"]), &format!("REC: second report code added: {}", side["tags"]));
    // match 2 was not reported: its file is only on the match server
    d.forget(sid2);
    check(wait_for(8.0, || std::fs::read_dir(mdv.join("rec")).map(|rd| rd.flatten().any(|e| e.file_name().to_string_lossy().starts_with(&format!("{}-", mid2)) && e.file_name().to_string_lossy().ends_with(".t2rr"))).unwrap_or(false)), "REC: unreported match 2: file kept on the match server");
    check(!dv.join(format!("{}.json", mid2)).exists(), "REC: ... and not stored on the daemon");
    // a bug report after the match: found by identity, asked, stored
    std::env::set_var("T2R_REC_KEEP_DAYS", "30");
    for m in d.recent_mids(&toks, 3, 3600.0) {
        d.rec_keep(&m, "R-WXYZ");
    }
    check(wait_for(15.0, || dv.join(format!("{}.json", mid2)).exists()), "REC: a bug report after the match: the closed match's recording stored");
    let side: Value = serde_json::from_str(&std::fs::read_to_string(dv.join(format!("{}.json", mid2))).unwrap_or_default()).unwrap_or(Value::Null);
    check(side["tags"] == json!(["R-WXYZ"]), &format!("REC: bug report code on match 2: {}", side["tags"]));
    // match 1 got the bug code added without a second transfer
    let side1: Value = serde_json::from_str(&std::fs::read_to_string(dv.join(format!("{}.json", mid1))).unwrap_or_default()).unwrap_or(Value::Null);
    check(side1["tags"] == json!(["R77", "R-ABCD", "R-WXYZ"]), &format!("REC: bug code added to the stored match 1: {}", side1["tags"]));
    // off switch
    std::env::set_var("T2R_REC_KEEP", "0");
    check(d.rec_keep("deadbeef", "R1") == 0, "REC: T2R_REC_KEEP=0 asks nothing");
    std::env::remove_var("T2R_REC_KEEP");
    let pid = child.id();
    d.stop_links();
    let _ = child.kill();
    let _ = child.wait();
    println!("(rec matchd pid {} stopped)", pid);
    drop(socks);
    let _ = std::fs::remove_dir_all(&base);
}
