//! Match recording (src/rec.rs): on by default, every accepted uplink packet / server event / control request / log line is written,
//! a kept (reported) match is sent to the daemon in parts that reassemble byte for byte, the ring keeps kept files and drops the rest,
//! and a disk problem never touches the match.

use matchd::json::{self, Json};
use matchd::log::Log;
use matchd::rec::{self, RecCfg, RecStore};
use matchd::rng::Rng;
use matchd::server::Server;
use std::collections::BTreeMap;
use std::net::SocketAddr;
use std::path::PathBuf;

fn tmpdir(tag: &str) -> PathBuf {
    let d = std::env::temp_dir().join(format!("matchd-rec-{}-{}", tag, std::process::id()));
    let _ = std::fs::remove_dir_all(&d);
    d
}

fn unb64(s: &str) -> Vec<u8> {
    let val = |c: u8| match c {
        b'A'..=b'Z' => c - b'A',
        b'a'..=b'z' => c - b'a' + 26,
        b'0'..=b'9' => c - b'0' + 52,
        b'+' => 62,
        _ => 63,
    } as u32;
    let mut o = Vec::new();
    for q in s.as_bytes().chunks(4) {
        let n = val(q[0]) << 18 | val(q[1]) << 12 | if q[2] != b'=' { val(q[2]) << 6 } else { 0 } | if q[3] != b'=' { val(q[3]) } else { 0 };
        o.push((n >> 16) as u8);
        if q[2] != b'=' {
            o.push((n >> 8) as u8);
        }
        if q[3] != b'=' {
            o.push(n as u8);
        }
    }
    o
}

fn cfg(dir: &PathBuf) -> RecCfg {
    RecCfg { on: true, dir: dir.clone(), hold_s: 3600.0, max_total: 100 << 20, max_file: 20 << 20 }
}

struct Rig {
    srv: Server,
    sid: [u8; 4],
    game: Vec<SocketAddr>,
}

