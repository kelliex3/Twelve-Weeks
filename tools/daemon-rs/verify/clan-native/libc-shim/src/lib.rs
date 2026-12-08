//! Stands in for `libc` in the Windows build of the clan engine: the real crate plus the few POSIX names src/clock.rs, src/pyfmt.rs and src/clan/clan_reset.rs use
//! (local time is UTC here: only log stamps and file names use it, no clan text).
pub use real::*;

pub const ESHUTDOWN: i32 = 108;

#[allow(non_camel_case_types)]
#[repr(C)]
#[derive(Clone, Copy)]
pub struct tm {
    pub tm_sec: i32,
    pub tm_min: i32,
    pub tm_hour: i32,
    pub tm_mday: i32,
    pub tm_mon: i32,
    pub tm_year: i32,
    pub tm_wday: i32,
    pub tm_yday: i32,
    pub tm_isdst: i32,
}

/// # Safety
/// `t` and `out` must be valid pointers.
pub unsafe fn localtime_r(t: *const i64, out: *mut tm) -> *mut tm {
    let s = *t;
    let days = s.div_euclid(86400);
    let rem = s.rem_euclid(86400);
    let z = days + 719468;
    let era = z.div_euclid(146097);
    let doe = z.rem_euclid(146097);
    let yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    let y = yoe + era * 400;
    let doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    let mp = (5 * doy + 2) / 153;
    let d = doy - (153 * mp + 2) / 5 + 1;
    let m = if mp < 10 { mp + 3 } else { mp - 9 };
    let y = if m <= 2 { y + 1 } else { y };
    *out = tm {
        tm_sec: (rem % 60) as i32,
        tm_min: (rem / 60 % 60) as i32,
        tm_hour: (rem / 3600) as i32,
        tm_mday: d as i32,
        tm_mon: (m - 1) as i32,
        tm_year: (y - 1900) as i32,
        tm_wday: ((days + 4).rem_euclid(7)) as i32,
        tm_yday: 0,
        tm_isdst: 0,
    };
    out
}
