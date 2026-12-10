//! Match recording: everything a client of the match could have been sent, as the hub got it, for the admins who judge a report.
//!
//! On for every match unless T2R_MATCHD_REC=0 (a report filed hours after the match still finds its file). A recording is the INPUT
//! of the hub, not its output: every accepted uplink packet (State with its event block, AnimCmd, GOODBYE) with its slot and arrival
//! time, every event the server authored (send_event: clock, grants, loot, weather, verdict, honours), the daemon's control requests
//! for the match and matchd's own log lines for it. Voice is NOT in it (voicerec.rs keeps that, for reported players only). Per-receiver
//! output (thinning, event block resends) is not stored: a replay derives it again.
//!
//! File: "T2RR" u16 version, then records [u8 kind][u8 slot][u16 len][u32 t_ms][len bytes]. t_ms = ms since the recording began.
//! The first record is META (JSON). Written to <dir>/<sid>-<gen>-<unix>.t2rr.part, renamed to <mid>-<sid>-<unix>.t2rr when the match
//! closes (<sid>-<gen>-<unix>.t2rr without a daemon match id), with a sidecar .json (roster names, map, mode, result).
//!
//! Ring: a finished file nobody asked for is deleted `hold_s` (T2R_MATCHD_REC_HOLD_S, default 6 h, never under 2 h) after its last
//! write, and the oldest go first when the directory is over T2R_MATCHD_REC_DIR_MB (default 4000). One file stops growing at
//! T2R_MATCHD_REC_FILE_MB (default 160): the match goes on, the file stays readable up to there. A write that fails (disk full) ends
//! that file's recording and never touches the match.
//!
//! Kept: the daemon's control op {"op": "rec_keep", "mid", "tag"} (a player report or a bug report). A running match is sent when it
//! closes, a closed one at once: events {"ev": "rec", ... "part", "parts", "data": base64} one part (48 KB) per 100 ms while a daemon
//! link is up, read from the file part by part (nothing is held in memory). The file is deleted from this box when the last part is
//! written. The daemon compresses and stores it (replay-reports/<mid>.t2rr.gz).
//!
//! Directory: T2R_MATCHD_REC_DIR, default "rec" next to the voice directory (T2R_MATCHD_VOICE_DIR's parent).

use crate::json::Json;
use crate::log::Log;
use std::collections::{HashMap, VecDeque};
use std::fs::{self, File};
use std::io::{BufWriter, Read, Write};
use std::path::{Path, PathBuf};
use std::time::{SystemTime, UNIX_EPOCH};

pub const MAGIC: &[u8; 4] = b"T2RR";
pub const VERSION: u16 = 1;
pub const HDR: usize = 8;

/// META: JSON {sid, gen, mid, map, mode, duration, lives, spawns, roster, seed, state_hz, unix, slots, matchd}
pub const K_META: u8 = 1;
/// UP: one uplink game packet (header + body) from relay slot `slot`
pub const K_UP: u8 = 2;
/// SRV: a server-authored event: data = [u8 type][u8 target][payload]
pub const K_SRV: u8 = 3;
/// CTL: a control request for this match after create (roster, join, intstate, end, create again), JSON as received
pub const K_CTL: u8 = 4;
/// END: JSON {why}, the last record
pub const K_END: u8 = 5;
/// LOG: one of matchd's own log lines for this match (text, without the "[sid]" prefix; no addresses: the match log has none)
pub const K_LOG: u8 = 6;

const PART: usize = 48 * 1024; // raw bytes per "rec" event line (base64: 64 KB)
const SEND_GAP_S: f64 = 0.1; // one part per 100 ms: the control link shares the main loop with the game relay
const SWEEP_S: f64 = 60.0;
const MIN_HOLD_S: f64 = 7200.0;

pub fn unix_now() -> u64 {
    SystemTime::now().duration_since(UNIX_EPOCH).map(|d| d.as_secs()).unwrap_or(0)
}

