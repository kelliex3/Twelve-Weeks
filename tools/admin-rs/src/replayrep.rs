//! Match recordings of reported matches. When a player report or a bug report names a dedicated match, the daemon keeps the match
//! server's recording of it: <daemon dir>/replay-reports/<mid>.t2rr.gz + <mid>.json (daemon ded_client.rs rec_part; recorded by matchd
//! rec.rs). The sidecar's "tags" hold the report codes (player report R<n>, bug report R-XXXX), "roster" the player names (private storage:
//! this directory is only ever read by the admin site's logged-in admins).
//!
//! The page lists what the recording is (match, map, server, size) and offers it as a download: the gzip file as stored; gunzip gives the
//! .t2rr the replay hub (matchd-replay) plays.

use serde_json::{json, Value};
use std::path::{Path, PathBuf};

/// The recordings directory: T2R_REC_DIR, else replay-reports in the daemon's directory (next to t2r.db).
pub fn dir(dbdir: &Path) -> PathBuf {
    match std::env::var("T2R_REC_DIR") {
        Ok(d) if !d.is_empty() => PathBuf::from(d),
        _ => dbdir.join("replay-reports"),
    }
}

fn mid_ok(m: &str) -> bool {
    m.len() == 8 && m.bytes().all(|c| c.is_ascii_hexdigit())
}

fn read_side(p: &Path) -> Option<Value> {
    serde_json::from_str::<Value>(&std::fs::read_to_string(p).ok()?).ok()
}

fn has_tag(v: &Value, code: &str) -> bool {
    v.get("tags").and_then(Value::as_array).is_some_and(|t| t.iter().any(|x| x.as_str().is_some_and(|s| s.eq_ignore_ascii_case(code))))
}

/// The stored recordings that carry report code `code` (newest first); with a known match id only that match's.
pub fn find(dir: &Path, code: &str, mid: Option<&str>) -> Vec<(PathBuf, Value)> {
    let code = code.trim();
    if code.is_empty() || code.len() > 24 {
        return Vec::new();
    }
    let mut out: Vec<(f64, PathBuf, Value)> = Vec::new();
    if let Some(m) = mid.map(|m| m.to_ascii_lowercase()).filter(|m| mid_ok(m)) {
        if let Some(v) = read_side(&dir.join(format!("{}.json", m))) {
            if has_tag(&v, code) {
                out.push((v.get("stored").and_then(Value::as_f64).unwrap_or(0.0), dir.join(format!("{}.t2rr.gz", m)), v));
            }
        }
    } else if let Ok(rd) = std::fs::read_dir(dir) {
        for e in rd.flatten() {
            let n = e.file_name().to_string_lossy().to_string();
            let Some(stem) = n.strip_suffix(".json") else { continue };
            if !mid_ok(stem) {
                continue;
            }
            if let Some(v) = read_side(&e.path()) {
                if has_tag(&v, code) {
                    out.push((v.get("stored").and_then(Value::as_f64).unwrap_or(0.0), dir.join(format!("{}.t2rr.gz", stem)), v));
                }
            }
        }
    }
    out.sort_by(|a, b| b.0.partial_cmp(&a.0).unwrap_or(std::cmp::Ordering::Equal));
    out.into_iter().map(|x| (x.1, x.2)).collect()
}

/// What a report page shows: the recordings kept for this report (empty array: none).
pub fn info(dir: &Path, code: &str, mid: Option<&str>) -> Value {
    let rows: Vec<Value> = find(dir, code, mid)
        .into_iter()
        .filter(|(p, _)| p.is_file())
        .map(|(p, v)| {
            let g = |k: &str| v.get(k).cloned().unwrap_or(Value::Null);
            json!({
                "mid": g("mid"), "map": g("map"), "mode": g("mode"), "region": g("region"), "roster": g("roster"), "tags": g("tags"),
                "t0": g("t0"), "stored": g("stored"), "raw": g("bytes"), "size": std::fs::metadata(&p).map(|m| m.len()).unwrap_or(0),
            })
        })
        .collect();
    Value::Array(rows)
}

/// The gzip file of the recording of match `mid` that carries `code`: (path, size).
pub fn file(dir: &Path, code: &str, mid: &str) -> Option<(PathBuf, u64)> {
    if !mid_ok(mid) {
        return None;
    }
    let (p, _) = find(dir, code, Some(mid)).into_iter().next()?;
    let size = std::fs::metadata(&p).ok()?.len();
    Some((p, size))
}

