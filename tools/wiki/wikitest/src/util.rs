// test shim for tools/web-rs/src/util.rs (no libc): only what wiki.rs uses
use std::time::{SystemTime, UNIX_EPOCH};
pub fn now() -> f64 {
    SystemTime::now().duration_since(UNIX_EPOCH).map(|d| d.as_secs_f64()).unwrap_or(0.0)
}
pub struct Local { pub year: i64, pub mon: u32, pub day: u32, pub hour: u32, pub min: u32, pub sec: u32 }
pub fn local(secs: i64) -> Local {
    let s = secs.rem_euclid(86400);
    Local { year: 2026, mon: 1, day: 1, hour: (s / 3600) as u32, min: (s / 60 % 60) as u32, sec: (s % 60) as u32 }
}