pub fn mid_ok(m: &str) -> bool {
    m.len() == 8 && m.bytes().all(|c| c.is_ascii_digit() || (b'a'..=b'f').contains(&c))
}

// ---------------------------------------------------------------- config

#[derive(Clone, Debug)]
pub struct RecCfg {
    pub on: bool,
    pub dir: PathBuf,
    pub hold_s: f64,
    pub max_total: u64,
    pub max_file: u64,
}

impl RecCfg {
    pub fn off() -> RecCfg {
        RecCfg { on: false, dir: PathBuf::from("rec"), hold_s: 21600.0, max_total: 4000 << 20, max_file: 160 << 20 }
    }

    /// The settings from a variable lookup (testable). ON unless T2R_MATCHD_REC=0.
    pub fn from_lookup(get: &dyn Fn(&str) -> Option<String>) -> RecCfg {
        let val = |k: &str| get(k).map(|v| v.trim().to_string()).filter(|v| !v.is_empty());
        let num = |k: &str, d: f64| val(k).and_then(|v| v.parse::<f64>().ok()).filter(|v| v.is_finite() && *v > 0.0).unwrap_or(d);
        let dir = match val("T2R_MATCHD_REC_DIR") {
            Some(d) => PathBuf::from(d),
            None => {
                // next to the voice directory
                let v = PathBuf::from(val("T2R_MATCHD_VOICE_DIR").unwrap_or_else(|| "voice".into()));
                v.parent().map(|p| p.join("rec")).unwrap_or_else(|| PathBuf::from("rec"))
            }
        };
        RecCfg {
            on: val("T2R_MATCHD_REC").map_or(true, |v| v != "0"),
            dir,
            hold_s: num("T2R_MATCHD_REC_HOLD_S", 21600.0).max(MIN_HOLD_S),
            max_total: (num("T2R_MATCHD_REC_DIR_MB", 4000.0) * 1048576.0) as u64,
            max_file: (num("T2R_MATCHD_REC_FILE_MB", 160.0) * 1048576.0) as u64,
        }
    }

    pub fn from_env() -> RecCfg {
        RecCfg::from_lookup(&|k| std::env::var(k).ok())
    }
}

// ---------------------------------------------------------------- one recording

pub struct Recorder {
    w: Option<BufWriter<File>>,
    pub path: PathBuf,
    t0: f64,
    pub bytes: u64,
    pub max_bytes: u64,
    /// stopped writing: the file cap was reached or a write failed (the match goes on)
    pub failed: bool,
    pub capped: bool,
    last_now: f64,
}

impl Recorder {
    pub fn create(cfg: &RecCfg, sid: u32, gen: i64, now: f64) -> std::io::Result<Recorder> {
        fs::create_dir_all(&cfg.dir)?;
        let path = cfg.dir.join(format!("{:08x}-{:08x}-{}.t2rr.part", sid, gen as u32, unix_now()));
        let f = File::create(&path)?;
        let mut w = BufWriter::with_capacity(64 * 1024, f);
        w.write_all(MAGIC)?;
        w.write_all(&VERSION.to_le_bytes())?;
        Ok(Recorder { w: Some(w), path, t0: now, bytes: 6, max_bytes: cfg.max_file, failed: false, capped: false, last_now: now })
    }

    /// One record. Cheap (a buffered copy); never fails the caller.
    pub fn put(&mut self, kind: u8, slot: u8, now: f64, data: &[u8]) {
        if self.failed || data.len() > u16::MAX as usize {
            return;
        }
        if self.bytes + (HDR + data.len()) as u64 > self.max_bytes {
            self.failed = true; // over the per-file cap: stop here, the file up to now stays readable
            self.capped = true;
            return;
        }
        let Some(w) = self.w.as_mut() else { return };
        self.last_now = self.last_now.max(now);
        let t = ((now - self.t0).max(0.0) * 1000.0) as u32;
        let mut h = [0u8; HDR];
        h[0] = kind;
        h[1] = slot;
        h[2..4].copy_from_slice(&(data.len() as u16).to_le_bytes());
        h[4..8].copy_from_slice(&t.to_le_bytes());
        if w.write_all(&h).and_then(|_| w.write_all(data)).is_err() {
            self.failed = true; // disk full or gone: the match goes on unrecorded
            return;
        }
        self.bytes += (HDR + data.len()) as u64;
    }

