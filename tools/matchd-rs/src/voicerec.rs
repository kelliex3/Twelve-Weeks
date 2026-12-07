//! Match voice recorder: the in-match voice chat of a reported player, for the admins who judge the report.
//!
//! What is written: only voice packets matchd FORWARDED to another player of the same match (VOICE 0x05 that reached a receiver's
//! voice socket). Nothing from before or after a match, nothing from the menus or the lobby (lobby voice never comes here), and
//! nothing a player said that no one in the match could hear. One file per (match, player slot) while the match runs.
//!
//! What is kept: nothing, unless the player is reported. Every file is deleted `hold_s` (T2R_MATCHD_VOICE_HOLD_S, default 3600)
//! after its last write, unless the daemon asks to keep it (control op "voice_keep", sent when a player report is filed). A kept
//! file is sent to the daemon over the control link (events "voice", base64 parts, paced) and then deleted from this box.
//!
//! File <dir>/<mid>-s<slot>.t2rv (no daemon match id: <sid>-<gen>-s<slot>):
//!   b"T2RV" [u8 1] then records [u32 ms since the match was created][u16 len][the voice packet as the ext sent it:
//!   [u8 0x10 | codec][u16 seq of the first frame][u8 frames][u8 flags][frames]]   (codec 1 = IMA ADPCM 16 kHz, 2 = 8 kHz; see voice.c)
//! One packet goes to every receiver as its own copy: copies are written once (the seq of the first frame).
//!
//! Control:  daemon -> matchd {"op": "voice_keep", "mid", "slot", "tag"}  ("sid" instead of "mid" also works)
//!           matchd -> daemon {"ev": "voice_keep", "mid", "slot", "tag", "ok", "state": "recording" | "sent" | "none"}
//!                            {"ev": "voice", "mid", "sid", "gen", "slot", "name", "team", "tag", "t0", "bytes", "part", "parts", "data"}
//!                            (data = base64 of the file's records, without the 5-byte header)
//!           (parts = 0: the player said nothing anyone heard in that match)
//!
//! Off: T2R_MATCHD_VOICE=0. Directory: T2R_MATCHD_VOICE_DIR (default ./voice). Per file cap T2R_MATCHD_VOICE_FILE_MB (default 32),
//! whole directory T2R_MATCHD_VOICE_DIR_MB (default 4000): over it no new file is started.

use crate::json::Json;
use crate::log::Log;
use std::collections::{HashMap, VecDeque};
use std::fs::{self, File, OpenOptions};
use std::io::{BufWriter, Write};
use std::path::PathBuf;
use std::time::{SystemTime, UNIX_EPOCH};

pub const MAGIC: &[u8; 5] = b"T2RV\x01";
const PART: usize = 48 * 1024; // raw bytes per "voice" event line (base64: 64 KB)
const SEND_GAP_S: f64 = 0.1; // one part per 100 ms: the control link shares the main loop with the game relay
const FLUSH_S: f64 = 2.0;
const SWEEP_S: f64 = 60.0;
const SEQ_RING: usize = 16;

struct OpenRec {
    w: BufWriter<File>,
    base: PathBuf,
    bytes: u64,
    seqs: [u16; SEQ_RING],
    ns: usize,
    full: bool,
}

struct MatchMeta {
    mid: String,
    gen: i64,
    t0: f64,
    t0_unix: f64,
    names: Vec<(u8, String, i64)>,
}

struct Want {
    sid: u32,
    slot: u8,
    tag: String,
}

pub struct VoiceRec {
    pub on: bool,
    dir: PathBuf,
    hold_s: f64,
    file_max: u64,
    dir_max: u64,
    dir_full: bool,
    log: Log,
    open: HashMap<(u32, u8), OpenRec>,
    meta: HashMap<u32, MatchMeta>,
    want: Vec<Want>,
    /// (event line, files to delete once it is written)
    sendq: VecDeque<(String, Vec<PathBuf>)>,
    next_send: f64,
    next_flush: f64,
    next_sweep: f64,
    pub written: u64,
    pub sent_files: u64,
}

fn unix_now() -> f64 {
    SystemTime::now().duration_since(UNIX_EPOCH).map(|d| d.as_secs_f64()).unwrap_or(0.0)
}

fn mid_ok(m: &str) -> bool {
    m.len() == 8 && m.bytes().all(|c| c.is_ascii_digit() || (b'a'..=b'f').contains(&c))
}

pub fn b64(data: &[u8]) -> String {
    const T: &[u8; 64] = b"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    let mut o = String::with_capacity((data.len() + 2) / 3 * 4);
    for c in data.chunks(3) {
        let n = (c[0] as u32) << 16 | (*c.get(1).unwrap_or(&0) as u32) << 8 | *c.get(2).unwrap_or(&0) as u32;
        o.push(T[(n >> 18) as usize & 63] as char);
        o.push(T[(n >> 12) as usize & 63] as char);
        o.push(if c.len() > 1 { T[(n >> 6) as usize & 63] as char } else { '=' });
        o.push(if c.len() > 2 { T[n as usize & 63] as char } else { '=' });
    }
    o
}

