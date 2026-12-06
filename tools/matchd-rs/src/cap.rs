//! Client capture (.t2rr version 2): a match recorded on a PLAYER's PC by the ext (replay.c), not by the hub.
//!
//! The ext sees only its own link: every game packet the hub sent to this client (downlink) and every one this client sent (uplink),
//! with the arrival / send time. import.rs turns that into a hub recording (version 1, rec.rs) that replay.rs plays.
//!
//! File:
//!   "T2RR" u16 version = 2, u8 kept (1 = the player kept it: never rotated out), u8 algo, u32 head_len, head (UTF-8 text)
//!   then blocks until the end: [u32 raw_len][u32 stored_len][stored bytes]; stored_len == raw_len = stored as is, else compressed
//!   with `algo` (4 = XPRESS_HUFF of the Windows Compression API, cabinet.dll, buffer mode).
//! The blocks joined are records in the rec.rs layout: [u8 kind][u8 slot][u16 len][u32 t_ms][len bytes].
//! Kinds: K_META (JSON from the ext), K_DOWN / K_MYUP (one game packet: 12-byte header + body), K_LOG, K_END.
//! The head is "key=value" lines the menu reads without unpacking anything (replay_local.h rpl_info_t): v, mlid, clan_day, map,
//! map_idx, mode, result, len_s, unix, sid, slot, proto and one "p=slot|team|me|name" line per player (team 0 WLF, 1 SERAPHITES as
//! the recording player saw them).

use crate::rec::{Rec, HDR, MAGIC};

pub const VERSION: u16 = 2;
pub const ALGO_STORED: u8 = 0;
pub const ALGO_XPRESS_HUFF: u8 = 4;
/// a game packet the hub sent to this client
pub const K_DOWN: u8 = 7;
/// a game packet this client sent to the hub
pub const K_MYUP: u8 = 8;

/// offset of the kept byte (the ext rewrites it in place)
pub const KEPT_OFF: usize = 6;
pub const HEAD_OFF: usize = 12;

pub struct Capture {
    pub kept: bool,
    pub algo: u8,
    pub head: Vec<(String, String)>,
    pub recs: Vec<Rec>,
}

impl Capture {
    pub fn get(&self, k: &str) -> Option<&str> {
        self.head.iter().find(|(a, _)| a == k).map(|(_, v)| v.as_str())
    }
    pub fn int(&self, k: &str, d: i64) -> i64 {
        self.get(k).and_then(|v| v.trim().parse::<i64>().ok()).unwrap_or(d)
    }
}

pub fn version_of(bytes: &[u8]) -> Option<u16> {
    if bytes.len() < 6 || &bytes[..4] != MAGIC {
        return None;
    }
    Some(u16::from_le_bytes([bytes[4], bytes[5]]))
}

pub fn parse_head(text: &str) -> Vec<(String, String)> {
    text.lines()
        .filter_map(|l| {
            let l = l.trim_end_matches('\r');
            let i = l.find('=')?;
            Some((l[..i].trim().to_string(), l[i + 1..].to_string()))
        })
        .collect()
}

/// Head only (no unpacking).
pub fn read_head(bytes: &[u8]) -> Result<(bool, u8, Vec<(String, String)>, usize), String> {
    if version_of(bytes) != Some(VERSION) {
        return Err("not a client capture (T2RR version 2)".into());
    }
    if bytes.len() < HEAD_OFF {
        return Err("capture cut short".into());
    }
    let kept = bytes[KEPT_OFF] != 0;
    let algo = bytes[7];
    let hl = u32::from_le_bytes(bytes[8..12].try_into().unwrap()) as usize;
    if HEAD_OFF + hl > bytes.len() {
        return Err("capture head cut short".into());
    }
    let head = parse_head(&String::from_utf8_lossy(&bytes[HEAD_OFF..HEAD_OFF + hl]));
    Ok((kept, algo, head, HEAD_OFF + hl))
}

/// The whole capture, unpacked. A cut tail ends the records without an error (as rec::read_all).
pub fn read(bytes: &[u8]) -> Result<Capture, String> {
    let (kept, algo, head, mut o) = read_head(bytes)?;
    let mut raw: Vec<u8> = Vec::new();
    while o + 8 <= bytes.len() {
        let rl = u32::from_le_bytes(bytes[o..o + 4].try_into().unwrap()) as usize;
        let sl = u32::from_le_bytes(bytes[o + 4..o + 8].try_into().unwrap()) as usize;
        o += 8;
        if o + sl > bytes.len() || rl > 256 << 20 {
            break;
        }
        let blk = &bytes[o..o + sl];
        o += sl;
        if sl == rl {
            raw.extend_from_slice(blk);
        } else {
            match unpack(algo, blk, rl) {
                Ok(v) => raw.extend_from_slice(&v),
                Err(e) => {
                    if raw.is_empty() {
                        return Err(e);
                    }
                    break;
                }
            }
        }
    }
    let mut recs = Vec::new();
    let mut p = 0;
    while p + HDR <= raw.len() {
        let len = u16::from_le_bytes([raw[p + 2], raw[p + 3]]) as usize;
        if p + HDR + len > raw.len() {
            break;
        }
        recs.push(Rec { kind: raw[p], slot: raw[p + 1], t_ms: u32::from_le_bytes(raw[p + 4..p + 8].try_into().unwrap()), data: raw[p + HDR..p + HDR + len].to_vec() });
        p += HDR + len;
    }
    Ok(Capture { kept, algo, head, recs })
}