    /// Push the buffer to the file (the main loop does this every few seconds, so a crash loses little).
    pub fn flush(&mut self) {
        if let Some(w) = self.w.as_mut() {
            if w.flush().is_err() {
                self.failed = true;
            }
        }
    }

    /// The `now` of the newest record written.
    pub fn last_now(&self) -> f64 {
        self.last_now
    }

    /// Write END, flush, rename .part -> `<stem>.t2rr`. Returns the final path (None: nothing could be written or renamed).
    pub fn finish(&mut self, why: &str, stem: &str) -> Option<PathBuf> {
        let now = self.last_now;
        let why_json = Json::obj(vec![("why", Json::str(why))]).dump();
        self.failed = false; // (the END record may exceed the cap by a few bytes; it is the last one)
        let room = self.max_bytes;
        self.max_bytes = room + 4096;
        self.put(K_END, 0, now, why_json.as_bytes());
        let mut w = self.w.take()?;
        let ok = w.flush().is_ok();
        drop(w);
        let dest = self.path.parent()?.join(format!("{}.t2rr", stem));
        if !ok {
            let _ = fs::remove_file(&self.path);
            return None;
        }
        fs::rename(&self.path, &dest).ok()?;
        Some(dest)
    }
}

impl Drop for Recorder {
    fn drop(&mut self) {
        if let Some(mut w) = self.w.take() {
            let _ = w.flush();
        }
    }
}

// ---------------------------------------------------------------- reading

#[derive(Clone, Debug)]
pub struct Rec {
    pub kind: u8,
    pub slot: u8,
    pub t_ms: u32,
    pub data: Vec<u8>,
}

/// Read a whole recording. A cut tail (a crash mid-write) ends the list without an error.
pub fn read_all(bytes: &[u8]) -> Result<Vec<Rec>, String> {
    if bytes.len() < 6 || &bytes[..4] != MAGIC {
        return Err("not a T2RR recording".into());
    }
    let ver = u16::from_le_bytes([bytes[4], bytes[5]]);
    if ver != VERSION {
        return Err(format!("recording version {} (this build reads {})", ver, VERSION));
    }
    let mut o = 6;
    let mut out = Vec::new();
    while o + HDR <= bytes.len() {
        let kind = bytes[o];
        let slot = bytes[o + 1];
        let len = u16::from_le_bytes([bytes[o + 2], bytes[o + 3]]) as usize;
        let t_ms = u32::from_le_bytes(bytes[o + 4..o + 8].try_into().unwrap());
        if o + HDR + len > bytes.len() {
            break;
        }
        out.push(Rec { kind, slot, t_ms, data: bytes[o + HDR..o + HDR + len].to_vec() });
        o += HDR + len;
    }
    Ok(out)
}

// ---------------------------------------------------------------- the store: ring, keep requests, transfer

struct Open {
    path: PathBuf,
    mid: String,
    gen: i64,
}

struct Xfer {
    path: PathBuf,
    side: PathBuf,
    head: Json,
    tags: Vec<String>,
    total: u64,
    parts: usize,
    part: usize,
    file: Option<File>,
}

pub struct RecStore {
    pub cfg: RecCfg,
    log: Log,
    open: HashMap<u32, Open>,
    /// running matches a keep request was made for: sid -> report tags (sent when the match closes)
    want: HashMap<u32, Vec<String>>,
    sendq: VecDeque<Xfer>,
    next_send: f64,
    next_sweep: f64,
    dir_full: bool,
    pub sent_files: u64,
    pub started: u64,
}

fn b64(d: &[u8]) -> String {
    crate::voicerec::b64(d)
}

pub fn clean_tag(t: &str) -> String {
    t.chars().filter(|c| c.is_ascii_alphanumeric() || *c == '-').take(24).collect()
}