// ---------------------------------------------------------------- WATCH MATCH: a short-lived download link for the launcher
// The admin page's WATCH MATCH asks (POST /api/watch-token, behind the admin login) for a token for ONE stored match; the launcher opens
// twelveweeks://watch?... and fetches GET /watch-dl?mid=<mid>&s=<l|t>&e=<expiry>&t=<mac> without the admin cookie. The token is an
// HMAC-SHA256 over the match id, the server (live / test) and the expiry, with a key made at start (a restart ends every open link).

/// How long a WATCH MATCH link stays valid (seconds): long enough for the launcher to start and download a big match.
pub const WATCH_TTL_S: i64 = 10 * 60;

/// A fresh random key for this process (the kernel's random source).
pub fn watch_key() -> Vec<u8> {
    use std::io::Read;
    let mut k = vec![0u8; 32];
    if std::fs::File::open("/dev/urandom").and_then(|mut f| f.read_exact(&mut k)).is_ok() {
        return k;
    }
    // no /dev/urandom (not Linux): time, pid and an address, hashed (the admin site runs only on Linux)
    use sha2::{Digest, Sha256};
    let mut h = Sha256::new();
    h.update(format!("{:?}|{}|{:p}", std::time::SystemTime::now(), std::process::id(), &k).as_bytes());
    h.finalize().to_vec()
}

fn watch_mac(key: &[u8], mid: &str, srv: &str, exp: i64) -> String {
    use hmac::{Hmac, Mac};
    let mut m = <Hmac<sha2::Sha256> as Mac>::new_from_slice(key).expect("hmac key");
    m.update(format!("t2r-watch\n{}\n{}\n{}", mid, srv, exp).as_bytes());
    m.finalize().into_bytes().iter().map(|b| format!("{:02x}", b)).collect()
}

/// The token of match `mid` on server `srv` ("l" live / "t" test) until `now + WATCH_TTL_S`: (expiry, mac). None for a bad id.
pub fn watch_mint(key: &[u8], mid: &str, srv: &str, now: i64) -> Option<(i64, String)> {
    if !mid_ok(mid) || !(srv == "l" || srv == "t") || key.is_empty() {
        return None;
    }
    let exp = now + WATCH_TTL_S;
    Some((exp, watch_mac(key, mid, srv, exp)))
}

/// true = the link is for this match and server, not expired, and signed with this process's key.
pub fn watch_check(key: &[u8], mid: &str, srv: &str, exp: &str, mac: &str, now: i64) -> bool {
    let Ok(exp) = exp.parse::<i64>() else { return false };
    if !mid_ok(mid) || !(srv == "l" || srv == "t") || key.is_empty() || exp < now || exp > now + WATCH_TTL_S || mac.len() != 64 {
        return false;
    }
    let want = watch_mac(key, mid, srv, exp);
    want.len() == mac.len() && want.bytes().zip(mac.bytes()).fold(0u8, |a, (x, y)| a | (x ^ y)) == 0
}

/// The stored recording of match `mid` (any report): (path, size).
pub fn stored(dir: &Path, mid: &str) -> Option<(PathBuf, u64)> {
    if !mid_ok(mid) {
        return None;
    }
    let p = dir.join(format!("{}.t2rr.gz", mid));
    let size = std::fs::metadata(&p).ok().filter(|m| m.is_file())?.len();
    Some((p, size))
}

/// The launcher link (twelveweeks://watch): match, server, expiry, mac and where to download from (the admin site's own origin).
pub fn watch_url(origin: &str, mid: &str, srv: &str, exp: i64, mac: &str) -> String {
    let enc = |s: &str| s.bytes().map(|b| if b.is_ascii_alphanumeric() || b"-._~".contains(&b) { (b as char).to_string() } else { format!("%{:02X}", b) }).collect::<String>();
    format!("twelveweeks://watch?mid={}&s={}&e={}&t={}&h={}", mid, srv, exp, mac, enc(origin))
}

#[cfg(test)]
mod tests {
    use super::*;

    fn tmp(tag: &str) -> PathBuf {
        let d = std::env::temp_dir().join(format!("admin-replayrep-{}-{}", tag, std::process::id()));
        let _ = std::fs::remove_dir_all(&d);
        std::fs::create_dir_all(&d).unwrap();
        d
    }