impl VoiceRec {
    /// Recorder that records nothing (tests, and Server::new until main sets the real one).
    pub fn off() -> VoiceRec {
        VoiceRec::new(false, PathBuf::from("voice"), 3600.0, 32 << 20, 4000 << 20, Log::Null)
    }

    pub fn new(on: bool, dir: PathBuf, hold_s: f64, file_max: u64, dir_max: u64, log: Log) -> VoiceRec {
        if on {
            let _ = fs::create_dir_all(&dir);
        }
        VoiceRec {
            on,
            dir,
            hold_s,
            file_max,
            dir_max,
            dir_full: false,
            log,
            open: HashMap::new(),
            meta: HashMap::new(),
            want: Vec::new(),
            sendq: VecDeque::new(),
            next_send: 0.0,
            next_flush: 0.0,
            next_sweep: 0.0,
            written: 0,
            sent_files: 0,
        }
    }

    fn base_of(&self, sid: u32, slot: u8) -> PathBuf {
        let stem = match self.meta.get(&sid) {
            Some(m) if mid_ok(&m.mid) => format!("{}-s{}", m.mid, slot),
            Some(m) => format!("{:08x}-{:08x}-s{}", sid, m.gen as u32, slot),
            None => format!("{:08x}-0-s{}", sid, slot),
        };
        self.dir.join(stem)
    }

    /// A match was created, or the daemon re-synced it (the roster names and the daemon match id ride along).
    pub fn on_create(&mut self, sid: u32, gen: i64, mid: &str, now: f64, names: Vec<(u8, String, i64)>) {
        if !self.on {
            return;
        }
        let mid = mid.to_ascii_lowercase();
        match self.meta.get_mut(&sid) {
            Some(m) if m.gen == gen => {
                if !mid.is_empty() && m.mid.is_empty() && !self.open.keys().any(|k| k.0 == sid) {
                    m.mid = mid;
                }
                m.names = names;
            }
            _ => {
                self.meta.insert(sid, MatchMeta { mid, gen, t0: now, t0_unix: unix_now(), names });
            }
        }
    }

    /// One voice packet matchd forwarded from `src` to another player of match `sid`.
    pub fn on_voice(&mut self, sid: u32, src: u8, pkt: &[u8], now: f64) {
        // pkt[3] = frames: 0 = the end-of-talk marker, no audio (it carries the NEXT talk's seq: written, it would make the first
        // packet of the next sentence look like a copy)
        if !self.on || pkt.len() < 5 || pkt[0] & 0xF0 != 0x10 || pkt[3] == 0 {
            return;
        }
        let seq = u16::from_le_bytes([pkt[1], pkt[2]]);
        let t0 = match self.meta.get(&sid) {
            Some(m) => m.t0,
            None => return,
        };
        if !self.open.contains_key(&(sid, src)) {
            if self.dir_full {
                return;
            }
            let base = self.base_of(sid, src);
            let path = base.with_extension("t2rv");
            let fresh = !path.exists();
            let f = match OpenOptions::new().create(true).append(true).open(&path) {
                Ok(f) => f,
                Err(e) => {
                    self.log.line(&format!("[{:08x}] voice rec: cannot open {}: {}", sid, path.display(), e));
                    self.dir_full = true; // (retried at the next sweep)
                    return;
                }
            };
            let mut w = BufWriter::with_capacity(32 * 1024, f);
            let mut bytes = path.metadata().map(|m| m.len()).unwrap_or(0);
            if fresh {
                let _ = w.write_all(MAGIC);
                bytes += MAGIC.len() as u64;
            }
            self.open.insert((sid, src), OpenRec { w, base, bytes, seqs: [0; SEQ_RING], ns: 0, full: false });
        }
        let file_max = self.file_max;
        let r = self.open.get_mut(&(sid, src)).unwrap();
        if r.full || r.seqs[..r.ns.min(SEQ_RING)].contains(&seq) {
            return;
        }
        r.seqs[r.ns % SEQ_RING] = seq;
        r.ns += 1;
        if r.bytes + 6 + pkt.len() as u64 > file_max {
            r.full = true;
            self.log.line(&format!("[{:08x}] voice rec: slot {} reached the file cap ({} MB) - the rest of the match is not written", sid, src, file_max >> 20));
            return;
        }
        let ms = ((now - t0).max(0.0) * 1000.0) as u32;
        let mut rec = Vec::with_capacity(6 + pkt.len());
        rec.extend_from_slice(&ms.to_le_bytes());
        rec.extend_from_slice(&(pkt.len() as u16).to_le_bytes());
        rec.extend_from_slice(pkt);
        if r.w.write_all(&rec).is_ok() {
            r.bytes += rec.len() as u64;
            self.written += 1;
        }
    }