impl RecStore {
    pub fn off() -> RecStore {
        RecStore::new(RecCfg::off(), Log::Null)
    }

    pub fn new(cfg: RecCfg, log: Log) -> RecStore {
        RecStore { cfg, log, open: HashMap::new(), want: HashMap::new(), sendq: VecDeque::new(), next_send: 0.0, next_sweep: 0.0, dir_full: false, sent_files: 0, started: 0 }
    }

    pub fn on(&self) -> bool {
        self.cfg.on
    }

    /// A match was created: its recorder (META written), or None (off, directory full, or the file could not be made: logged, the
    /// match is not affected).
    pub fn begin(&mut self, sid: u32, gen: i64, mid: &str, now: f64, meta: Json) -> Option<Recorder> {
        if !self.cfg.on || self.dir_full {
            return None;
        }
        match Recorder::create(&self.cfg, sid, gen, now) {
            Ok(mut r) => {
                r.put(K_META, 0, now, meta.dump().as_bytes());
                self.log.line(&format!("[{:08x}] recording to {}", sid, r.path.display()));
                self.open.insert(sid, Open { path: r.path.clone(), mid: mid.to_ascii_lowercase(), gen });
                self.started += 1;
                Some(r)
            }
            Err(e) => {
                self.log.line(&format!("[{:08x}] recording off for this match: {}", sid, e));
                None
            }
        }
    }

    /// The daemon match id of a running match's recording ("" when unknown).
    pub fn mid_of(&self, sid: u32) -> String {
        self.open.get(&sid).map(|o| o.mid.clone()).unwrap_or_default()
    }

    /// The daemon's re-sync named the match id after the file was started.
    pub fn note_mid(&mut self, sid: u32, mid: &str) {
        if let Some(o) = self.open.get_mut(&sid) {
            if o.mid.is_empty() && mid_ok(&mid.to_ascii_lowercase()) {
                o.mid = mid.to_ascii_lowercase();
            }
        }
    }

    /// The match closed: finish its recording, write the sidecar, and send it when a keep request waits.
    pub fn on_close(&mut self, sid: u32, rec: Option<Recorder>, why: &str, side: Json) {
        let Some(o) = self.open.remove(&sid) else {
            self.want.remove(&sid);
            return;
        };
        let tags = self.want.remove(&sid).unwrap_or_default();
        let Some(mut r) = rec else { return };
        let stem = match o.mid.as_str() {
            m if mid_ok(m) => format!("{}-{:08x}-{}", m, sid, unix_from(&o.path)),
            _ => format!("{:08x}-{:08x}-{}", sid, o.gen as u32, unix_from(&o.path)),
        };
        if r.capped {
            self.log.line(&format!("[{:08x}] recording reached the file cap ({} MB): the rest of the match is not in it", sid, self.cfg.max_file >> 20));
        } else if r.failed {
            self.log.line(&format!("[{:08x}] recording stopped on a write error", sid));
        }
        let bytes = r.bytes;
        match r.finish(why, &stem) {
            Some(p) => {
                self.log.line(&format!("[{:08x}] recording closed: {} ({} B)", sid, p.display(), bytes));
                let mut side = side;
                if let Json::Obj(v) = &mut side {
                    v.push(("bytes".into(), Json::Int(bytes as i64)));
                }
                let _ = fs::write(p.with_extension("json"), side.dump());
                if !tags.is_empty() {
                    self.queue_send(&p, tags);
                }
            }
            None => self.log.line(&format!("[{:08x}] recording could not be closed", sid)),
        }
    }

    fn busy(&self, p: &Path) -> bool {
        self.open.values().any(|o| o.path == p) || self.sendq.iter().any(|x| x.path == p)
    }

