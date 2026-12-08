//! `t2r-daemon selftest clan_lore`: the Rust side of verify/py/clan_lore_harness.py (same script, same output bytes). Whole clan runs (the day results come
//! from the real clan.py rules at generation time) go through the real pipeline (clan_story::on_day -> clan_lore::on_day -> clan_journal::on_day); the
//! feed, the journal entries and the menu lines are read back. The ops are those of selftest_alife (`call`).
use crate::clan::ext_clan_story as ext;
use crate::clan::selftest_alife::{call, dump_table};
use crate::{clock, py};
use rusqlite::Connection;
use serde_json::{Map, Value};
use std::io::{BufRead, Write};

pub fn selftest(input: &mut dyn BufRead, out: &mut dyn Write) -> i32 {
    let dbp = std::env::var("T2R_CL_DB").unwrap_or_else(|_| "/tmp/clan_lore_rs.db".into());
    let _ = std::fs::remove_file(&dbp);
    let c = match Connection::open(&dbp) {
        Ok(c) => c,
        Err(e) => {
            eprintln!("selftest clan_lore: {}", e);
            return 1;
        }
    };
    if std::env::var("T2R_CLAN_LORE").is_err() {
        std::env::set_var("T2R_CLAN_LORE", "1");
    }
    std::env::set_var("T2R_CLAN_ALIFE", "1");
    std::env::set_var("T2R_CLAN_CHRONICLE", "0");
    ext::set_test_real(true);
    crate::clan::ext_clan_alife::set_test_fake(true);
    let mut i = 0usize;
    for op in crate::c_util::script(input) {
        if let Some(t) = op.get("t").and_then(|x| x.as_f64()) {
            clock::freeze(t);
        }
        let r = call(&c, &op);
        let mut m = Map::new();
        m.insert("i".into(), Value::from(i as i64));
        m.insert("r".into(), r);
        let _ = writeln!(out, "{}", py::dumps(&Value::Object(m)));
        i += 1;
    }
    for (t, o) in [("clans", "token_id"), ("clan_story", "token_id"), ("clan_feed", "token_id,id"), ("clan_journal", "token_id,day")] {
        let _ = writeln!(out, "{}", py::dumps(&dump_table(&c, t, o)));
    }
    0
}
