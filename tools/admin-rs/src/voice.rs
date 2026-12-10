//! Reported players' match voice. When a player report is filed, the daemon keeps the reported player's voice of that match:
//! <daemon dir>/voice-reports/<mid>-s<slot>.t2rv + .json (daemon ded_client.rs voice_part; recorded by matchd voicerec.rs, which
//! writes only voice other players of the match heard, and nothing at all of players nobody reported).
//!
//! This finds the file of one report (its code is in the sidecar's "tags"), turns it into a 16 kHz mono WAV for the report page
//! (long silences cut to 0.6 s) and lists when each stretch of talk was said in the match.
//!
//! .t2rv: b"T2RV" [u8 1] then records [u32 ms since the match was created][u16 len][voice packet]; a voice packet is
//! [u8 0x10 | codec][u16 seq][u8 frames][u8 flags][frames], every frame IMA ADPCM [i16 predictor][u8 step index][nibbles, low first]:
//! codec 1 = 320 samples at 16 kHz (163 B), codec 2 = 160 samples at 8 kHz (83 B). Same codec as tools/ext/voice.c.

use serde_json::{json, Value};
use std::path::{Path, PathBuf};

const RATE: u32 = 16000;
const GAP_MS: u32 = 600; // a pause longer than this starts a new stretch; the WAV keeps 0.6 s of silence between stretches

const STEP: [i32; 89] = [
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230,
    253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327,
    3660, 4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623, 27086, 29794,
    32767,
];
const IDX: [i32; 16] = [-1, -1, -1, -1, 2, 4, 6, 8, -1, -1, -1, -1, 2, 4, 6, 8];

/// One IMA ADPCM frame -> n samples.
fn dec_frame(f: &[u8], n: usize, out: &mut Vec<i16>) {
    let mut pred = i16::from_le_bytes([f[0], f[1]]) as i32;
    let mut idx = (f[2] as i32).min(88);
    for i in 0..n {
        let code = (f[3 + i / 2] >> if i & 1 == 1 { 4 } else { 0 }) as i32 & 15;
        let st = STEP[idx as usize];
        let mut diff = st >> 3;
        if code & 4 != 0 {
            diff += st;
        }
        if code & 2 != 0 {
            diff += st >> 1;
        }
        if code & 1 != 0 {
            diff += st >> 2;
        }
        pred = (if code & 8 != 0 { pred - diff } else { pred + diff }).clamp(-32768, 32767);
        idx = (idx + IDX[code as usize]).clamp(0, 88);
        out.push(pred as i16);
    }
}

/// One stretch of talk: when in the match (s), where in the WAV (s), how long (s).
#[derive(Debug, Clone, PartialEq)]
pub struct Stretch {
    pub t: f64,
    pub at: f64,
    pub len: f64,
}

/// .t2rv bytes -> 16 kHz samples (stretches back to back, 0.6 s apart) and the stretch list.
pub fn decode(file: &[u8]) -> (Vec<i16>, Vec<Stretch>) {
    let mut pcm: Vec<i16> = Vec::new();
    let mut st: Vec<Stretch> = Vec::new();
    if file.len() < 5 || &file[..4] != b"T2RV" {
        return (pcm, st);
    }
    let mut i = 5;
    let mut cur: Option<(u32, u32)> = None; // (stretch start ms, audio ms in it)
    let mut tmp: Vec<i16> = Vec::with_capacity(640);
    while i + 6 <= file.len() {
        let ms = u32::from_le_bytes([file[i], file[i + 1], file[i + 2], file[i + 3]]);
        let n = u16::from_le_bytes([file[i + 4], file[i + 5]]) as usize;
        let Some(p) = file.get(i + 6..i + 6 + n) else { break };
        i += 6 + n;
        if p.len() < 5 || p[0] & 0xF0 != 0x10 {
            continue;
        }
        let (fb, ns, up) = match p[0] & 15 {
            1 => (163usize, 320usize, false),
            2 => (83, 160, true),
            _ => continue,
        };
        let nf = p[3] as usize;
        if nf == 0 || nf > 4 || p.len() < 5 + nf * fb {
            continue;
        }
        tmp.clear();
        for k in 0..nf {
            dec_frame(&p[5 + k * fb..5 + (k + 1) * fb], ns, &mut tmp);
        }
        let dur = nf as u32 * 20;
        let new = match cur {
            Some((s, a)) => ms > s + a + GAP_MS,
            None => true,
        };
        if new {
            if !pcm.is_empty() {
                pcm.extend(std::iter::repeat(0i16).take((RATE * GAP_MS / 1000) as usize));
            }
            st.push(Stretch { t: ms as f64 / 1000.0, at: pcm.len() as f64 / RATE as f64, len: 0.0 });
            cur = Some((ms, 0));
        }
        if up {
            for s in &tmp {
                pcm.push(*s);
                pcm.push(*s);
            }
        } else {
            pcm.extend_from_slice(&tmp);
        }
        if let Some(c) = cur.as_mut() {
            c.1 += dur;
        }
        if let Some(l) = st.last_mut() {
            l.len += dur as f64 / 1000.0;
        }
    }
    (pcm, st)
}