    /// Finished (and stale unfinished) files of a daemon match id / sid on disk, best first (largest).
    pub fn find(&self, mid: &str, sid: Option<u32>) -> Vec<PathBuf> {
        let mut out: Vec<(u64, PathBuf)> = Vec::new();
        let Ok(rd) = fs::read_dir(&self.cfg.dir) else { return Vec::new() };
        let shex = sid.map(|s| format!("{:08x}", s));
        for e in rd.flatten() {
            let n = e.file_name().to_string_lossy().to_string();
            let fin = n.ends_with(".t2rr");
            let part = n.ends_with(".t2rr.part");
            if !fin && !part {
                continue;
            }
            let hit = (mid_ok(mid) && n.starts_with(&format!("{}-", mid))) || shex.as_ref().map_or(false, |h| n.starts_with(&format!("{}-", h)) || n.contains(&format!("-{}-", h)));
            if !hit || self.busy(&e.path()) {
                continue;
            }
            out.push((e.metadata().map(|m| m.len()).unwrap_or(0), e.path()));
        }
        out.sort_by(|a, b| b.0.cmp(&a.0));
        out.into_iter().map(|x| x.1).collect()
    }

    fn side_of(path: &Path) -> Json {
        let sp = path.with_extension("json");
        fs::read_to_string(&sp).ok().and_then(|s| crate::json::parse(&s).ok()).unwrap_or(Json::Obj(Vec::new()))
    }