/// Build a capture file (tests, `matchd-replay mkcap`). `raw` = the records; cut into 4 MB blocks, packed when `algo` is not stored.
pub fn write(head: &str, raw: &[u8], algo: u8, kept: bool) -> Result<Vec<u8>, String> {
    let mut out = Vec::with_capacity(raw.len() / 2 + 64);
    out.extend_from_slice(MAGIC);
    out.extend_from_slice(&VERSION.to_le_bytes());
    out.push(kept as u8);
    out.push(algo);
    out.extend_from_slice(&(head.len() as u32).to_le_bytes());
    out.extend_from_slice(head.as_bytes());
    for chunk in raw.chunks(4 << 20) {
        let packed = if algo == ALGO_STORED { None } else { Some(pack(algo, chunk)?) };
        match packed {
            Some(p) if p.len() < chunk.len() => {
                out.extend_from_slice(&(chunk.len() as u32).to_le_bytes());
                out.extend_from_slice(&(p.len() as u32).to_le_bytes());
                out.extend_from_slice(&p);
            }
            _ => {
                out.extend_from_slice(&(chunk.len() as u32).to_le_bytes());
                out.extend_from_slice(&(chunk.len() as u32).to_le_bytes());
                out.extend_from_slice(chunk);
            }
        }
    }
    Ok(out)
}

pub fn rec_bytes(r: &Rec) -> Vec<u8> {
    let mut v = Vec::with_capacity(HDR + r.data.len());
    v.push(r.kind);
    v.push(r.slot);
    v.extend_from_slice(&(r.data.len() as u16).to_le_bytes());
    v.extend_from_slice(&r.t_ms.to_le_bytes());
    v.extend_from_slice(&r.data);
    v
}

#[cfg(windows)]
mod wincomp {
    use std::ffi::c_void;
    #[link(name = "kernel32")]
    extern "system" {
        fn LoadLibraryA(name: *const u8) -> *mut c_void;
        fn GetProcAddress(h: *mut c_void, name: *const u8) -> *mut c_void;
    }
    type Create = unsafe extern "system" fn(u32, *const c_void, *mut isize) -> i32;
    type Run = unsafe extern "system" fn(isize, *const u8, usize, *mut u8, usize, *mut usize) -> i32;
    type Close = unsafe extern "system" fn(isize) -> i32;

    fn procs(c: &[u8], r: &[u8], cl: &[u8]) -> Option<(Create, Run, Close)> {
        unsafe {
            let h = LoadLibraryA(b"cabinet.dll\0".as_ptr());
            if h.is_null() {
                return None;
            }
            let a = GetProcAddress(h, c.as_ptr());
            let b = GetProcAddress(h, r.as_ptr());
            let d = GetProcAddress(h, cl.as_ptr());
            if a.is_null() || b.is_null() || d.is_null() {
                return None;
            }
            Some((std::mem::transmute::<*mut c_void, Create>(a), std::mem::transmute::<*mut c_void, Run>(b), std::mem::transmute::<*mut c_void, Close>(d)))
        }
    }

    pub fn unpack(algo: u8, src: &[u8], raw_len: usize) -> Result<Vec<u8>, String> {
        let (create, run, close) = procs(b"CreateDecompressor\0", b"Decompress\0", b"CloseDecompressor\0").ok_or("cabinet.dll: no Decompressor API")?;
        let mut h: isize = 0;
        unsafe {
            if create(algo as u32, std::ptr::null(), &mut h) == 0 {
                return Err(format!("CreateDecompressor({}) failed", algo));
            }
            let mut out = vec![0u8; raw_len];
            let mut got: usize = 0;
            let ok = run(h, src.as_ptr(), src.len(), out.as_mut_ptr(), out.len(), &mut got);
            close(h);
            if ok == 0 || got != raw_len {
                return Err("Decompress failed".into());
            }
            Ok(out)
        }
    }

    pub fn pack(algo: u8, src: &[u8]) -> Result<Vec<u8>, String> {
        let (create, run, close) = procs(b"CreateCompressor\0", b"Compress\0", b"CloseCompressor\0").ok_or("cabinet.dll: no Compressor API")?;
        let mut h: isize = 0;
        unsafe {
            if create(algo as u32, std::ptr::null(), &mut h) == 0 {
                return Err(format!("CreateCompressor({}) failed", algo));
            }
            let mut out = vec![0u8; src.len() + src.len() / 8 + 4096];
            let mut got: usize = 0;
            let ok = run(h, src.as_ptr(), src.len(), out.as_mut_ptr(), out.len(), &mut got);
            close(h);
            if ok == 0 {
                return Err("Compress failed".into());
            }
            out.truncate(got);
            Ok(out)
        }
    }
}

#[cfg(windows)]
fn unpack(algo: u8, src: &[u8], raw_len: usize) -> Result<Vec<u8>, String> {
    wincomp::unpack(algo, src, raw_len)
}
#[cfg(windows)]
fn pack(algo: u8, src: &[u8]) -> Result<Vec<u8>, String> {
    wincomp::pack(algo, src)
}
#[cfg(not(windows))]
fn unpack(algo: u8, _src: &[u8], _raw_len: usize) -> Result<Vec<u8>, String> {
    Err(format!("capture block packed with algo {} (Windows Compression API): unpack it on Windows", algo))
}
#[cfg(not(windows))]
fn pack(_algo: u8, _src: &[u8]) -> Result<Vec<u8>, String> {
    Err("packing needs the Windows Compression API".into())
}