impl Rig {
    fn new(c: RecCfg) -> Rig {
        let mut srv = Server::new("k", BTreeMap::new(), Rng::new(1), Log::Null, 30.0);
        srv.rec = RecStore::new(c, Log::Null);
        let r = srv.control(
            &json::parse(r#"{"op": "create", "sid": 9, "gen": 3, "mid": "0a1b2c3d", "roster": {"0": {"name": "A", "team": 0}, "1": {"name": "B", "team": 1}}}"#).unwrap(),
            1.0,
        );
        assert_eq!(r.unwrap().get("ev"), Some(&Json::str("created")));
        let game: Vec<SocketAddr> = (1..=2).map(|i| format!("10.0.0.{}:5000", i).parse().unwrap()).collect();
        let mut r = Rig { srv, sid: 9u32.to_le_bytes(), game };
        for s in 0..2u8 {
            let mut h = vec![0x00];
            h.extend_from_slice(&r.sid);
            h.push(s);
            let a = r.game[s as usize];
            r.srv.datagram(&h, a, 1.0);
        }
        r
    }
    /// an uplink game packet (the recording keeps what arrived, whatever it holds)
    fn up(&mut self, src: u8, fill: u8, n: usize, now: f64) {
        let mut v = vec![0x02];
        v.extend_from_slice(&self.sid);
        v.push(src);
        v.push(0);
        v.extend(std::iter::repeat(fill).take(n));
        let a = self.game[src as usize];
        self.srv.datagram(&v, a, now);
    }
    fn ctl(&mut self, s: &str, now: f64) -> Option<Json> {
        self.srv.control(&json::parse(s).unwrap(), now)
    }
    /// run ticks with the daemon link up and collect the "rec" lines
    fn drain(&mut self, mut now: f64) -> Vec<Json> {
        self.srv.linked = true;
        let mut out = Vec::new();
        for _ in 0..4000 {
            now += 0.05;
            self.srv.tick(now);
            for l in self.srv.emit_q.drain(..) {
                let j = json::parse(&l).unwrap();
                if j.get("ev") == Some(&Json::str("rec")) {
                    out.push(j);
                }
            }
            if self.srv.rec.pending() == 0 && !out.is_empty() {
                break;
            }
        }
        out
    }
}

fn files(dir: &PathBuf, ext: &str) -> Vec<PathBuf> {
    let mut v: Vec<PathBuf> = std::fs::read_dir(dir).map(|rd| rd.flatten().map(|e| e.path()).filter(|p| p.to_string_lossy().ends_with(ext)).collect()).unwrap_or_default();
    v.sort();
    v
}

#[test]
fn recording_is_on_by_default_and_sits_next_to_the_voice_dir() {
    let none = |_: &str| -> Option<String> { None };
    let c = RecCfg::from_lookup(&none);
    assert!(c.on, "on without any setting");
    assert_eq!(c.dir, PathBuf::from("rec"));
    assert!(c.hold_s >= 7200.0);
    let voice = |k: &str| if k == "T2R_MATCHD_VOICE_DIR" { Some("/srv/t2r/voice".to_string()) } else { None };
    assert_eq!(RecCfg::from_lookup(&voice).dir, PathBuf::from("/srv/t2r/rec"));
    let off = |k: &str| if k == "T2R_MATCHD_REC" { Some("0".to_string()) } else { None };
    assert!(!RecCfg::from_lookup(&off).on);
    let short = |k: &str| if k == "T2R_MATCHD_REC_HOLD_S" { Some("60".to_string()) } else { None };
    assert_eq!(RecCfg::from_lookup(&short).hold_s, 7200.0, "the hold never goes under 2 h");
}

#[test]
fn a_match_is_recorded_and_closed_into_a_named_file() {
    let dir = tmpdir("basic");
    let mut r = Rig::new(cfg(&dir));
    assert_eq!(files(&dir, ".t2rr.part").len(), 1, "the file starts with the match");
    for i in 0..20u8 {
        r.up(i % 2, i, 50, 2.0 + i as f64 * 0.033);
    }
    r.ctl(r#"{"op": "roster", "sid": 9, "roster": {"0": {"name": "A", "team": 0}, "1": {"name": "B", "team": 1}}}"#, 3.0);
    r.srv.tick(3.5);
    r.ctl(r#"{"op": "close", "sid": 9}"#, 4.0);
    assert!(files(&dir, ".t2rr.part").is_empty());
    let f = files(&dir, ".t2rr");
    assert_eq!(f.len(), 1);
    let name = f[0].file_name().unwrap().to_string_lossy().to_string();
    assert!(name.starts_with("0a1b2c3d-00000009-"), "{}", name);
    let all = rec::read_all(&std::fs::read(&f[0]).unwrap()).unwrap();
    assert_eq!(all[0].kind, rec::K_META);
    let meta = json::parse(&String::from_utf8(all[0].data.clone()).unwrap()).unwrap();
    assert_eq!(meta.get("mid"), Some(&Json::str("0a1b2c3d")));
    assert_eq!(all.iter().filter(|x| x.kind == rec::K_UP).count(), 20);
    assert!(all.iter().any(|x| x.kind == rec::K_CTL), "the roster request is in it");
    assert!(all.iter().any(|x| x.kind == rec::K_LOG), "the match's log lines are in it");
    assert_eq!(all.last().unwrap().kind, rec::K_END);
    let side = std::fs::read_to_string(f[0].with_extension("json")).unwrap();
    assert!(side.contains("\"A\"") && side.contains("0a1b2c3d"), "{}", side);
    let _ = std::fs::remove_dir_all(&dir);
}

#[test]
fn a_kept_running_match_is_sent_when_it_closes_and_reassembles_byte_for_byte() {
    let dir = tmpdir("keeprun");
    let mut r = Rig::new(cfg(&dir));
    // ~200 KB: several 48 KB parts
    for i in 0..1500u32 {
        r.up((i % 2) as u8, (i % 251) as u8, 100, 2.0 + i as f64 * 0.01);
    }
    let k = r.ctl(r#"{"op": "rec_keep", "mid": "0A1B2C3D", "tag": "R7"}"#, 20.0).unwrap();
    assert_eq!(k.get("state"), Some(&Json::str("recording")));
    // a second report of the same match: tags merge, still one file
    let k2 = r.ctl(r#"{"op": "rec_keep", "mid": "0a1b2c3d", "tag": "R-ABCD"}"#, 21.0).unwrap();
    assert_eq!(k2.get("state"), Some(&Json::str("recording")));
    assert!(r.drain(21.0).is_empty(), "nothing goes before the match closes");
    r.ctl(r#"{"op": "close", "sid": 9}"#, 22.0);
    let f = files(&dir, ".t2rr");
    assert_eq!(f.len(), 1);
    let want = std::fs::read(&f[0]).unwrap();
    assert!(want.len() > 3 * 48 * 1024, "{} bytes", want.len());
    let lines = r.drain(22.0);
    assert!(lines.len() >= 4);
    let n = lines.len() as i64;
    let mut got = Vec::new();
    for (i, l) in lines.iter().enumerate() {
        assert_eq!(l.get("part"), Some(&Json::Int(i as i64)));
        assert_eq!(l.get("parts"), Some(&Json::Int(n)));
        assert_eq!(l.get("mid"), Some(&Json::str("0a1b2c3d")));
        got.extend(unb64(&l.get("data").unwrap().as_string()));
    }
    assert_eq!(got, want, "the daemon gets the file byte for byte");
    let tags = match lines[0].get("tags") {
        Some(Json::Arr(a)) => a.iter().map(|t| t.as_string()).collect::<Vec<_>>(),
        _ => vec![],
    };
    assert_eq!(tags, vec!["R7".to_string(), "R-ABCD".to_string()]);
    assert_eq!(lines[0].get("map"), Some(&Json::Int(0)));
    // sent = still on this box until the ring's hold time (no receipt from the daemon): a second keep sends it again
    assert_eq!(files(&dir, ".t2rr").len(), 1);
    let again = r.ctl(r#"{"op": "rec_keep", "mid": "0a1b2c3d", "tag": "R7"}"#, 400.0).unwrap();
    assert_eq!(again.get("state"), Some(&Json::str("sent")));
    let lines2 = r.drain(400.0);
    let mut got2 = Vec::new();
    for l in &lines2 {
        got2.extend(unb64(&l.get("data").unwrap().as_string()));
    }
    assert_eq!(got2, want);
    let _ = std::fs::remove_dir_all(&dir);
}

#[test]
fn a_relinked_daemon_gets_the_transfer_again_from_part_0() {
    let dir = tmpdir("relink");
    let mut r = Rig::new(cfg(&dir));
    for i in 0..1500u32 {
        r.up((i % 2) as u8, (i % 251) as u8, 100, 2.0 + i as f64 * 0.01);
    }
    r.ctl(r#"{"op": "close", "sid": 9}"#, 20.0);
    let want = std::fs::read(&files(&dir, ".t2rr")[0]).unwrap();
    r.ctl(r#"{"op": "rec_keep", "mid": "0a1b2c3d", "tag": "R187"}"#, 21.0);
    // two parts go out on a link that then dies (the daemon never saw them)
    r.srv.linked = true;
    let mut now = 21.0;
    let mut sent = 0;
    while sent < 2 {
        now += 0.05;
        r.srv.tick(now);
        sent += r.srv.emit_q.drain(..).filter(|l| l.contains("\"ev\":\"rec\"") || l.contains("\"ev\": \"rec\"")).count();
    }
    r.srv.rec.relink();
    let lines = r.drain(now);
    assert_eq!(lines[0].get("part"), Some(&Json::Int(0)), "the new link starts at part 0");
    let mut got = Vec::new();
    for (i, l) in lines.iter().enumerate() {
        assert_eq!(l.get("part"), Some(&Json::Int(i as i64)));
        got.extend(unb64(&l.get("data").unwrap().as_string()));
    }
    assert_eq!(got, want, "byte for byte after the relink");
    let _ = std::fs::remove_dir_all(&dir);
}

#[test]
fn a_closed_match_is_kept_at_once_and_an_unknown_one_is_not() {
    let dir = tmpdir("keepclosed");
    let mut r = Rig::new(cfg(&dir));
    r.up(0, 1, 60, 2.0);
    r.ctl(r#"{"op": "close", "sid": 9}"#, 3.0);
    let none = r.ctl(r#"{"op": "rec_keep", "mid": "deadbeef", "tag": "R1"}"#, 4.0).unwrap();
    assert_eq!(none.get("ok"), Some(&Json::Bool(false)));
    assert_eq!(none.get("state"), Some(&Json::str("none")));
    let k = r.ctl(r#"{"op": "rec_keep", "mid": "0a1b2c3d", "tag": "R8"}"#, 5.0).unwrap();
    assert_eq!(k.get("state"), Some(&Json::str("sent")));
    // a second keep while the transfer waits merges the tag, no second transfer
    let k = r.ctl(r#"{"op": "rec_keep", "mid": "0a1b2c3d", "tag": "R9"}"#, 5.1).unwrap();
    assert_eq!(k.get("state"), Some(&Json::str("sent")));
    let lines = r.drain(5.0);
    assert_eq!(lines.len(), 1);
    let tags = match lines[0].get("tags") {
        Some(Json::Arr(a)) => a.iter().map(|t| t.as_string()).collect::<Vec<_>>(),
        _ => vec![],
    };
    assert_eq!(tags, vec!["R8".to_string(), "R9".to_string()]);
    let body = unb64(&lines[0].get("data").unwrap().as_string());
    let all = rec::read_all(&body).unwrap();
    assert_eq!(all.iter().filter(|x| x.kind == rec::K_UP).count(), 1);
    // by sid too
    let mut r2 = Rig::new(cfg(&dir));
    r2.up(0, 1, 60, 2.0);
    r2.ctl(r#"{"op": "close", "sid": 9}"#, 3.0);
    let k = r2.ctl(r#"{"op": "rec_keep", "sid": 9, "tag": "R2"}"#, 4.0).unwrap();
    assert_eq!(k.get("state"), Some(&Json::str("sent")));
    let _ = std::fs::remove_dir_all(&dir);
}

#[test]
fn the_ring_drops_unreported_files_keeps_kept_ones_and_obeys_the_size_cap() {
    let dir = tmpdir("ring");
    let mut r = Rig::new(cfg(&dir));
    r.up(0, 1, 60, 2.0);
    r.ctl(r#"{"op": "close", "sid": 9}"#, 3.0);
    // a second, unreported match (another mid)
    r.ctl(r#"{"op": "create", "sid": 10, "gen": 4, "mid": "11223344", "roster": {"0": {"name": "C", "team": 0}}}"#, 4.0);
    r.ctl(r#"{"op": "close", "sid": 10}"#, 5.0);
    assert_eq!(files(&dir, ".t2rr").len(), 2);
    r.ctl(r#"{"op": "rec_keep", "mid": "0a1b2c3d", "tag": "R5"}"#, 6.0);
    // a third match still running keeps its .part
    r.ctl(r#"{"op": "create", "sid": 11, "gen": 5, "mid": "55667788", "roster": {"0": {"name": "D", "team": 0}}}"#, 7.0);
    let mut c = cfg(&dir);
    c.hold_s = 0.0;
    std::thread::sleep(std::time::Duration::from_millis(30));
    r.srv.rec.cfg = c;
    r.srv.rec.sweep();
    let left: Vec<String> = std::fs::read_dir(&dir).unwrap().flatten().map(|e| e.file_name().to_string_lossy().to_string()).collect();
    assert!(left.iter().any(|n| n.starts_with("0a1b2c3d-") && n.ends_with(".t2rr")), "the kept (queued) file stays: {:?}", left);
    assert!(!left.iter().any(|n| n.starts_with("11223344-")), "the unreported file goes: {:?}", left);
    assert!(left.iter().any(|n| n.starts_with("0000000b-") && n.ends_with(".part")), "the running match's file stays: {:?}", left);
    // the size cap: oldest first, running files stay
    let dir2 = tmpdir("ring2");
    let mut c2 = cfg(&dir2);
    c2.max_total = 60_000;
    let mut s = RecStore::new(c2.clone(), Log::Null);
    std::fs::create_dir_all(&dir2).unwrap();
    for i in 0..4 {
        std::fs::write(dir2.join(format!("0000000{}-00000001-1.t2rr", i)), vec![0u8; 20_000]).unwrap();
        std::thread::sleep(std::time::Duration::from_millis(15));
    }
    s.sweep();
    let n = files(&dir2, ".t2rr");
    assert_eq!(n.len(), 3, "{:?}", n);
    assert!(!n[0].to_string_lossy().ends_with("00000000-00000001-1.t2rr"), "the oldest was dropped first");
    let _ = std::fs::remove_dir_all(&dir);
    let _ = std::fs::remove_dir_all(&dir2);
}

#[test]
fn a_file_cap_or_a_dead_disk_never_touches_the_match() {
    // per-file cap: the file stops growing, the match goes on
    let dir = tmpdir("cap");
    let mut c = cfg(&dir);
    c.max_file = 4000;
    let mut r = Rig::new(c);
    for i in 0..200u32 {
        r.up((i % 2) as u8, 7, 100, 2.0 + i as f64 * 0.01);
    }
    r.ctl(r#"{"op": "close", "sid": 9}"#, 9.0);
    let f = files(&dir, ".t2rr");
    assert_eq!(f.len(), 1);
    let len = std::fs::metadata(&f[0]).unwrap().len();
    assert!(len <= 4000 + 4096, "{}", len);
    assert!(rec::read_all(&std::fs::read(&f[0]).unwrap()).is_ok());
    // a directory that cannot be made (a file is in the way): the match is created and runs, without a recording
    let base = tmpdir("dead");
    std::fs::write(&base, b"x").unwrap();
    let mut c = cfg(&base.join("sub"));
    c.dir = base.join("sub");
    let mut r = Rig::new(c);
    r.up(0, 1, 50, 2.0);
    assert_eq!(r.srv.matches.len(), 1, "the match exists");
    assert!(r.srv.matches.get(&9).unwrap().rec.is_none());
    r.ctl(r#"{"op": "close", "sid": 9}"#, 3.0);
    assert!(r.srv.matches.is_empty());
    let k = r.ctl(r#"{"op": "rec_keep", "mid": "0a1b2c3d", "tag": "R1"}"#, 4.0).unwrap();
    assert_eq!(k.get("ok"), Some(&Json::Bool(false)));
    let _ = std::fs::remove_file(&base);
    let _ = std::fs::remove_dir_all(&dir);
}

#[test]
fn off_writes_nothing() {
    let dir = tmpdir("off");
    let mut c = cfg(&dir);
    c.on = false;
    let mut r = Rig::new(c);
    r.up(0, 1, 50, 2.0);
    r.ctl(r#"{"op": "close", "sid": 9}"#, 3.0);
    assert!(!dir.exists());
    let k = r.ctl(r#"{"op": "rec_keep", "mid": "0a1b2c3d", "tag": "R1"}"#, 4.0).unwrap();
    assert_eq!(k.get("state"), Some(&Json::str("off")));
}