    /// Queue a finished file for the daemon (tags merged when it is queued already). Returns "sent" or "none".
    fn queue_send(&mut self, path: &Path, tags: Vec<String>) -> &'static str {
        if let Some(x) = self.sendq.iter_mut().find(|x| x.path == path) {
            for t in tags {
                if !x.tags.contains(&t) {
                    x.tags.push(t);
                }
            }
            return "sent";
        }
        let total = fs::metadata(path).map(|m| m.len()).unwrap_or(0);
        if total <= 6 {
            return "none";
        }
        let side = Self::side_of(path);
        let g = |k: &str| side.get(k).cloned().unwrap_or(Json::Null);
        let head = Json::obj(vec![
            ("ev", Json::str("rec")),
            ("mid", g("mid")),
            ("sid", g("sid")),
            ("gen", g("gen")),
            ("map", g("map")),
            ("mode", g("mode")),
            ("duration", g("duration")),
            ("roster", g("roster")),
            ("t0", g("unix")),
            ("bytes", Json::Int(total as i64)),
        ]);
        let parts = (total as usize).div_ceil(PART);
        self.log.line(&format!("rec: keep {} ({:?}) - {} KB in {} part(s) to the daemon", path.file_name().map(|n| n.to_string_lossy().to_string()).unwrap_or_default(), tags, total / 1024, parts));
        self.sendq.push_back(Xfer { path: path.to_path_buf(), side: path.with_extension("json"), head, tags, total, parts, part: 0, file: None });
        self.sent_files += 1;
        "sent"
    }

    /// Control op rec_keep {mid?, sid?, tag}: reply for the daemon.
    pub fn keep(&mut self, req: &Json) -> Json {
        let mid = req.get("mid").map(|v| v.as_string().to_ascii_lowercase()).unwrap_or_default();
        let sid = req.get("sid").and_then(|v| v.as_i64()).map(|v| v as u32);
        let tag = clean_tag(&req.get("tag").map(|v| v.as_string()).unwrap_or_default());
        let reply = |ok: bool, state: &str| {
            Json::obj(vec![
                ("ev", Json::str("rec_keep")),
                ("mid", Json::Str(mid.clone())),
                ("sid", sid.map_or(Json::Null, |s| Json::Int(s as i64))),
                ("tag", Json::Str(tag.clone())),
                ("ok", Json::Bool(ok)),
                ("state", Json::str(state)),
            ])
        };
        if !self.cfg.on {
            return reply(false, "off");
        }
        if !mid_ok(&mid) && sid.is_none() {
            return reply(false, "bad id");
        }
        // a match still running: sent when it closes
        let live = self.open.iter().find(|(s, o)| (mid_ok(&mid) && o.mid == mid) || sid == Some(**s)).map(|(s, _)| *s);
        if let Some(s) = live {
            let w = self.want.entry(s).or_default();
            if !tag.is_empty() && !w.contains(&tag) {
                w.push(tag.clone());
            } else if tag.is_empty() && w.is_empty() {
                w.push("keep".into());
            }
            self.log.line(&format!("[{:08x}] rec: keep ({}) - sent when the match closes", s, tag));
            return reply(true, "recording");
        }
        // a closed match: its file is still here inside the hold time (or already queued for the daemon)
        let tags = if tag.is_empty() { vec!["keep".to_string()] } else { vec![tag.clone()] };
        let queued: Vec<PathBuf> = self.sendq.iter().map(|x| x.path.clone()).collect();
        for q in queued {
            let n = q.file_name().map(|n| n.to_string_lossy().to_string()).unwrap_or_default();
            let hit = (mid_ok(&mid) && n.starts_with(&format!("{}-", mid))) || sid.map_or(false, |s| n.starts_with(&format!("{:08x}-", s)) || n.contains(&format!("-{:08x}-", s)));
            if hit {
                return reply(true, self.queue_send(&q, tags));
            }
        }
        if let Some(p) = self.find(&mid, sid).into_iter().next() {
            let st = self.queue_send(&p, tags);
            return reply(st == "sent", st);
        }
        reply(false, "none")
    }

    /// A daemon (re)linked: the transfer under way starts again from part 0. Parts written while the old link was stalling never reached
    /// the daemon (it found "part N out of order" and dropped the whole recording), and the daemon starts a fresh file on part 0.
    pub fn relink(&mut self) {
        if let Some(x) = self.sendq.front_mut() {
            if x.part > 0 {
                self.log.line(&format!("rec: daemon relinked - {} starts again from part 0 (was at {} of {})", x.path.file_name().map(|n| n.to_string_lossy().to_string()).unwrap_or_default(), x.part, x.parts));
                x.part = 0;
                x.file = None;
            }
        }
    }

    /// Main loop, every tick: sweep the ring now and then, and hand at most one queued part to the daemon link (only while one is up).
    pub fn tick(&mut self, now: f64, linked: bool) -> Option<String> {
        if !self.cfg.on {
            return None;
        }
        if now >= self.next_sweep {
            self.next_sweep = now + SWEEP_S;
            self.sweep();
        }
        if !linked || now < self.next_send || self.sendq.is_empty() {
            return None;
        }
        self.next_send = now + SEND_GAP_S;
        let x = self.sendq.front_mut().unwrap();
        if x.file.is_none() {
            match File::open(&x.path) {
                Ok(f) => x.file = Some(f),
                Err(e) => {
                    self.log.line(&format!("rec: cannot read {}: {} - dropped", x.path.display(), e));
                    self.sendq.pop_front();
                    return None;
                }
            }
        }
        let mut buf = vec![0u8; PART];
        let mut n = 0;
        {
            let f = x.file.as_mut().unwrap();
            while n < PART {
                match f.read(&mut buf[n..]) {
                    Ok(0) => break,
                    Ok(k) => n += k,
                    Err(_) => break,
                }
            }
        }
        if n == 0 {
            // the file ended before its size said (cannot happen for a closed file): finish what was sent
            let x = self.sendq.pop_front().unwrap();
            let _ = fs::remove_file(&x.path);
            let _ = fs::remove_file(&x.side);
            return None;
        }
        buf.truncate(n);
        let last = x.part + 1 >= x.parts || (x.part + 1) as u64 * PART as u64 >= x.total;
        let mut o = match &x.head {
            Json::Obj(v) => v.clone(),
            _ => Vec::new(),
        };
        o.push(("tags".into(), Json::Arr(x.tags.iter().map(|t| Json::Str(t.clone())).collect())));
        o.push(("tag".into(), Json::Str(x.tags.first().cloned().unwrap_or_default())));
        o.push(("part".into(), Json::Int(x.part as i64)));
        o.push(("parts".into(), Json::Int(x.parts as i64)));
        o.push(("data".into(), Json::Str(b64(&buf))));
        let line = Json::Obj(o).dump();
        x.part += 1;
        if last {
            // The file stays until the ring's hold time / size cap takes it: there is no receipt from the daemon, and a link that dies
            // mid-transfer loses parts without an error here. A second rec_keep for the match sends it again.
            let x = self.sendq.pop_front().unwrap();
            drop(x.file);
        }
        Some(line)
    }

    /// The ring: files past the hold time go, then the oldest until the directory is under its cap. Running and queued files stay.
    pub fn sweep(&mut self) {
        let Ok(rd) = fs::read_dir(&self.cfg.dir) else { return };
        let mut files: Vec<(f64, u64, PathBuf)> = Vec::new();
        let (mut total, mut gone) = (0u64, 0u32);
        let now = SystemTime::now();
        for e in rd.flatten() {
            let p = e.path();
            let n = e.file_name().to_string_lossy().to_string();
            if !(n.ends_with(".t2rr") || n.ends_with(".t2rr.part") || n.ends_with(".json")) {
                continue;
            }
            let Ok(md) = e.metadata() else { continue };
            if !md.is_file() {
                continue;
            }
            let base = if n.ends_with(".json") { p.with_extension("t2rr") } else { p.clone() };
            if self.busy(&p) || self.busy(&base) || self.busy(&PathBuf::from(format!("{}.part", base.display()))) {
                total += md.len();
                continue;
            }
            let age = md.modified().ok().and_then(|t| now.duration_since(t).ok()).map(|d| d.as_secs_f64()).unwrap_or(0.0);
            if age > self.cfg.hold_s {
                if fs::remove_file(&p).is_ok() {
                    gone += 1;
                }
                continue;
            }
            total += md.len();
            files.push((age, md.len(), p));
        }
        // over the cap: oldest first
        files.sort_by(|a, b| b.0.partial_cmp(&a.0).unwrap_or(std::cmp::Ordering::Equal));
        for (_, len, p) in files {
            if total <= self.cfg.max_total {
                break;
            }
            if fs::remove_file(&p).is_ok() {
                total = total.saturating_sub(len);
                gone += 1;
            }
        }
        let full = total > self.cfg.max_total;
        if full != self.dir_full {
            self.log.line(&format!("rec: {} MB in {} - {}", total >> 20, self.cfg.dir.display(), if full { "FULL, no new recordings" } else { "room again" }));
        }
        self.dir_full = full;
        if gone > 0 {
            self.log.line(&format!("rec: {} file(s) past the {} s hold or over the size cap deleted", gone, self.cfg.hold_s as i64));
        }
    }

    pub fn pending(&self) -> usize {
        self.sendq.len()
    }

    /// {"ev": "rec_list", "on", "files": [{"file", "bytes"}]}: what is on this box (an admin tool; the daemon does not use it)
    pub fn list(&self) -> Json {
        let mut files = Vec::new();
        if self.cfg.on {
            if let Ok(rd) = fs::read_dir(&self.cfg.dir) {
                for e in rd.flatten() {
                    let n = e.file_name().to_string_lossy().to_string();
                    if n.ends_with(".t2rr") || n.ends_with(".t2rr.part") {
                        let len = e.metadata().map(|m| m.len()).unwrap_or(0);
                        files.push(Json::obj(vec![("file", Json::Str(n)), ("bytes", Json::Int(len as i64))]));
                    }
                }
            }
        }
        Json::obj(vec![("ev", Json::str("rec_list")), ("on", Json::Bool(self.cfg.on)), ("files", Json::Arr(files))])
    }
}

/// The unix second in a `<sid>-<gen>-<unix>.t2rr.part` name.
fn unix_from(p: &Path) -> u64 {
    p.file_name().map(|n| n.to_string_lossy().to_string()).and_then(|n| n.trim_end_matches(".part").trim_end_matches(".t2rr").rsplit('-').next().and_then(|s| s.parse().ok())).unwrap_or_else(unix_now)
}
