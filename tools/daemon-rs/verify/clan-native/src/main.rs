//! The clan engine of the daemon (src/clan/*) on its own, so the differential tests can run natively on Windows (the daemon proper is Unix only).
//! Same sources, same `selftest` entry points: `t2r-clan selftest clan_lore < script.jsonl`.
#![allow(dead_code, unused_imports)]
#[path = "../../../src/c_util.rs"]
mod c_util;
#[path = "clan_mod.rs"]
mod clan;
#[path = "../../../src/clock.rs"]
mod clock;
#[path = "../../../src/py.rs"]
mod py;
#[path = "../../../src/pyfmt.rs"]
mod pyfmt;
#[path = "../../../src/rnd.rs"]
mod rnd;
#[path = "../../../src/unprintable.rs"]
mod unprintable;
mod log {
    pub fn take_captured() -> Vec<String> {
        Vec::new()
    }
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    if args.len() < 3 || args[1] != "selftest" {
        eprintln!("usage: t2r-clan selftest <clan_lore|clan_alife|clan_journal|clan_story|clan_chronicle|clan_saga|clan_cl6|clan_base>");
        std::process::exit(2);
    }
    let stdin = std::io::stdin();
    let mut input = stdin.lock();
    let stdout = std::io::stdout();
    let mut out = std::io::BufWriter::new(stdout.lock());
    let code = match args[2].as_str() {
        "clan_lore" => clan::selftest_lore::selftest(&mut input, &mut out),
        "clan_alife" | "clan_journal" => clan::selftest_alife::selftest(&mut input, &mut out),
        "clan_story" => clan::selftest_story::selftest(&mut input, &mut out),
        "clan_chronicle" | "clan_arcs" => clan::selftest_chronicle::selftest(&mut input, &mut out),
        "clan_saga" | "clan_loot" => clan::selftest_saga::selftest(&mut input, &mut out),
        "clan_perks" | "clan_status" | "clan_ingame" | "achievements" | "clan_cl6" => clan::selftest_cl6::selftest(&mut input, &mut out),
        "clan_base" => clan::selftest_base::selftest(&mut input, &mut out),
        m => {
            eprintln!("selftest: unknown module {}", m);
            2
        }
    };
    use std::io::Write;
    let _ = out.flush();
    std::process::exit(code);
}