    fn sidecar(&self, sid: u32, slot: u8, bytes: u64) -> Json {
        let m = self.meta.get(&sid);
        let (name, team) = m
            .and_then(|m| m.names.iter().find(|n| n.0 == slot))
            .map(|n| (n.1.clone(), n.2))
            .unwrap_or_default();
        Json::obj(vec![
            ("mid", Json::Str(m.map(|m| m.mid.clone()).unwrap_or_default())),
            ("sid", Json::Str(format!("{:08x}", sid))),
            ("gen", Json::Int(m.map(|m| m.gen).unwrap_or(0))),
            ("slot", Json::Int(slot as i64)),
            ("name", Json::Str(name)),
            ("team", Json::Int(team)),
            ("t0", Json::Num(m.map(|m| m.t0_unix).unwrap_or(0.0))),
            ("bytes", Json::Int(bytes as i64)),
        ])
    }

    /// The match closed: its files are finished (a sidecar .json next to each); keep requests made while it ran are sent now.
    pub fn on_close(&mut self, sid: u32, names: Vec<(u8, String, i64)>) {
        if !self.on {
            return;
        }
        if let Some(m) = self.meta.get_mut(&sid) {
            if !names.is_empty() {
                m.names = names;
            }
        }
        let slots: Vec<u8> = self.open.keys().filter(|k| k.0 == sid).map(|k| k.1).collect();
        for slot in slots {
            let mut r = self.open.remove(&(sid, slot)).unwrap();
            let _ = r.w.flush();
            let side = self.sidecar(sid, slot, r.bytes);
            let _ = fs::write(r.base.with_extension("json"), side.dump());
        }
        let wants: Vec<Want> = {
            let (mine, rest): (Vec<Want>, Vec<Want>) = std::mem::take(&mut self.want).into_iter().partition(|w| w.sid == sid);
            self.want = rest;
            mine
        };
        for w in wants {
            let base = self.base_of(sid, w.slot);
            let side = self.sidecar(sid, w.slot, 0);
            self.queue_send(sid, base, side, w.slot, &w.tag);
        }
        self.meta.remove(&sid);
    }