pub fn wav(pcm: &[i16]) -> Vec<u8> {
    let data = (pcm.len() * 2) as u32;
    let mut w = Vec::with_capacity(44 + data as usize);
    w.extend_from_slice(b"RIFF");
    w.extend_from_slice(&(36 + data).to_le_bytes());
    w.extend_from_slice(b"WAVEfmt ");
    w.extend_from_slice(&16u32.to_le_bytes());
    w.extend_from_slice(&1u16.to_le_bytes()); // PCM
    w.extend_from_slice(&1u16.to_le_bytes()); // mono
    w.extend_from_slice(&RATE.to_le_bytes());
    w.extend_from_slice(&(RATE * 2).to_le_bytes());
    w.extend_from_slice(&2u16.to_le_bytes());
    w.extend_from_slice(&16u16.to_le_bytes());
    w.extend_from_slice(b"data");
    w.extend_from_slice(&data.to_le_bytes());
    for s in pcm {
        w.extend_from_slice(&s.to_le_bytes());
    }
    w
}

/// The voice directory: T2R_VOICE_DIR, else voice-reports in the daemon's directory (next to t2r.db).
pub fn dir(dbdir: &Path) -> PathBuf {
    match std::env::var("T2R_VOICE_DIR") {
        Ok(d) if !d.is_empty() => PathBuf::from(d),
        _ => dbdir.join("voice-reports"),
    }
}

/// The stored voice of report `code` (match `mid`): (path without extension, sidecar).
pub fn find(dir: &Path, code: &str, mid: &str) -> Option<(PathBuf, Value)> {
    if mid.len() != 8 || !mid.bytes().all(|c| c.is_ascii_hexdigit()) || code.is_empty() {
        return None;
    }
    let rd = std::fs::read_dir(dir).ok()?;
    for e in rd.flatten() {
        let name = e.file_name().to_string_lossy().to_string();
        if !name.starts_with(&format!("{}-s", mid)) || !name.ends_with(".json") {
            continue;
        }
        let Ok(txt) = std::fs::read_to_string(e.path()) else { continue };
        let Ok(v) = serde_json::from_str::<Value>(&txt) else { continue };
        if v.get("tags").and_then(Value::as_array).is_some_and(|t| t.iter().any(|x| x.as_str() == Some(code))) {
            return Some((e.path().with_extension(""), v));
        }
    }
    None
}

/// What the report page shows: who, how much talk, and the stretches (null when nothing was kept for this report).
pub fn info(dir: &Path, code: &str, mid: &str) -> Value {
    let Some((base, side)) = find(dir, code, mid) else { return Value::Null };
    let file = std::fs::read(base.with_extension("t2rv")).unwrap_or_default();
    let (pcm, st) = decode(&file);
    json!({
        "name": side.get("name").cloned().unwrap_or(Value::Null),
        "slot": side.get("slot").cloned().unwrap_or(Value::Null),
        "region": side.get("region").cloned().unwrap_or(Value::Null),
        "t0": side.get("t0").cloned().unwrap_or(Value::Null),
        "seconds": pcm.len() as f64 / RATE as f64,
        "talk": st.iter().map(|s| s.len).sum::<f64>(),
        "stretches": st.iter().map(|s| json!({"t": s.t, "at": s.at, "len": s.len})).collect::<Vec<_>>(),
        "reports": side.get("tags").cloned().unwrap_or(Value::Null),
    })
}

