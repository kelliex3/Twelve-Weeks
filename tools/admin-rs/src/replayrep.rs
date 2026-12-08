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
}