    /// Queue the file of (sid, slot) for the daemon; parts = 0 when there is none. The files go once the last part is written.
    fn queue_send(&mut self, sid: u32, base: PathBuf, side: Json, slot: u8, tag: &str) -> &'static str {
        let path = base.with_extension("t2rv");
        let data = fs::read(&path).unwrap_or_default();
        let field = |k: &str| side.get(k).cloned().unwrap_or(Json::Null);
        let body = if data.len() > MAGIC.len() && data.starts_with(MAGIC) { &data[MAGIC.len()..] } else { &[][..] }; // records only (the daemon writes its own header)
        let parts = body.len().div_ceil(PART);
        let head = |part: usize, d: &[u8]| {
            Json::obj(vec![
                ("ev", Json::str("voice")),
                ("mid", field("mid")),
                ("sid", field("sid")),
                ("gen", field("gen")),
                ("slot", Json::Int(slot as i64)),
                ("name", field("name")),
                ("team", field("team")),
                ("tag", Json::str(tag)),
                ("t0", field("t0")),
                ("bytes", Json::Int(body.len() as i64)),
                ("part", Json::Int(part as i64)),
                ("parts", Json::Int(parts as i64)),
                ("data", Json::Str(b64(d))),
            ])
            .dump()
        };
        if parts == 0 {
            self.sendq.push_back((head(0, &[]), vec![path.clone(), base.with_extension("json")]));
            self.log.line(&format!("[{:08x}] voice rec: keep slot {} ({}) - no voice in this match", sid, slot, tag));
            return "none";
        }
        for (i, c) in body.chunks(PART).enumerate() {
            let del = if i + 1 == parts { vec![path.clone(), base.with_extension("json")] } else { Vec::new() };
            self.sendq.push_back((head(i, c), del));
        }
        self.sent_files += 1;
        self.log.line(&format!("[{:08x}] voice rec: keep slot {} ({}) - {} KB in {} part(s) to the daemon", sid, slot, tag, body.len() / 1024, parts));
        "sent"
    }

    /// Control op voice_keep: keep (and send) one player's voice of one match.
    pub fn keep(&mut self, req: &Json) -> Json {
        let mid = req.get("mid").map(|v| v.as_string().to_ascii_lowercase()).unwrap_or_default();
        let slot = req.get("slot").and_then(|v| v.as_i64()).unwrap_or(-1);
        let tag: String = req.get("tag").map(|v| v.as_string()).unwrap_or_default().chars().filter(|c| c.is_ascii_alphanumeric() || *c == '-').take(24).collect();
        let reply = |ok: bool, state: &str| {
            Json::obj(vec![
                ("ev", Json::str("voice_keep")),
                ("mid", Json::Str(mid.clone())),
                ("slot", Json::Int(slot)),
                ("tag", Json::Str(tag.clone())),
                ("ok", Json::Bool(ok)),
                ("state", Json::str(state)),
            ])
        };
        if !self.on {
            return reply(false, "off");
        }
        if !(0..=255).contains(&slot) {
            return reply(false, "bad slot");
        }
        let slot = slot as u8;
        let by_sid = req.get("sid").and_then(|v| v.as_i64()).map(|v| v as u32);
        // a match still running: sent when it closes
        let live = self.meta.iter().find(|(s, m)| (mid_ok(&mid) && m.mid == mid) || by_sid == Some(**s)).map(|(s, _)| *s);
        if let Some(sid) = live {
            if !self.want.iter().any(|w| w.sid == sid && w.slot == slot) {
                self.want.push(Want { sid, slot, tag: tag.clone() });
                self.log.line(&format!("[{:08x}] voice rec: keep slot {} ({}) - sent when the match closes", sid, slot, tag));
            }
            return reply(true, "recording");
        }
        // a closed match: its file is still here inside the hold time
        if mid_ok(&mid) {
            let base = self.dir.join(format!("{}-s{}", mid, slot));
            if base.with_extension("t2rv").exists() || base.with_extension("json").exists() {
                // (the sidecar is written when the match closes; a matchd that stopped mid-match left none: the file alone is sent)
                let side = fs::read_to_string(base.with_extension("json"))
                    .ok()
                    .and_then(|s| crate::json::parse(&s).ok())
                    .unwrap_or_else(|| Json::obj(vec![("mid", Json::Str(mid.clone())), ("slot", Json::Int(slot as i64))]));
                let sid = side.get("sid").and_then(|v| u32::from_str_radix(&v.as_string(), 16).ok()).unwrap_or(0);
                let st = self.queue_send(sid, base, side, slot, &tag);
                return reply(true, st);
            }
        }
        reply(false, "none")
    }

    /// Main loop, every tick: flush the open files now and then, delete files past the hold time, and hand at most one queued
    /// event line to the daemon link (only while one is up: the parts are not parked in the outbox).
    pub fn tick(&mut self, now: f64, linked: bool) -> Option<String> {
        if !self.on {
            return None;
        }
        if now >= self.next_flush {
            self.next_flush = now + FLUSH_S;
            for r in self.open.values_mut() {
                let _ = r.w.flush();
            }
        }
        if now >= self.next_sweep {
            self.next_sweep = now + SWEEP_S;
            self.sweep();
        }
        if linked && now >= self.next_send {
            if let Some((line, del)) = self.sendq.pop_front() {
                self.next_send = now + SEND_GAP_S;
                for p in del {
                    let _ = fs::remove_file(p);
                }
                return Some(line);
            }
        }
        None
    }

    /// Delete every file older than the hold time that no running match writes and no queued send still needs.
    pub fn sweep(&mut self) {
        let Ok(rd) = fs::read_dir(&self.dir) else { return };
        let busy: Vec<PathBuf> = self.open.values().map(|r| r.base.clone()).chain(self.sendq.iter().flat_map(|q| q.1.iter().map(|p| p.with_extension("")))).collect();
        let (mut total, mut gone) = (0u64, 0u32);
        for e in rd.flatten() {
            let p = e.path();
            let ext = p.extension().and_then(|x| x.to_str()).unwrap_or("");
            if ext != "t2rv" && ext != "json" {
                continue;
            }
            let Ok(md) = e.metadata() else { continue };
            let age = md.modified().ok().and_then(|t| SystemTime::now().duration_since(t).ok()).map(|d| d.as_secs_f64()).unwrap_or(0.0);
            if age > self.hold_s && !busy.contains(&p.with_extension("")) {
                if fs::remove_file(&p).is_ok() {
                    gone += 1;
                }
                continue;
            }
            total += md.len();
        }
        let full = total > self.dir_max;
        if full != self.dir_full {
            self.log.line(&format!("voice rec: {} MB in {} - {}", total >> 20, self.dir.display(), if full { "FULL, no new files" } else { "room again" }));
        }
        self.dir_full = full;
        if gone > 0 {
            self.log.line(&format!("voice rec: {} file(s) past the {} s hold deleted (no report)", gone, self.hold_s as i64));
        }
    }

    pub fn pending(&self) -> usize {
        self.sendq.len()
    }
}
