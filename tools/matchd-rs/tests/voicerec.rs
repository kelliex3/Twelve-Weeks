//! Match voice recorder (src/voicerec.rs): only voice forwarded inside a match is written, copies once, a reported player's file
//! goes to the daemon in parts, an unreported file is deleted after the hold time.

use matchd::json::{self, Json};
use matchd::log::Log;
use matchd::rng::Rng;
use matchd::server::Server;
use matchd::voicerec::VoiceRec;
use std::collections::BTreeMap;
use std::net::SocketAddr;
use std::path::PathBuf;

fn tmpdir(tag: &str) -> PathBuf {
    let d = std::env::temp_dir().join(format!("matchd-voicerec-{}-{}", tag, std::process::id()));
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

struct Rig {
    srv: Server,
    sid: [u8; 4],
    game: Vec<SocketAddr>,
    voice: Vec<SocketAddr>,
}

impl Rig {
    fn new(dir: &PathBuf, hold: f64) -> Rig {
        let mut srv = Server::new("k", BTreeMap::new(), Rng::new(1), Log::Null, 30.0);
        srv.voice = VoiceRec::new(true, dir.clone(), hold, 1 << 20, 100 << 20, Log::Null);
        srv.control(
            &json::parse(r#"{"op": "create", "sid": 9, "gen": 3, "mid": "0a1b2c3d", "roster": {"0": {"name": "A", "team": 0}, "1": {"name": "B", "team": 1}, "2": {"name": "C", "team": 1}}}"#).unwrap(),
            1.0,
        );
        let game: Vec<SocketAddr> = (1..=3).map(|i| format!("10.0.0.{}:5000", i).parse().unwrap()).collect();
        let voice: Vec<SocketAddr> = (1..=3).map(|i| format!("10.0.0.{}:6000", i).parse().unwrap()).collect();
        let mut r = Rig { srv, sid: 9u32.to_le_bytes(), game, voice };
        for s in 0..3u8 {
            let mut h = vec![0x00];
            h.extend_from_slice(&r.sid);
            h.push(s);
            let a = r.game[s as usize];
            r.srv.datagram(&h, a, 1.0);
        }
        r
    }
    fn vpkt(&self, src: u8, dst: u8, seq: u16, fill: u8) -> Vec<u8> {
        let mut v = vec![0x05];
        v.extend_from_slice(&self.sid);
        v.push(src);
        v.push(dst);
        v.extend_from_slice(&[0x11]);
        v.extend_from_slice(&seq.to_le_bytes());
        v.extend_from_slice(&[2, 0]);
        v.extend(std::iter::repeat(fill).take(40));
        v
    }
    fn bind(&mut self, s: u8, now: f64) {
        let mut v = vec![0x05];
        v.extend_from_slice(&self.sid);
        v.push(s);
        v.push(0xFF);
        let a = self.voice[s as usize];
        self.srv.datagram(&v, a, now);
    }
    fn send(&mut self, src: u8, dst: u8, seq: u16, fill: u8, now: f64) {
        let p = self.vpkt(src, dst, seq, fill);
        let a = self.voice[src as usize];
        self.srv.datagram(&p, a, now);
    }
    /// run ticks while the daemon link is up and collect the "voice" lines
    fn drain(&mut self, mut now: f64) -> Vec<Json> {
        self.srv.linked = true;
        let mut out = Vec::new();
        for _ in 0..2000 {
            now += 0.05;
            self.srv.tick(now);
            for l in self.srv.emit_q.drain(..) {
                let j = json::parse(&l).unwrap();
                if j.get("ev") == Some(&Json::str("voice")) {
                    out.push(j);
                }
            }
            if self.srv.voice.pending() == 0 && !out.is_empty() {
                break;
            }
        }
        out
    }
}

/// records of a "voice" event body (the file without its header): (ms, packet)
fn records(body: &[u8]) -> Vec<(u32, Vec<u8>)> {
    let mut v = Vec::new();
    let mut i = 0;
    while i + 6 <= body.len() {
        let ms = u32::from_le_bytes(body[i..i + 4].try_into().unwrap());
        let n = u16::from_le_bytes([body[i + 4], body[i + 5]]) as usize;
        v.push((ms, body[i + 6..i + 6 + n].to_vec()));
        i += 6 + n;
    }
    v
}

#[test]
fn reported_voice_is_sent_once_and_only_heard_voice_is_written() {
    let dir = tmpdir("keep");
    let mut r = Rig::new(&dir, 3600.0);
    r.bind(0, 1.1);
    r.bind(1, 1.1);
    // C (slot 2) never binds a voice socket: voice sent TO it reaches nobody
    // A talks to B and C: the copy for C is not forwarded, the copy for B is; both copies carry seq 0 -> written once
    r.send(0, 1, 0, 0xAA, 2.0);
    r.send(0, 2, 0, 0xAA, 2.0);
    r.send(0, 1, 2, 0xAB, 2.04);
    r.send(0, 1, 2, 0xAB, 2.04); // a duplicate copy
    // B talks only to C, who has no voice socket: nobody heard it, so nothing is written for B
    r.send(1, 2, 0, 0xBB, 2.1);
    // keep A while the match runs: sent when it closes
    let k = r.srv.control(&json::parse(r#"{"op": "voice_keep", "mid": "0A1B2C3D", "slot": 0, "tag": "R7"}"#).unwrap(), 3.0).unwrap();
    assert_eq!(k.get("state"), Some(&Json::str("recording")));
    assert_eq!(k.get("ok"), Some(&Json::Bool(true)));
    assert!(r.drain(3.0).is_empty(), "nothing goes before the match closes");
    r.srv.control(&json::parse(r#"{"op": "close", "sid": 9}"#).unwrap(), 4.0);
    let lines = r.drain(4.0);
    assert_eq!(lines.len(), 1, "one part");
    let l = &lines[0];
    assert_eq!(l.get("mid"), Some(&Json::str("0a1b2c3d")));
    assert_eq!(l.get("slot"), Some(&Json::Int(0)));
    assert_eq!(l.get("name"), Some(&Json::str("A")));
    assert_eq!(l.get("tag"), Some(&Json::str("R7")));
    assert_eq!(l.get("parts"), Some(&Json::Int(1)));
    let body = unb64(&l.get("data").unwrap().as_string());
    assert_ne!(&body[..4], b"T2RV", "records only, no header");
    let recs = records(&body);
    assert_eq!(recs.len(), 2, "copies written once: {:?}", recs.iter().map(|r| r.0).collect::<Vec<_>>());
    assert_eq!(recs[0].0, 1000, "ms since the match was created");
    assert_eq!(recs[0].1[0], 0x11);
    assert_eq!(recs[1].1[5], 0xAB);
    // sent = gone from this box; B's file never existed (nobody heard B)
    assert!(!dir.join("0a1b2c3d-s0.t2rv").exists() && !dir.join("0a1b2c3d-s0.json").exists());
    assert!(!dir.join("0a1b2c3d-s1.t2rv").exists());
    let _ = std::fs::remove_dir_all(&dir);
}

#[test]
fn keep_after_close_and_unreported_files_expire() {
    let dir = tmpdir("hold");
    let mut r = Rig::new(&dir, 3600.0);
    r.bind(0, 1.1);
    r.bind(1, 1.1);
    r.send(0, 1, 0, 1, 2.0);
    r.send(1, 0, 0, 2, 2.0);
    r.srv.control(&json::parse(r#"{"op": "close", "sid": 9}"#).unwrap(), 3.0);
    assert!(dir.join("0a1b2c3d-s0.t2rv").exists() && dir.join("0a1b2c3d-s0.json").exists());
    // a report after the match: the closed match's file is sent
    let k = r.srv.control(&json::parse(r#"{"op": "voice_keep", "mid": "0a1b2c3d", "slot": 1, "tag": "R8"}"#).unwrap(), 5.0).unwrap();
    assert_eq!(k.get("state"), Some(&Json::str("sent")));
    let lines = r.drain(5.0);
    assert_eq!(lines.len(), 1);
    assert_eq!(lines[0].get("name"), Some(&Json::str("B")));
    assert_eq!(records(&unb64(&lines[0].get("data").unwrap().as_string())).len(), 1);
    // a slot that said nothing heard: parts 0
    let k = r.srv.control(&json::parse(r#"{"op": "voice_keep", "mid": "0a1b2c3d", "slot": 2, "tag": "R9"}"#).unwrap(), 6.0).unwrap();
    assert_eq!(k.get("state"), Some(&Json::str("none")));
    // the unreported file of A goes once the hold time is over (hold 0 here)
    let mut v = VoiceRec::new(true, dir.clone(), 0.0, 1 << 20, 100 << 20, Log::Null);
    std::thread::sleep(std::time::Duration::from_millis(20));
    v.sweep();
    assert!(!dir.join("0a1b2c3d-s0.t2rv").exists() && !dir.join("0a1b2c3d-s0.json").exists(), "unreported voice deleted");
    let _ = std::fs::remove_dir_all(&dir);
}

#[test]
fn off_writes_nothing() {
    let dir = tmpdir("off");
    let mut r = Rig::new(&dir, 3600.0);
    r.srv.voice = VoiceRec::new(false, dir.clone(), 3600.0, 1 << 20, 100 << 20, Log::Null);
    r.bind(0, 1.1);
    r.bind(1, 1.1);
    r.send(0, 1, 0, 1, 2.0);
    r.srv.control(&json::parse(r#"{"op": "close", "sid": 9}"#).unwrap(), 3.0);
    assert!(!dir.exists() || std::fs::read_dir(&dir).unwrap().next().is_none());
}