    #[test]
    fn finds_by_code_and_serves_only_a_stored_match() {
        let d = tmp("find");
        std::fs::write(d.join("0a1b2c3d.t2rr.gz"), b"gz-one").unwrap();
        std::fs::write(d.join("0a1b2c3d.json"), r#"{"mid":"0a1b2c3d","map":5,"region":"loc","tags":["R77","R-ABCD"],"stored":10.0,"bytes":600,"roster":[{"slot":0,"name":"A","team":0}]}"#).unwrap();
        std::fs::write(d.join("11223344.t2rr.gz"), b"gz-two!").unwrap();
        std::fs::write(d.join("11223344.json"), r#"{"mid":"11223344","tags":["R-ABCD"],"stored":20.0}"#).unwrap();
        std::fs::write(d.join("zz.json"), r#"{"tags":["R-ABCD"]}"#).unwrap();
        // a player report: its own match
        let i = info(&d, "R77", Some("0a1b2c3d"));
        assert_eq!(i.as_array().unwrap().len(), 1);
        assert_eq!(i[0]["size"], json!(6));
        assert_eq!(i[0]["roster"][0]["name"], json!("A"));
        assert!(info(&d, "R77", Some("11223344")).as_array().unwrap().is_empty(), "another match does not carry the code");
        // a bug report: found by the code alone, newest first, a stray json ignored
        let b = info(&d, "r-abcd", None);
        let mids: Vec<&str> = b.as_array().unwrap().iter().map(|x| x["mid"].as_str().unwrap()).collect();
        assert_eq!(mids, vec!["11223344", "0a1b2c3d"]);
        // download: path and size of the stored file, nothing for a code the match does not carry or a bad id
        let (p, n) = file(&d, "R-ABCD", "0a1b2c3d").unwrap();
        assert_eq!((p.file_name().unwrap().to_str().unwrap(), n), ("0a1b2c3d.t2rr.gz", 6));
        assert!(file(&d, "R78", "0a1b2c3d").is_none());
        assert!(file(&d, "R77", "../etc").is_none());
        assert!(find(&d, "", None).is_empty());
        let _ = std::fs::remove_dir_all(&d);
    }

    #[test]
    fn watch_token_is_one_match_one_server_and_expires() {
        let key = b"0123456789abcdef0123456789abcdef".to_vec();
        let now = 1_800_000_000;
        let (exp, mac) = watch_mint(&key, "ed24b5a5", "l", now).unwrap();
        assert_eq!(exp, now + WATCH_TTL_S);
        assert_eq!(mac.len(), 64);
        let e = exp.to_string();
        assert!(watch_check(&key, "ed24b5a5", "l", &e, &mac, now));
        assert!(watch_check(&key, "ed24b5a5", "l", &e, &mac, exp), "valid up to the expiry second");
        assert!(!watch_check(&key, "ed24b5a5", "l", &e, &mac, exp + 1), "expired");
        assert!(!watch_check(&key, "0a1b2c3d", "l", &e, &mac, now), "another match");
        assert!(!watch_check(&key, "ed24b5a5", "t", &e, &mac, now), "the other server");
        assert!(!watch_check(&key, "ed24b5a5", "l", &(exp + 60).to_string(), &mac, now), "a moved expiry");
        assert!(!watch_check(&key, "ed24b5a5", "l", &(now + WATCH_TTL_S + 3600).to_string(), &watch_mac(&key, "ed24b5a5", "l", now + WATCH_TTL_S + 3600), now), "never longer than the ttl");
        assert!(!watch_check(b"another key, another process....", "ed24b5a5", "l", &e, &mac, now), "a restart ends the link");
        let mut bad = mac.clone();
        bad.replace_range(0..1, if &mac[0..1] == "0" { "1" } else { "0" });
        assert!(!watch_check(&key, "ed24b5a5", "l", &e, &bad, now), "a changed mac");
        assert!(!watch_check(&key, "ed24b5a5", "l", "x", &mac, now) && !watch_check(&key, "ed24b5a5", "l", &e, "", now));
        assert!(watch_mint(&key, "../etc/p", "l", now).is_none() && watch_mint(&key, "ed24b5a5", "x", now).is_none() && watch_mint(&[], "ed24b5a5", "l", now).is_none());
        assert_eq!(watch_key().len(), 32);
        assert_ne!(watch_key(), watch_key());
        let u = watch_url("https://admin.example.test", "ed24b5a5", "l", exp, &mac);
        assert_eq!(u, format!("twelveweeks://watch?mid=ed24b5a5&s=l&e={}&t={}&h=https%3A%2F%2Fadmin.example.test", exp, mac));
        // the stored file: only a plain <mid>.t2rr.gz
        let d = tmp("watch");
        std::fs::write(d.join("ed24b5a5.t2rr.gz"), b"gz!").unwrap();
        assert_eq!(stored(&d, "ed24b5a5").map(|x| x.1), Some(3));
        assert!(stored(&d, "0a1b2c3d").is_none() && stored(&d, "..").is_none());
        let _ = std::fs::remove_dir_all(&d);
    }
}