/// The WAV of report `code` (written once next to the stored file, again when the file is newer): (path, size).
pub fn wav_file(dir: &Path, code: &str, mid: &str) -> Option<(PathBuf, u64)> {
    let (base, _) = find(dir, code, mid)?;
    let src = base.with_extension("t2rv");
    let out = base.with_extension("wav");
    let mt = |p: &Path| std::fs::metadata(p).and_then(|m| m.modified()).ok();
    if mt(&out).is_none() || mt(&src) > mt(&out) {
        let (pcm, _) = decode(&std::fs::read(&src).ok()?);
        if pcm.is_empty() {
            return None;
        }
        std::fs::write(&out, wav(&pcm)).ok()?;
    }
    let size = std::fs::metadata(&out).ok()?.len();
    Some((out, size))
}

#[cfg(test)]
mod tests {
    use super::*;

    /// the encoder of tools/ext/voice.c (vc_enc), to make real frames
    fn enc(pred: &mut i32, idx: &mut i32, inp: &[i16]) -> Vec<u8> {
        let mut out = vec![0u8; 3 + inp.len() / 2];
        out[..2].copy_from_slice(&(*pred as i16).to_le_bytes());
        out[2] = *idx as u8;
        for (i, &x) in inp.iter().enumerate() {
            let st = STEP[*idx as usize];
            let mut d = x as i32 - *pred;
            let mut code = 0;
            if d < 0 {
                code = 8;
                d = -d;
            }
            if d >= st {
                code |= 4;
                d -= st;
            }
            if d >= st >> 1 {
                code |= 2;
                d -= st >> 1;
            }
            if d >= st >> 2 {
                code |= 1;
            }
            let mut diff = st >> 3;
            if code & 4 != 0 {
                diff += st;
            }
            if code & 2 != 0 {
                diff += st >> 1;
            }
            if code & 1 != 0 {
                diff += st >> 2;
            }
            *pred = (if code & 8 != 0 { *pred - diff } else { *pred + diff }).clamp(-32768, 32767);
            *idx = (*idx + IDX[code as usize]).clamp(0, 88);
            if i & 1 == 1 {
                out[3 + i / 2] |= (code << 4) as u8;
            } else {
                out[3 + i / 2] = code as u8;
            }
        }
        out
    }

    #[test]
    fn decodes_the_ext_codec_and_splits_stretches() {
        // a 440 Hz tone, 2 packets of 2 frames, then a pause of 3 s, then 1 packet
        let tone: Vec<i16> = (0..320 * 6).map(|i| ((i as f64 * 440.0 * 2.0 * std::f64::consts::PI / 16000.0).sin() * 8000.0) as i16).collect();
        let (mut p, mut x) = (0i32, 0i32);
        let mut file = b"T2RV\x01".to_vec();
        let mut put = |ms: u32, seq: u16, frames: &[&[i16]], p: &mut i32, x: &mut i32| {
            let mut pkt = vec![0x11];
            pkt.extend_from_slice(&seq.to_le_bytes());
            pkt.extend_from_slice(&[frames.len() as u8, 0]);
            for f in frames {
                pkt.extend(enc(p, x, f));
            }
            file.extend_from_slice(&ms.to_le_bytes());
            file.extend_from_slice(&(pkt.len() as u16).to_le_bytes());
            file.extend_from_slice(&pkt);
        };
        put(1000, 0, &[&tone[0..320], &tone[320..640]], &mut p, &mut x);
        put(1040, 2, &[&tone[640..960], &tone[960..1280]], &mut p, &mut x);
        put(4100, 4, &[&tone[1280..1600], &tone[1600..1920]], &mut p, &mut x);
        let (pcm, st) = decode(&file);
        assert_eq!(st.len(), 2, "{:?}", st);
        assert_eq!(st[0], Stretch { t: 1.0, at: 0.0, len: 0.08 });
        assert!((st[1].t - 4.1).abs() < 1e-9 && (st[1].at - (0.08 + 0.6)).abs() < 1e-9 && (st[1].len - 0.04).abs() < 1e-9, "{:?}", st[1]);
        assert_eq!(pcm.len(), 1280 + 9600 + 640);
        // the decoded tone follows the original (ADPCM error stays small once the step adapts)
        let err: f64 = (200..1280).map(|i| (pcm[i] as f64 - tone[i] as f64).abs()).sum::<f64>() / 1080.0;
        assert!(err < 400.0, "mean error {}", err);
        let w = wav(&pcm);
        assert_eq!(&w[..4], b"RIFF");
        assert_eq!(w.len(), 44 + pcm.len() * 2);
    }
}
