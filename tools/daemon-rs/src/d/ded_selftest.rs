//! `t2r-daemon selftest ded`: the daemon half of the dedicated-server port, against a fake region (a TCP listener on loopback in this process): the
//! per-match flag, push_peers, the 0x04 match record (relay = the region's ip / udp, slot = list index, slot 0 included), dedicated_sync / dedicated_join,
//! a result for an unknown sid, ded_order, the matchd close on forget. Self-checking (no stdin script, no Python side): prints `ok` / `FAIL` lines and
//! returns 1 on a failure. The client itself (region pick, plan, link, reconnects, a REAL matchd) is tested by verify/ded_test, which builds on any OS.
//! Needs a Linux host like every selftest of this crate.
use super::*;
use crate::clock;
use serde_json::{json, Value};
use std::io::{BufRead, BufReader, Write};
use std::net::TcpListener;
use std::time::{Duration, Instant};

fn tok(name: &str) -> String {
    let hex: String = name.bytes().map(|b| format!("{:02x}", b)).collect();
    format!("{}{}", hex, "0123456789abcdef".repeat(8))[..64].to_string()
}

fn wait_for(secs: f64, mut f: impl FnMut() -> bool) -> bool {
    let t0 = Instant::now();
    while t0.elapsed().as_secs_f64() < secs {
        if f() {
            return true;
        }
        std::thread::sleep(Duration::from_millis(30));
    }
    f()
}

pub fn selftest(_input: &mut dyn BufRead, out: &mut dyn Write) -> i32 {
    let mut fails = 0;
    let mut n = 0;
    macro_rules! check {
        ($c:expr, $what:expr $(,)?) => {{
            n += 1;
            let ok: bool = $c;
            let _ = writeln!(out, "{}{}", if ok { "ok   " } else { "FAIL " }, $what);
            if !ok {
                fails += 1;
            }
        }};
    }
    // the fake region: auth line, pongs, every other line recorded
    let l = TcpListener::bind("127.0.0.1:0").expect("bind");
    let port = l.local_addr().unwrap().port();
    let lines: std::sync::Arc<parking_lot::Mutex<Vec<Value>>> = Default::default();
    let ls = lines.clone();
    std::thread::spawn(move || {
        for s in l.incoming().flatten() {
            let ls = ls.clone();
            std::thread::spawn(move || {
                let mut w = s.try_clone().unwrap();
                let mut first = true;
                for line in BufReader::new(s).lines() {
                    let Ok(line) = line else { break };
                    let Ok(v) = serde_json::from_str::<Value>(&line) else { continue };
                    if first {
                        first = false;
                        continue;
                    }
                    if v.get("op").and_then(|o| o.as_str()) == Some("ping") {
                        let _ = writeln!(w, "{}", json!({ "ev": "pong", "t": v["t"], "matches": 0 }));
                        continue;
                    }
                    ls.lock().push(v);
                }
            });
        }
    });
    let ops = |op: &str| -> Vec<Value> { lines.lock().iter().filter(|v| v.get("op").and_then(|o| o.as_str()) == Some(op)).cloned().collect() };
    // (before the first use of DED: it reads these when it is built)
    std::env::set_var("T2R_DEDICATED", "2");
    std::env::set_var("T2R_REGIONS", format!("loceu=127.0.0.1:17999:{}", port));
    std::env::set_var("T2R_MATCHD_SECRET", "s3cret");
    std::env::set_var("T2R_DED_ALLOW_LOOPBACK", "1");
    let _ = crate::log::take_captured();
    *TEST_LINKS_DOWN.lock() = Some(std::collections::HashSet::new()); // (no game sockets here: every token has a live link unless listed)
    check!(DED.enabled() && DED.regions.len() == 1, "T2R_DEDICATED=2 with one region: enabled");
    DED.start_links();
    check!(wait_for(10.0, || DED.regions[0].healthy()), "the link to the fake region is up (pong)");

    let names = ["Alice", "Bob", "Carol"];
    let players: Vec<String> = names.iter().map(|n| tok(n)).collect();
    WORLD_ON.store(true, std::sync::atomic::Ordering::Relaxed);
    {
        let mut w = WORLD.lock();
        for (t, nm) in players.iter().zip(names) {
            w.names.insert(t.clone(), nm.to_string());
        }
    }
    *MM.lock.lock() = MMState::new();
    {
        let mut g = MM.lock.lock();
        g.matches.insert("m1".to_string(), players.clone());
        g.formed.insert("m1".to_string(), clock::now());
    }
    let sid = match_sid(&players);
    check!(!DED.is_dedicated(&players), "a formed match is not dedicated before assign");
    DED.assign(sid, &DED.regions[0]);
    check!(DED.is_dedicated(&players) && DED.region_of(sid).is_some_and(|r| r.name == "loceu"), "assign: the per-match flag + its region");

    // push_peers: no Steam P2P for a dedicated match
    push_peers(&players);
    let lg = crate::log::take_captured().join("\n");
    check!(match_p2p_get(&key_of(&players)) == Some(false) && lg.contains("MATCH-NET dedicated loceu"), "push_peers: dedicated -> no Steam P2P, logged with the region");
    check!(lg.contains("dedicated voice: fewer than 2 Steam helpers"), "push_peers: no helpers -> no voice table");

    // the 0x04 record: relay = the region's (ip, udp), the slot is the list index (slot 0 included), every player listed
    let rec_of = |t: &String| match_start_frame(t, &players)[3..].to_vec();
    let r0 = rec_of(&players[0]);
    let ip = String::from_utf8_lossy(r0[0..15].split(|b| *b == 0).next().unwrap_or(&[])).to_string();
    let udp = u16::from_le_bytes([r0[0x10], r0[0x11]]);
    check!(ip == "127.0.0.1" && udp == 17999, "0x04 record: relay = the region's matchd (127.0.0.1:17999)");
    let sid_rec = u32::from_le_bytes([r0[0x12], r0[0x13], r0[0x14], r0[0x15]]);
    check!(sid_rec == sid && r0[0x17] == 0 && r0[0x18] == 3, "0x04 record of player 0: session id kept, our slot 0 (the ext joins as a client), 3 roster rows");
    let r2 = rec_of(&players[2]);
    check!(r2[0x17] == 2 && u16::from_le_bytes([r2[0x10], r2[0x11]]) == 17999, "0x04 record of player 2: slot 2, the same region relay");

    // match_start_frame synced the match: create {roster of every slot, map, spawns, mode}
    check!(wait_for(5.0, || !ops("create").is_empty()), "the match start created the match on the region");
    let c = ops("create").first().cloned().unwrap_or(Value::Null);
    check!(
        c["roster"]["0"]["name"] == json!("Alice") && c["roster"]["2"]["name"] == json!("Carol") && c["roster"]["1"]["team"] == json!(1) && c["spawns"].is_i64() && c["map"].is_i64(),
        "create: roster slots 0..2 (team = slot parity), map and spawns are integers",
    );
    // join in progress: the joiner is told to the region first
    check!(dedicated_join(&players, &players[2]), "dedicated_join sent");
    check!(wait_for(3.0, || ops("join").iter().any(|j| j["slot"] == json!(2) && j["name"] == json!("Carol") && j["team"] == json!(0))), "join {sid, slot 2, name, team 0}");
    check!(!dedicated_join(&players, &tok("Nobody")), "dedicated_join of a token not in the match: false");
    // a result for a sid no live dedicated match has is ignored; a bad winner is refused
    dedicated_result(0xdead_beef, 0, &json!({}));
    dedicated_result(sid, 7, &json!({}));
    let lg = crate::log::take_captured().join("\n");
    check!(lg.contains("DEDICATED result for unknown sid deadbeef (winner 0) held") && lg.contains("DEDICATED result with bad winner 7 for m1"), "a result for an unknown sid is held (not booked) / with a bad winner is not booked");
    check!(RESULT_HELD.lock().contains_key(&0xdead_beef), "the unknown sid's result is held for its match to be re-adopted");
    dedicated_held_results();
    check!(RESULT_HELD.lock().contains_key(&0xdead_beef), "held result: still held while no match has that sid");
    if let Some(e) = RESULT_HELD.lock().get_mut(&0xdead_beef) {
        e.3 -= RESULT_HOLD_S + 1.0;
    }
    dedicated_held_results();
    check!(!RESULT_HELD.lock().contains_key(&0xdead_beef) && crate::log::take_captured().join("
").contains("DEDICATED held result deadbeef (winner 0) dropped"), "held result: dropped after RESULT_HOLD_S");
    // ded_order: the bigger group on the even slots
    let (a, b, c3, d, e) = (tok("a"), tok("b"), tok("c"), tok("d"), tok("e"));
    check!(ded_order(&[a.clone(), b.clone(), c3.clone()], &[d.clone(), e.clone()]) == vec![a.clone(), d.clone(), b.clone(), e.clone(), c3.clone()], "ded_order: 3 v 2 = team 0 on the even slots");
    check!(ded_order(&[a.clone()], &[b.clone(), c3.clone()]) == vec![b.clone(), a.clone(), c3.clone()], "ded_order: an uneven count keeps the extra player on team 0");
    check!(ded_order(&[a.clone(), b.clone()], &[c3.clone(), d.clone()]) == vec![a.clone(), c3.clone(), b.clone(), d.clone()], "ded_order: equal groups keep t0 / t1");
    // the joiner's RTT block: over the limit to the region
    if let Some(lim) = dedicated_limit_ms() {
        let ms = (lim + 100) as u16;
        let mut p = vec![1u8, 1, 0];
        p.extend_from_slice(&ms.to_le_bytes());
        DED.caps_report(&tok("Joiner"), &p);
        check!(dedicated_rtt_block(&tok("Joiner"), "m1") == Some(ms as i64), "dedicated_rtt_block: a joiner over the limit to the region is blocked with its RTT");
        check!(dedicated_rtt_block(&tok("Nobody"), "m1").is_none(), "dedicated_rtt_block: an unknown RTT passes");
    }
    // 12-06: mode 1 (live). A stale report still counts (the live client stops reporting after 3 misses); no report at all = taken with an
    // unknown ping; an opted-out game (report without the bit) is held
    {
        DED.mode.store(1, std::sync::atomic::Ordering::SeqCst);
        let rep = |t: &str, flags: u8, ms: u16| {
            let mut p = vec![flags, 1, 0];
            p.extend_from_slice(&ms.to_le_bytes());
            p.push(0);
            DED.caps_report(t, &p);
        };
        let (stale, none, out_) = (tok("CapStale"), tok("CapNone"), tok("CapOut"));
        rep(&stale, 1, 60);
        DED.caps_backdate(&stale, crate::ded_client::CAPS_FRESH_S + 600.0);
        rep(&out_, 0, 60);
        let _ = crate::log::take_captured();
        check!(DED.caps_ok(std::slice::from_ref(&stale)), "caps: a report past CAPS_FRESH_S still counts (sticky)");
        check!(DED.caps_ok(std::slice::from_ref(&none)), "caps: a player with no report is not held (CAPS_NONE_OK)");
        check!(!DED.caps_ok(std::slice::from_ref(&out_)), "caps: an opted-out game (report without the bit) is held");
        let pl = DED.plan(&[stale.clone(), none.clone()], dedicated_limit_ms(), None);
        check!(pl.as_ref().is_some_and(|p| p.1.len() == 2 && p.2.is_empty()), format!("caps: stale + no-report players get a dedicated plan together ({:?})", pl.as_ref().map(|p| (p.1.len(), p.2.len()))));
        check!(crate::log::take_captured().join("
").contains("has no capability report - taken on"), "caps: the no-report player is logged once");
        DED.caps_backdate(&stale, 21600.0);
        check!(DED.caps_ok(std::slice::from_ref(&stale)) && DED.plan(std::slice::from_ref(&stale), None, None).is_some(), "caps: a report past CAPS_STICKY_S counts as no report (taken, unknown ping)");
        DED.mode.store(2, std::sync::atomic::Ordering::SeqCst);
    }
    // the match goes: its matchd closes it, the flag is gone
    MM.lock.lock().forget_locked("m1");
    check!(wait_for(3.0, || ops("close").iter().any(|v| v["sid"] == json!(sid))) && !DED.is_dedicated(&players), "forget: {op: close} to the region, the flag is gone");
    // 11-30 simple lobby launch (T2R_MM_SIMPLE): a full lobby starts at once on the region; a short one after MM_SIMPLE_WAIT_S; a member
    // over the limit leaves the lobby; a party of 4 stays whole and is carried by its searching lead
    {
        let caps = |t: &str, ms: u16| {
            let mut p = vec![1u8, 1, 0];
            p.extend_from_slice(&ms.to_le_bytes());
            p.push(0);
            DED.caps_report(t, &p);
        };
        let sim: Vec<String> = (0..10).map(|i| tok(&format!("Sim{}", i))).collect();
        {
            let mut w = WORLD.lock();
            w.online = sim.clone();
            w.lim = 190;
            for (i, t) in sim.iter().enumerate() {
                w.names.insert(t.clone(), format!("Sim{}", i));
                for u in &sim {
                    if u != t {
                        w.pings.insert((t.clone(), u.clone()), 40);
                    }
                }
            }
        }
        for t in &sim {
            PARTIES.leave(t);
            caps(t, 50);
        }
        for m in &sim[1..4] {
            PARTIES.invite_token(&sim[0], m);
            let _ = PARTIES.accept_token(m, &sim[0]);
        }
        let reset = |who: &[String]| {
            *MM.lock.lock() = MMState::new();
            let now = clock::now();
            let mut g = MM.lock.lock();
            for t in who {
                g.queue.insert(t.clone(), now - 10.0);
                g.seen.insert(t.clone(), now);
                g.settle.insert(t.clone(), now - 1.0);
                g.own_seen.insert(t.clone(), now); // its own game is on the search page
                g.on_page.insert(t.clone());
            }
        };
        let _ = crate::log::take_captured();
        // full: the lead and 4 solos search, the 3 mates are carried
        let mut who = vec![sim[0].clone()];
        who.extend(sim[4..].iter().cloned());
        reset(&who);
        // the mates' own games are not searching yet (still in the party lobby): the party waits
        let f0 = MM.try_form();
        let lg0 = crate::log::take_captured().join("\n");
        check!(
            !f0.as_ref().is_some_and(|(_, p)| p.contains(&sim[0])) && lg0.contains("not searching in its own game"),
            "simple: carried mates whose games are not searching yet keep the party waiting",
        );
        if let Some((mid, _)) = &f0 {
            MM.lock.lock().forget_locked(mid);
        }
        // the mates' games search too (lsearch follow): the full lobby starts
        reset(&who);
        {
            let now = clock::now();
            let mut g = MM.lock.lock();
            for m in &sim[1..4] {
                g.own_seen.insert(m.clone(), now);
                g.on_page.insert(m.clone());
            }
        }
        let _ = crate::log::take_captured();
        let f = MM.try_form();
        let lg = crate::log::take_captured().join("\n");
        check!(
            f.as_ref().is_some_and(|(_, p)| p.len() == 8) && f.as_ref().is_some_and(|(_, p)| DED.is_dedicated(p)) && lg.contains("MM-SIMPLE: lobby") && lg.contains("full"),
            "simple: a full lobby (lead + 3 carried mates + 4 solos) starts at once, dedicated",
        );
        if let Some((mid, _)) = &f {
            MM.lock.lock().forget_locked(mid);
        }
        // short: 5 players wait until MM_SIMPLE_WAIT_S without a new player, then start
        reset(&sim[4..9].to_vec());
        let f = MM.try_form();
        check!(f.is_none(), "simple: a lobby of 5 does not start right away");
        {
            let mut g = MM.lock.lock();
            let lids: Vec<String> = g.book.lobbies.keys().cloned().collect();
            for l in lids {
                if let Some(lb) = g.book.lobbies.get_mut(&l) {
                    lb.last_join -= *MM_SIMPLE_WAIT_S + 1.0;
                }
            }
        }
        let f = if *MM_SIMPLE_EVEN {
            // 12-01 even teams: 5 is odd - no start after MM_SIMPLE_WAIT_S; after MM_SIMPLE_ODD_WAIT_S more the newest solo leaves the
            // lobby and the 4 left start on the next pass
            let f = MM.try_form();
            check!(f.is_none(), "even: a lobby of 5 does not start after MM_SIMPLE_WAIT_S (waits for a 6th)");
            {
                let mut g = MM.lock.lock();
                let lids: Vec<String> = g.book.lobbies.keys().cloned().collect();
                for l in lids {
                    if let Some(lb) = g.book.lobbies.get_mut(&l) {
                        lb.last_join -= *MM_SIMPLE_ODD_WAIT_S;
                    }
                }
            }
            let f = MM.try_form();
            let lg = crate::log::take_captured().join("\n");
            let ok = f.is_none() && lg.contains("teams would be uneven");
            if !ok {
                let _ = writeln!(out, "     formed {:?} log: {}", f.as_ref().map(|x| x.1.len()), lg.replace('\n', "\n     log: "));
            }
            check!(ok, "even: after MM_SIMPLE_ODD_WAIT_S more one player of the 5 leaves the lobby");
            MM.try_form()
        } else {
            MM.try_form()
        };
        let lg = crate::log::take_captured().join("\n");
        let n5 = if *MM_SIMPLE_EVEN { 4 } else { 5 };
        let ok5 = f.as_ref().is_some_and(|(_, p)| p.len() == n5) && lg.contains("waited");
        if !ok5 {
            let _ = writeln!(out, "     formed {:?} log: {}", f.as_ref().map(|x| x.1.len()), lg.replace('\n', "\n     log: "));
        }
        check!(ok5, "simple: after MM_SIMPLE_WAIT_S quiet the lobby of 5 starts (even teams: 4 of them)");
        if let Some((mid, _)) = &f {
            MM.lock.lock().forget_locked(mid);
        }
        // far: one solo over the limit never shares the others' lobby (the book's placement keeps him out, or MM-SIMPLE removes him);
        // the other 7 do not start (not full)
        if let Some(lim) = dedicated_limit_ms() {
            caps(&sim[7], (lim + 50) as u16);
            reset(&sim[0..8].to_vec());
            let f = MM.try_form();
            let lg = crate::log::take_captured().join("\n");
            let apart = {
                let g = MM.lock.lock();
                g.book.lobby_of(&sim[7]).map(|s| s.to_string()) != g.book.lobby_of(&sim[0]).map(|s| s.to_string())
            };
            if !(f.is_none() && apart) {
                let _ = writeln!(out, "     lim {} formed {:?} apart {} log: {}", lim, f.as_ref().map(|x| x.1.len()), apart, lg.replace('\n', "\n     log: "));
            }
            check!(f.is_none() && apart, "simple: a member over the limit to the region is not in the others' lobby, no start");
            caps(&sim[7], 50);
        }
        // 12-01 split (T2R_MM_SIMPLE_SPLIT): a lobby of 6 where 2 changed their game mode after they were placed: the 2 leave the lobby,
        // the 4 left start on the next pass, without the 2
        let age = || {
            let mut g = MM.lock.lock();
            let lids: Vec<String> = g.book.lobbies.keys().cloned().collect();
            for l in lids {
                if let Some(lb) = g.book.lobbies.get_mut(&l) {
                    lb.last_join -= *MM_SIMPLE_WAIT_S + 1.0;
                }
            }
        };
        if *MM_SIMPLE_SPLIT && !crate::modeq::forced() {
            let six: Vec<String> = sim[4..10].to_vec();
            for t in &six {
                MODEQ.set(t, 0);
            }
            reset(&six);
            let f = MM.try_form();
            check!(f.is_none(), "split: a lobby of 6 does not start right away");
            MODEQ.set(&six[4], 1);
            MODEQ.set(&six[5], 1);
            age();
            let f = MM.try_form();
            let lg = crate::log::take_captured().join("\n");
            let apart = {
                let g = MM.lock.lock();
                g.book.lobby_of(&six[4]).map(|s| s.to_string()) != g.book.lobby_of(&six[0]).map(|s| s.to_string())
            };
            let ok = f.is_none() && apart && lg.contains("searches another game mode");
            if !ok {
                let _ = writeln!(out, "     formed {:?} apart {} log: {}", f.as_ref().map(|x| x.1.len()), apart, lg.replace('\n', "\n     log: "));
            }
            check!(ok, "split: the 2 searching another mode leave the lobby, no start in that pass");
            age();
            let f = MM.try_form();
            let lg = crate::log::take_captured().join("\n");
            let ok = f.as_ref().is_some_and(|(_, p)| p.len() == 4 && !p.contains(&six[4]) && !p.contains(&six[5]));
            if !ok {
                let _ = writeln!(out, "     formed {:?} log: {}", f.as_ref().map(|x| x.1.clone()), lg.replace('\n', "\n     log: "));
            }
            check!(ok, "split: the 4 of one mode start on the next pass");
            if let Some((mid, _)) = &f {
                MM.lock.lock().forget_locked(mid);
            }
            for t in &six {
                MODEQ.set(t, 0);
            }
        }
        // 12-01 relaxed: 4 players all over the ping limit to every region (but within MM_SIMPLE_FAR_MS) start there instead of never
        if let Some(lim) = dedicated_limit_ms().filter(|l| *MM_SIMPLE_SPLIT && (*MM_SIMPLE_FAR_MS as i64) > *l + 20) {
            let four: Vec<String> = sim[4..8].to_vec();
            for t in &four {
                caps(t, (lim + 20) as u16);
            }
            reset(&four);
            let _ = MM.try_form();
            age();
            let f = MM.try_form();
            let lg = crate::log::take_captured().join("\n");
            let ok = f.as_ref().is_some_and(|(_, p)| p.len() == 4 && DED.is_dedicated(p)) && lg.contains("ping limit relaxed");
            if !ok {
                let _ = writeln!(out, "     lim {} formed {:?} log: {}", lim, f.as_ref().map(|x| x.1.len()), lg.replace('\n', "\n     log: "));
            }
            check!(ok, "relaxed: 4 players all over the limit to every region start there with the limit relaxed");
            if let Some((mid, _)) = &f {
                MM.lock.lock().forget_locked(mid);
            }
            // over MM_SIMPLE_FAR_MS too: no dedicated start
            for t in &four {
                caps(t, (*MM_SIMPLE_FAR_MS as i64 + 30) as u16);
            }
            reset(&four);
            let _ = MM.try_form();
            age();
            let f = MM.try_form();
            check!(f.as_ref().is_none_or(|(_, p)| !DED.is_dedicated(p)), "relaxed: players over MM_SIMPLE_FAR_MS to every region get no dedicated start");
            if let Some((mid, _)) = &f {
                MM.lock.lock().forget_locked(mid);
            }
            for t in &four {
                caps(t, 50);
            }
            let _ = crate::log::take_captured();
        }
        // 12-01 server region lock: with a match server up in the lock's area (loceu = EU), an EU-locked player may share a match with an ANY
        // player of unknown / other home area; two different locks still never mix; T2R_REGION_LOCK_SERVER=0 / no simple = the per-player rule
        if *MM_SIMPLE && *REGION_LOCK_SERVER && *crate::ded_client::REGION_LOCK_ON {
            let pref = |t: &str, p: u8| {
                let mut b = vec![1u8, 1, 0];
                b.extend_from_slice(&50u16.to_le_bytes());
                b.push(p);
                DED.caps_report(t, &b);
            };
            let (eu, any, na) = (sim[7].clone(), sim[8].clone(), sim[9].clone());
            for t in [&eu, &any, &na] {
                PARTIES.leave(t); // (pref_of reads a party lead's preference)
            }
            pref(&eu, 2);
            pref(&any, 0);
            pref(&na, 1);
            check!(DED.area_up("EU") && !DED.area_up("NA"), "server lock: area_up EU (loceu) and not NA");
            check!(region_lock_ok(&[eu.clone()], &[any.clone()], None), "server lock: EU-locked + ANY player of unknown area share a match (EU server up)");
            check!(!region_lock_ok_x(&[eu.clone()], &[any.clone()], None, false), "server lock: the per-player rule (player-hosted JIP) still refuses them");
            check!(!region_lock_ok(&[eu.clone()], &[na.clone()], None), "server lock: EU-locked + NA-locked never share a match");
            check!(!region_lock_ok(&[na.clone()], &[any.clone()], None), "server lock: NA-locked + ANY of unknown area refused (no NA server up)");
            check!(region_lock_filter(&[eu.clone(), any.clone(), na.clone()]) == vec![eu.clone(), any.clone()], "server lock: region_lock_filter keeps the EU lock + ANY, drops NA");
            for t in [&eu, &any, &na] {
                pref(t, 0);
            }
            let _ = crate::log::take_captured();
        }
        // a lead that cancelled (search page leave): the party stays queued but is not carried, no start
        reset(&who);
        MM.dequeue_search(&sim[0]);
        let f = MM.try_form();
        check!(f.is_none(), "simple: a cancelled lead's party does not start");
        // 12-02 whole parties: the lead leaves the searching page and its search ends (QUEUE_TTL); a mate that is off the page too for a moment
        // does not start alone with the solos, the solos start without it, and the party starts together again
        if *PARTY_WHOLE && *MM_SIMPLE && book_on() {
            let quiet = || {
                let mut g = MM.lock.lock();
                let lids: Vec<String> = g.book.lobbies.keys().cloned().collect();
                for l in lids {
                    if let Some(lb) = g.book.lobbies.get_mut(&l) {
                        lb.last_join -= 130.0;
                        for v in lb.away.values_mut() {
                            *v -= 130.0; // (the seat kept for a player that left the search)
                        }
                    }
                }
            };
            let two: Vec<String> = sim[..2].to_vec(); // lead + 1 mate
            for m in &sim[2..4] {
                PARTIES.leave(m);
            }
            let mut eight = two.clone();
            eight.extend(sim[4..8].iter().cloned()); // + 4 solos = 6
            reset(&eight);
            let f = MM.try_form();
            check!(f.is_none(), "whole: 6 with a party of 2 wait first");
            let shared = {
                let g = MM.lock.lock();
                let a = g.book.lobby_of(&two[0]).map(|l| l.to_string());
                let b = g.book.lobby_of(&sim[4]).map(|l| l.to_string());
                a.is_some() && a == b
            };
            check!(shared, "whole: party and solos share a lobby");
            MM.dequeue_search(&two[0]);
            quiet();
            let f = MM.try_form();
            check!(f.is_none(), "whole: no start while the lead is off the searching page");
            {
                let mut g = MM.lock.lock();
                let now = clock::now();
                g.seen.insert(two[0].clone(), now - MatchMaker::QUEUE_TTL - 1.0);
            }
            MM.dequeue_search(&two[1]); // (live: the mate's game left the page as well, one second later)
            let early = MM.try_form(); // (party gate: the party left the lobby already, the solos may start on this pass)
            let (lead_in, mate_in) = {
                let g = MM.lock.lock();
                (g.queue.contains_key(&two[0]), g.queue.contains_key(&two[1]))
            };
            check!(!lead_in && mate_in, "whole: the lead's search ended, the mate's not yet");
            quiet();
            let mut got: Vec<String> = Vec::new();
            if let Some((mid, p)) = &early {
                got = p.clone();
                MM.lock.lock().forget_locked(mid);
            }
            for _ in 0..3 {
                if !got.is_empty() {
                    break;
                }
                if let Some((mid, p)) = MM.try_form() {
                    got = p.clone();
                    MM.lock.lock().forget_locked(&mid);
                    break;
                }
                quiet();
            }
            if !(got.len() == 4 && !got.contains(&two[1])) {
                for l in crate::log::take_captured().iter().filter(|l| l.contains("LOBBY") || l.contains("MM-SIMPLE") || l.contains("PARTY")).rev().take(40).collect::<Vec<_>>().into_iter().rev() {
                    let _ = writeln!(out, "     | {}", l);
                }
            }
            check!(got.len() == 4 && !got.contains(&two[1]), format!("whole: the 4 solos start without the lone party mate ({} players, mate in: {})", got.len(), got.contains(&two[1])));
            // the lead searches again: the party starts together
            reset(&eight);
            let _ = MM.try_form();
            quiet();
            let f = MM.try_form();
            check!(f.as_ref().is_some_and(|(_, p)| p.len() == 6 && p.contains(&two[0]) && p.contains(&two[1])), "whole: a party that searches together starts together");
            if let Some((mid, _)) = &f {
                MM.lock.lock().forget_locked(mid);
            }
            // running match: the lead's own seat is in a match past the join limit, its mate may not follow: nobody goes
            let pl: Vec<String> = vec![sim[4].clone(), sim[5].clone(), two[0].clone(), sim[6].clone(), sim[7].clone(), sim[8].clone()];
            let put = |used: f64| {
                reset(&two);
                let now = clock::now();
                let mut g = MM.lock.lock();
                g.matches.insert("w1".into(), pl.clone());
                g.formed.insert("w1".into(), now - 400.0);
                g.launched.insert("w1".into());
                g.started.insert("w1".into());
                g.started_t.insert("w1".into(), now - 300.0);
                g.departed.insert("w1".into(), [two[0].clone()].into_iter().collect());
                g.departed_t.insert(two[0].clone(), now - 200.0);
                g.clock.insert("w1".into(), (1000.0 - used, 1000.0, false, now));
                g.lives.insert("w1".into(), (20, 20, now));
            };
            MATCH_MAP.lock().insert(key_of(&pl), 1);
            DED.assign(match_sid(&pl), &DED.regions[0]);
            let _ = crate::log::take_captured();
            put(850.0);
            let alone = MM.lock.lock().jip_pick(&two[0], &mut Vec::new(), None, 2, None, None).map(|p| p.1);
            let mut why = Vec::new();
            let whole = MM.lock.lock().jip_unit_pick(&two[0], &two[1..].to_vec(), &mut why, None, 2, None).map(|p| p.1);
            check!(*JIP_MAX_PROG <= 0.0 || whole.is_none(), format!("whole: a late match takes nobody of the party (alone {:?}, whole {:?}, {})", alone, whole, why.join("; ")));
            put(50.0);
            let mut why = Vec::new();
            let whole = MM.lock.lock().jip_unit_pick(&two[0], &two[1..].to_vec(), &mut why, None, 2, None).map(|p| p.1);
            let _ = writeln!(out, "     early match: alone {:?} whole {:?} {}", alone, whole, why.join("; "));
            check!(whole.is_some(), format!("whole: an early match takes the whole party ({})", why.join("; ")));
            MM.lock.lock().forget_locked("w1");
            for m in &sim[2..4] {
                PARTIES.invite_token(&sim[0], m);
                let _ = PARTIES.accept_token(m, &sim[0]);
            }
            let _ = crate::log::take_captured();
        }
        // 12-02 auto balance: not past half of the match, newest joiner first, never the best rated player, nobody twice
        {
            let c = |m: bool, j: f64, r: f64, s: usize| (m, j, r, s);
            check!(ab_pick(&[c(false, 0.0, 0.9, 0), c(false, 5.0, 0.8, 2), c(false, 9.0, 0.7, 4)], Some(0)) == Some(4), "balance: the newest joiner moves first");
            check!(ab_pick(&[c(false, 0.0, 0.9, 0), c(false, 0.0, 0.5, 2), c(false, 0.0, 0.7, 4)], Some(0)) == Some(2), "balance: all from the start: the lowest rated moves");
            check!(ab_pick(&[c(false, 0.0, 0.6, 0), c(false, 9.0, 1.4, 4)], Some(4)) == Some(0), "balance: the best rated player stays, even as the newest joiner");
            check!(ab_pick(&[c(true, 9.0, 0.5, 4), c(false, 0.0, 1.4, 0)], Some(0)).is_none(), "balance: nobody moves twice, the best rated stays: no move");
            // 12-04: a player doing well in this match (3+ downs/executions/revives, or the best of its team) is never moved
            {
                let tm: Vec<String> = ["abw-a", "abw-b", "abw-c"].iter().map(|s| s.to_string()).collect();
                ab_live_note("abw-a", "abw-m", 4);
                ab_live_note("abw-b", "abw-m", 1);
                let w = ab_doing_well("abw-m", &tm);
                check!(w.contains("abw-a") && !w.contains("abw-b") && !w.contains("abw-c"), format!("balance: only the player doing well is kept ({:?})", w));
                ab_live_note("abw-a", "abw-m", 2);
                let w = ab_doing_well("abw-m", &tm);
                check!(w.contains("abw-a") && w.len() == 1, format!("balance: the best of its team is kept even under the score ({:?})", w));
                check!(ab_doing_well("abw-none", &tm).is_empty(), "balance: no counts yet = nobody kept");
                AB_LIVE.lock().remove("abw-m");
            }
            let pl: Vec<String> = sim[..6].to_vec();
            for t in &pl {
                PARTIES.leave(t);
                TS_CAP.lock().insert(t.clone(), clock::now());
            }
            let gone: std::collections::HashSet<String> = [pl[1].clone(), pl[3].clone()].into_iter().collect();
            let run = |left: f64, lv: (i64, i64)| -> (usize, String) {
                let now = clock::now();
                {
                    let mut g = MM.lock.lock();
                    g.matches.insert("ab1".into(), pl.clone());
                    g.started.insert("ab1".into());
                    g.departed.insert("ab1".into(), gone.clone());
                    g.clock.insert("ab1".into(), (left, 1000.0, false, now));
                    g.lives.insert("ab1".into(), (lv.0, lv.1, now));
                }
                TEAM_SWAP.lock().shift_remove("ab1");
                AB_NEXT.lock().insert("ab1".into(), now - 1.0);
                let _ = crate::log::take_captured();
                auto_balance_tick();
                let moved = TEAM_SWAP.lock().get("ab1").map(|m| m.len()).unwrap_or(0);
                (moved, crate::log::take_captured().join("; "))
            };
            AB_JOINED.lock().clear();
            let (m, lg) = run(900.0, (20, 18));
            let n0 = team_counts_in("ab1", &pl, &gone);
            check!(m == 1, format!("balance: early in the match one player moves (now {} v {}; {})", n0[0], n0[1], lg));
            let (m, lg) = run(400.0, (20, 18));
            check!(m == 0 && lg.contains("% done"), format!("balance: past half of the clock nobody moves ({})", lg));
            let (m, lg) = run(900.0, (9, 18));
            check!(m == 0 && lg.contains("% done"), format!("balance: past half of the lives nobody moves ({})", lg));
            let (m, lg) = run(700.0, (7, 0));
            check!(m == 0 && lg.contains("% done"), format!("balance: sudden death: nobody moves ({})", lg));
            MM.lock.lock().forget_locked("ab1");
            TEAM_SWAP.lock().shift_remove("ab1");
            for m in &sim[1..4] {
                PARTIES.invite_token(&sim[0], m);
                let _ = PARTIES.accept_token(m, &sim[0]);
            }
            let _ = crate::log::take_captured();
        }
        // 12-01 search page out of every lobby: a party member sees its own party, not the whole queue (strangers with team marks)
        if book_on() {
            reset(&who);
            let fr = searching_frame(Some(&sim[0]));
            let has = |t: &String| {
                let nm = get_name(t);
                !nm.is_empty() && fr.windows(nm.len()).any(|w| w == nm.as_bytes())
            };
            check!(
                sim[1..4].iter().all(|t| has(t)) && !sim[4..].iter().any(|t| has(t)) && !fr.windows(4).any(|w| w == b"[T1]" || w == b"[T2]"),
                "search page: out of a lobby, a party member lists its party only"
            );
        }
        // 12-06 PARTY GATE: the failures players hit, replayed. Party = Sim0 (lead) + Sim1..3; Sim4.. solos.
        if *PARTY_GATE && *MM_SIMPLE && book_on() {
            let party: Vec<String> = sim[0..4].to_vec();
            let eight: Vec<String> = sim[0..8].to_vec();
            let in_f = |f: &Formed, t: &String| f.as_ref().is_some_and(|(_, p)| p.contains(t));
            let whole_or_none = |f: &Formed, u: &[String]| u.iter().all(|t| in_f(f, t)) || u.iter().all(|t| !in_f(f, t));
            let forget = |f: &Formed| {
                if let Some((mid, _)) = f {
                    MM.lock.lock().forget_locked(mid);
                }
            };
            let links_down = |v: &[&String]| {
                *TEST_LINKS_DOWN.lock() = Some(v.iter().map(|t| (*t).clone()).collect());
            };
            let _ = crate::log::take_captured();
            // 1. a mate's game leaves the search page in the same second the full lobby would start
            reset(&eight);
            MM.dequeue_search(&sim[2]);
            let f = MM.try_form();
            check!(!party.iter().any(|t| in_f(&f, t)), "gate: a mate that left the search in the same second - nobody of the party starts");
            forget(&f);
            // 1b. its game keeps the session socket and sends keepalives (0x05 / 0x15) from the menu: still no search
            for _ in 0..3 {
                MM.poll(&sim[2]);
            }
            let f = MM.try_form();
            check!(!party.iter().any(|t| in_f(&f, t)), "gate: keepalives of a game off the search page do not make it count as searching");
            forget(&f);
            // 1c. it searches again: the whole party starts with the solos
            let f = MM.enqueue(&sim[2]);
            let f = if f.is_some() { f } else { MM.try_form() };
            if !(f.as_ref().is_some_and(|(_, p)| p.len() == 8) && party.iter().all(|t| in_f(&f, t))) {
                for l in crate::log::take_captured().iter().filter(|l| l.contains("LOBBY") || l.contains("MM-SIMPLE") || l.contains("PARTY")).rev().take(30).collect::<Vec<_>>().into_iter().rev() {
                    let _ = writeln!(out, "     | {}", l);
                }
            }
            check!(f.as_ref().is_some_and(|(_, p)| p.len() == 8) && party.iter().all(|t| in_f(&f, t)), "gate: the mate searches again - the whole party starts together");
            forget(&f);
            // 2. a mate's game crashed (no session link) while still listed as searching: no start for the party, the strangers keep their lobby
            reset(&eight);
            links_down(&[&sim[3]]);
            let f = MM.try_form();
            let lg = crate::log::take_captured().join("\n");
            check!(!party.iter().any(|t| in_f(&f, t)) && lg.contains("PARTY-GATE: new match refused") && lg.contains("no live session link"),
                "gate: a mate without a live link (crashed game) - the party does not start, logged");
            forget(&f);
            // 2b. back (restarted game, search page up again): the party starts
            links_down(&[]);
            reset(&eight);
            let f = MM.try_form();
            check!(party.iter().all(|t| in_f(&f, t)), "gate: the mate is back with a live link - the party starts together");
            forget(&f);
            // 3. a carried mate whose own game is not on the search page, even with a fresh carry (unready / not searching on its end)
            reset(&eight);
            MM.lock.lock().on_page.remove(&sim[1]);
            let refused = || GATE_REFUSED.lock().values().sum::<u64>();
            let r0 = refused();
            let f = MM.try_form();
            let lg = crate::log::take_captured().join("\n");
            check!(!party.iter().any(|t| in_f(&f, t)) && (lg.contains("not searching in its own game") || refused() > r0), "gate: a mate not searching on its own end - the party waits"); // (the refusal line is logged once per 30 s and reason)
            forget(&f);
            // 4. more searchers than seats with a party of 4, then of 3: the party is in the match whole or not at all
            reset(&sim[0..9].to_vec());
            let mut f = MM.try_form();
            if f.is_none() {
                f = MM.try_form();
            }
            check!(f.is_some() && whole_or_none(&f, &party), format!("gate: 9 searching, party of 4 - whole or none ({:?} players)", f.as_ref().map(|x| x.1.len())));
            forget(&f);
            PARTIES.leave(&sim[3]);
            let three: Vec<String> = sim[0..3].to_vec();
            reset(&sim[0..9].to_vec());
            let mut f = MM.try_form();
            if f.is_none() {
                f = MM.try_form();
            }
            check!(f.is_some() && whole_or_none(&f, &three), "gate: 9 searching, party of 3 - whole or none");
            forget(&f);
            // 5. join in progress: the party of 3 goes into a running match in one step, all on one team
            let g1: Vec<String> = sim[4..7].to_vec(); // (2 v 1: three free seats on the smaller team)
            let put_g1 = |pl: &Vec<String>| {
                let now = clock::now();
                let mut g = MM.lock.lock();
                g.matches.insert("g1".into(), pl.clone());
                g.formed.insert("g1".into(), now - 200.0);
                g.launched.insert("g1".into());
                g.started.insert("g1".into());
                g.started_t.insert("g1".into(), now - 150.0);
                g.clock.insert("g1".into(), (700.0, 900.0, false, now));
                g.lives.insert("g1".into(), (20, 20, now));
                for t in pl {
                    g.queue.shift_remove(t);
                    g.on_page.remove(t);
                }
                MATCH_MAP.lock().insert(key_of(pl), 1);
                DED.assign(match_sid(pl), &DED.regions[0]);
            };
            let old_q = |who: &[String]| {
                let now = clock::now();
                let mut g = MM.lock.lock();
                for t in who {
                    g.queue.insert(t.clone(), now - 500.0);
                }
            };
            reset(&three);
            put_g1(&g1);
            old_q(&three);
            let mut why = Vec::new();
            let r = MM.jip_join_party(&sim[0], &three[1..], &mut why, None);
            let ok = r.as_ref().is_some_and(|v| v.len() == 3 && v.iter().all(|x| x.1 == "g1") && v.iter().all(|x| team_of(x.2) == team_of(v[0].2)));
            if !ok {
                let _ = writeln!(out, "     jip party: {:?} why {}", r.as_ref().map(|v| v.iter().map(|x| (x.1.clone(), x.2)).collect::<Vec<_>>()), why.join("; "));
            }
            check!(ok, "gate: join in progress seats the party of 3 in one step, one team");
            MM.lock.lock().forget_locked("g1");
            // 5b. a mate leaves the search in the same second: nobody of the party is seated
            reset(&three);
            put_g1(&g1);
            old_q(&three);
            MM.dequeue_search(&three[2]);
            let mut why = Vec::new();
            let r = MM.jip_join_party(&sim[0], &three[1..], &mut why, None);
            let seated = MM.lock.lock().matches.get("g1").map(|p| three.iter().filter(|t| p.contains(*t)).count()).unwrap_or(9);
            check!(r.is_none() && seated == 0, format!("gate: join in progress, a mate left the search - nobody of the party seated ({})", why.join("; ")));
            MM.lock.lock().forget_locked("g1");
            // 5c. one member through the single-seat join (a second pass, an old caller): refused, its mates are not with it
            reset(&three);
            put_g1(&g1);
            old_q(&three);
            let mut why = Vec::new();
            let r = MM.jip_join(&sim[0], &mut why, 1, None, None);
            check!(r.is_none() && why.iter().any(|w| w.contains("party gate")), "gate: a single seat for a party member alone is refused");
            // (late join wrong map) a START built from an older list of a running match uses that match's map, never a new pick
            {
                let mut stale = g1.clone();
                stale.push(tok("StaleJoiner"));
                let before = *ROTATION.lock();
                check!(map_index(&stale) == 1 && *ROTATION.lock() == before && map_index(&g1[..2]) == 1, "jip map: a stale player list of a running match gets the match's map");
                MATCH_MAP.lock().shift_remove(&key_of(&stale));
            }
            MM.lock.lock().forget_locked("g1");
            // 6. party follow: the leader plays, a ready mate searching on its own end goes in; with a dead link it does not
            let lead_in: Vec<String> = vec![sim[0].clone(), sim[4].clone(), sim[5].clone(), sim[6].clone()];
            reset(&[sim[1].clone()]);
            put_g1(&lead_in);
            let _ = crate::log::take_captured();
            links_down(&[&sim[1]]);
            jip_pass();
            let lg = crate::log::take_captured().join("\n");
            let in_g1 = |t: &String| MM.lock.lock().matches.get("g1").is_some_and(|p| p.contains(t));
            check!(!in_g1(&sim[1]) && lg.contains("PARTY-GATE: party follow refused"), "gate: party follow - a mate without a live link is not seated");
            links_down(&[]);
            {
                let now = clock::now();
                let mut g = MM.lock.lock();
                g.own_seen.insert(sim[1].clone(), now);
                g.seen.insert(sim[1].clone(), now);
                g.on_page.insert(sim[1].clone());
            }
            jip_pass();
            let lg = crate::log::take_captured().join("\n");
            check!(in_g1(&sim[1]) && lg.contains("PARTY-FOLLOW:"), format!("gate: party follow - the searching mate joins its leader's match ({})", lg.lines().filter(|l| l.contains("PARTY")).collect::<Vec<_>>().join(" | ")));
            MM.lock.lock().forget_locked("g1");
            PARTIES.invite_token(&sim[0], &sim[3]);
            let _ = PARTIES.accept_token(&sim[3], &sim[0]);
            let _ = crate::log::take_captured();
            // 7. START-MATCH failed for a party mate (its game closed the socket in the same second): the match is called off before the
            // countdown, the mate leaves the queue, the rest search again; a failed solo does not call a match off
            reset(&eight);
            let f = MM.try_form();
            match &f {
                Some((mid, pl)) if party.iter().all(|t| pl.contains(t)) => {
                    check!(!start_backout(pl, &[sim[5].clone()]) && MM.lock.lock().matches.contains_key(mid), "start backout: a failed START for a solo does not call the match off");
                    let ok = start_backout(pl, &[sim[2].clone()]);
                    let lg = crate::log::take_captured().join("
");
                    let (gone, mate_q, rest_q) = {
                        let g = MM.lock.lock();
                        (!g.matches.contains_key(mid), g.queue.contains_key(&sim[2]), pl.iter().filter(|t| **t != sim[2]).all(|t| g.queue.contains_key(t)))
                    };
                    check!(ok && gone && !mate_q && rest_q && lg.contains("MATCH-ABORT start failed"), format!("start backout: a failed START for a party mate calls the match off, the rest search again ({} {} {} {})", ok, gone, mate_q, rest_q));
                    let f2 = MM.try_form();
                    check!(!f2.as_ref().is_some_and(|(_, p)| party.iter().any(|t| p.contains(t))), "start backout: the party does not start again without the mate");
                    forget(&f2);
                }
                _ => check!(false, "start backout: the full lobby with the party formed"),
            }
        }
        for t in &sim {
            PARTIES.leave(t);
        }
        *MM.lock.lock() = MMState::new();
        let _ = crate::log::take_captured();
    }
    // RECONNECT (rejoin.rs): the held spot, the offer, back into the own slot, LEAVE MATCH, the time running out, the kept totals
    {
        let rj: Vec<String> = (0..6).map(|i| tok(&format!("Rj{}", i))).collect();
        let pl: Vec<String> = rj[0..4].to_vec();
        let (a, stranger) = (rj[2].clone(), rj[5].clone());
        {
            let mut w = WORLD.lock();
            w.online = rj.clone();
            for (i, t) in rj.iter().enumerate() {
                w.names.insert(t.clone(), format!("Rj{}", i));
            }
        }
        let caps = |t: &str| {
            let mut p = vec![1u8, 1, 0];
            p.extend_from_slice(&50u16.to_le_bytes());
            p.push(0);
            DED.caps_report(t, &p);
        };
        for t in &rj {
            PARTIES.leave(t);
            caps(t);
        }
        let arm = || {
            HOLDS.lock().clear();
            REJOIN_GO.lock().clear();
            ABORT_AWARDED.lock().remove("rj");
            let now = clock::now();
            let mut s = MMState::new();
            s.matches.insert("rj".into(), pl.clone());
            s.formed.insert("rj".into(), now - 300.0);
            s.started.insert("rj".into());
            s.launched.insert("rj".into());
            s.started_t.insert("rj".into(), now - 300.0);
            s.clock.insert("rj".into(), (600.0, 900.0, false, now));
            s.lives.insert("rj".into(), (15, 12, now));
            *MM.lock.lock() = s;
            MATCH_MAP.lock().insert(key_of(&pl), 3);
            DED.assign(match_sid(&pl), &DED.regions[0]);
            let _ = crate::log::take_captured();
        };
        let ask = |t: &str, sub: u8, flags: u8, nonce: u32| {
            let mut p = t.as_bytes().to_vec();
            p.push(sub);
            p.push(flags);
            p.extend_from_slice(&nonce.to_le_bytes());
            rejoin_op(&p, "10.9.9.9").map(|f| f[3..].to_vec()).unwrap_or_default()
        };
        let old = || {
            for x in MM.lock.lock().departed_t.values_mut() {
                *x -= 60.0;
            }
        };
        arm();
        check!(ask(&a, 0, 4, 0) == vec![3], "rejoin: no offer for a player in its match");
        leave_running_match(&a, "session lost (selftest)");
        old();
        let o = ask(&a, 0, 4, 0);
        check!(rejoin_held(&a, "rj") && rejoin_waiting("rj") && o.len() == 21 && o[0] == 1, "rejoin: a lost connection holds the spot and the game is offered it");
        let n = if o.len() == 21 { u32::from_le_bytes([o[1], o[2], o[3], o[4]]) } else { 0 };
        check!(
            o.len() == 21 && o[9] == 3 && o[10] == 0 && u16::from_le_bytes([o[11], o[12]]) > 590 && o[13] == 15 && o[14] == 12 && o[20] == 0 && u16::from_le_bytes([o[5], o[6]]) > 850,
            "rejoin: the offer has the map, mode, clock, lives, team and the time left"
        );
        let (dep, plx) = {
            let g = MM.lock.lock();
            (g.departed.get("rj").cloned().unwrap_or_default(), g.matches["rj"].clone())
        };
        check!(rejoin_held_slots("rj", &plx, &dep, &stranger) == vec![2] && rejoin_held_slots("rj", &plx, &dep, &a).is_empty(), "rejoin: the slot is held for its own player only");
        MM.lock.lock().queue.insert(stranger.clone(), clock::now() - 500.0);
        let mut why = Vec::new();
        let j = MM.jip_join(&stranger, &mut why, 1, None, None);
        if j.as_ref().is_none_or(|x| x.1 == 2) {
            let _ = writeln!(out, "     join {:?} why {:?}", j.as_ref().map(|x| x.1), why);
        }
        check!(j.as_ref().is_some_and(|x| x.1 != 2), "rejoin: a stranger joining gets another slot");
        check!(ask(&a, 1, 0, n ^ 2) == vec![2, 0], "rejoin: RECONNECT with a wrong ticket is refused");
        check!(ask(&a, 1, 0, n) == vec![2, 1] && REJOIN_GO.lock().contains_key(&a), "rejoin: RECONNECT with the ticket is taken");
        check!(rejoin_search(&a) && !rejoin_search(&stranger), "rejoin: its search goes to its match, nobody else's does");
        let mut why = Vec::new();
        let j = MM.jip_join_x(&a, &mut why, 1, Some("rj"), None, Some(*REJOIN_MIN_LEFT), true);
        if j.is_none() {
            let _ = writeln!(out, "     why {:?}", why);
        }
        check!(j.as_ref().is_some_and(|x| x.1 == 2) && !MM.lock.lock().queue.contains_key(&a) && JIP_BACK.lock().contains_key(&a), "rejoin: back into its own slot, out of the queue");
        rejoin_tick();
        check!(!HOLDS.lock().contains_key(&a) && !REJOIN_GO.lock().contains_key(&a), "rejoin: a player in a match has no hold");
        // a leave op alone waits for the game's own word
        arm();
        leave_running_match(&a, "left (0x02)");
        check!(rejoin_held(&a, "rj") && !rejoin_waiting("rj") && ask(&a, 0, 4, 0) == vec![0], "rejoin: a leave op alone is no offer");
        check!(ask(&a, 0, 1, 0).first() == Some(&1) && rejoin_waiting("rj"), "rejoin: the game says its connection was lost - held");
        let n = HOLDS.lock().get(&a).map(|h| h.nonce).unwrap_or(0);
        let key = (a.clone(), "rj".to_string());
        CLAN_EXCUSED.lock().insert(key.clone());
        check!(ask(&a, 2, 0, n) == vec![2, 1] && !HOLDS.lock().contains_key(&a) && CLAN_QUITTERS.lock().contains(&key) && !CLAN_EXCUSED.lock().contains(&key), "rejoin: LEAVE MATCH counts as a leave");
        CLAN_QUITTERS.lock().remove(&key);
        // a button press: no word, the short hold runs out
        arm();
        leave_running_match(&a, "left (0x02)");
        if let Some(h) = HOLDS.lock().get_mut(&a) {
            h.until = clock::now() - 1.0;
        }
        rejoin_tick();
        check!(HOLDS.lock().is_empty() && ask(&a, 0, 1, 0) == vec![0], "rejoin: a plain leave has no way back");
        // a restarted game inside the re-attach window (the match still lists it as playing)
        arm();
        check!(ask(&a, 0, 2, 0).first() == Some(&1) && !MM.in_match(&a), "rejoin: a freshly started game whose match still lists it is offered its spot");
        // 1 v 1: the match waits for the lost player, and ends once the hold is over
        arm();
        MM.lock.lock().departed.insert("rj".into(), [pl[0].clone(), pl[3].clone()].into_iter().collect());
        leave_running_match(&a, "session lost (selftest)");
        let lg = crate::log::take_captured().join("\n");
        check!(lg.contains("ABORT-HOLD") && !MM.lock.lock().ended.contains("rj"), "rejoin: one player left - the match waits for the held one");
        if let Some(h) = HOLDS.lock().get_mut(&a) {
            h.until = clock::now() - 1.0;
        }
        rejoin_tick();
        let lg = crate::log::take_captured().join("\n");
        check!(HOLDS.lock().is_empty() && lg.contains("a held spot ran out"), "rejoin: the hold is over - the match ends for the player left");
        // too late to reconnect
        arm();
        MM.lock.lock().clock.insert("rj".into(), (*REJOIN_MIN_LEFT - 5.0, 900.0, false, clock::now()));
        leave_running_match(&a, "session lost (selftest)");
        check!(ask(&a, 0, 2, 0) == vec![0], "rejoin: no offer in the last seconds of a match");
        // 1 v 1, a leave op of a game that sends its totals: the wait for its word, then the end
        arm();
        MM.lock.lock().departed.insert("rj".into(), [pl[0].clone(), pl[3].clone()].into_iter().collect());
        keep_take(&a, Some("rj"), &[0xB5, 3, 7, 8, 9]);
        leave_running_match(&a, "left (0x02)");
        let lg = crate::log::take_captured().join("\n");
        check!(lg.contains("ABORT-HOLD") && rejoin_waiting_solo("rj") && !rejoin_waiting("rj"), "rejoin: one player left after a leave op - a short wait for the game's word");
        if let Some(h) = HOLDS.lock().get_mut(&a) {
            h.solo = clock::now() - 1.0;
        }
        rejoin_tick();
        check!(crate::log::take_captured().join("\n").contains("a held spot ran out"), "rejoin: no word - the match ends for the player left");
        // 1 v 1, the lost player turns up in another match: the one left is not kept waiting
        arm();
        MM.lock.lock().departed.insert("rj".into(), [pl[0].clone(), pl[3].clone()].into_iter().collect());
        leave_running_match(&a, "session lost (selftest)");
        MM.lock.lock().matches.insert("rk".into(), vec![a.clone()]);
        let _ = crate::log::take_captured();
        rejoin_tick();
        check!(HOLDS.lock().is_empty() && crate::log::take_captured().join("\n").contains("a held spot ran out"), "rejoin: the lost player is in another match - the match ends for the player left");
        // a token alone takes nobody out of its match: the game there still polls
        arm();
        keep_take(&a, Some("rj"), &[0xB5, 3, 7, 8, 9]);
        check!(ask(&a, 0, 1, 0) == vec![0] && MM.in_match(&a), "rejoin: a stranger's word does not take a playing player out");
        // a closed window, then RECONNECT: no quitter any more
        arm();
        LAST_POLL.lock().clear();
        CLAN_QUITTERS.lock().insert(key.clone());
        CLAN_CLOSE_DROPS.lock().insert(key.clone());
        back_in(&a, "rj");
        check!(
            !CLAN_QUITTERS.lock().contains(&key) && !CLAN_CLOSE_DROPS.lock().contains(&key) && CLAN_REJOINED.lock().contains_key(&key),
            "rejoin: back in the match - the closed window is no leave, the next report is a second half"
        );
        CLAN_REJOINED.lock().remove(&key);
        // the totals say whether their clan report is here
        keep_take(&a, Some("rj"), &[0xB5, 1, 5]);
        check!(keep_give(&a, Some("rj")) == vec![0xB5, 1, 5, 0], "rejoin: no clan report since the totals");
        CLAN_REP_T.lock().insert(a.clone(), ("rj".into(), clock::now()));
        check!(keep_give(&a, Some("rj")) == vec![0xB5, 1, 5, 1], "rejoin: the clan report of the totals is here");
        CLAN_REP_T.lock().clear();
        REJOIN_KEEP.lock().clear();
        // removed by the server: no hold
        arm();
        leave_running_match(&a, "banned");
        check!(HOLDS.lock().is_empty(), "rejoin: a removed player has no hold");
        // the kept totals
        arm();
        check!(
            keep_take(&a, Some("rj"), &[0xB5, 3, 7, 8, 9]) && keep_give(&a, Some("rj")) == vec![0xB5, 3, 7, 8, 9, 0] && keep_give(&a, Some("other")).is_empty(),
            "rejoin: the totals are given back in the same match only"
        );
        check!(
            keep_take(&a, None, &[0xB5, 1, 1]) && keep_give(&a, Some("rj")).len() == 6 && !keep_take(&a, Some("rj"), &[0xA7, 1, 1]) && keep_take(&a, Some("rj"), &[0xB5, 9, 1]) && keep_give(&a, Some("rj")).len() == 6,
            "rejoin: a short or foreign totals block changes nothing"
        );
        MM.lock.lock().ended.insert("rj".into());
        rejoin_tick();
        check!(REJOIN_KEEP.lock().is_empty(), "rejoin: the totals are gone with the match");
        HOLDS.lock().clear();
        REJOIN_GO.lock().clear();
        *MM.lock.lock() = MMState::new();
        let _ = crate::log::take_captured();
    }
    {
        // A dropped link, as seen live: the game sends its leave (0x02, logged as a deliberate leave first), then its report with flag 4
        // (own link lost) and earned parts. The day must not be booked: no day, nothing drawn, no penalty (CLAN_DROP_NODAY).
        let f = tok("dropday");
        let mid = "dd01";
        let key = (f.clone(), mid.to_string());
        CLAN_EXCUSED.lock().remove(&key);
        CLAN_EXCUSE_WHY.lock().remove(&key);
        CLAN_LINK_EXCUSES.lock().remove(&f);
        let _ = crate::log::take_captured();
        CLAN_PENDING.lock().insert(f.clone(), (mid.to_string(), 132, 4, indexmap::IndexMap::new()));
        let r = clan_finalize(&f);
        let lg = crate::log::take_captured().join("\n");
        check!(
            r.is_ok() && lg.contains("excused (its own link was lost (report flag 4)) - dropped connection: no day") && !lg.contains("parts count, deficit forgiven"),
            "clan: a dropped link after a leave op books no day"
        );
        if !lg.contains("dropped connection: no day") {
            let _ = writeln!(out, "     log {}", lg.replace('\n', " | "));
        }
        CLAN_EXCUSED.lock().remove(&key);
        CLAN_EXCUSE_WHY.lock().remove(&key);
        CLAN_LINK_EXCUSES.lock().remove(&f);
        CLAN_DONE.lock().remove(&f);
    }
    {
        // Members can invite their own friends while the party is open (the default); the leader can close it (S_POPEN).
        let (l, m, x, y) = (tok("pinv-l"), tok("pinv-m"), tok("pinv-x"), tok("pinv-y"));
        for t in [&l, &m, &x, &y] {
            PARTIES.leave(t);
        }
        PARTIES.invite_token(&l, &m);
        let _ = PARTIES.accept_token(&m, &l);
        check!(PARTIES.is_open(&m), "party: a new party lets members invite");
        check!(PARTIES.invite_token(&m, &x).is_none() && PARTIES.accept_token(&x, &m).is_ok() && PARTIES.pid(&x) == PARTIES.pid(&l),
               "party: a member's friend joins the leader's party");
        check!(PARTIES.set_open(&m, false) == Some("notleader") && PARTIES.is_open(&m), "party: only the leader closes member invites");
        check!(PARTIES.set_open(&l, false).is_none() && !PARTIES.is_open(&x), "party: the leader closes member invites");
        check!(PARTIES.invite_token(&m, &y) == Some("notleader") && PARTIES.invite_token(&l, &y).is_none(), "party: closed = only the leader invites");
        let _ = PARTIES.set_open(&l, true);
        PARTIES.invite_token(&m, &y);
        let _ = PARTIES.set_open(&l, false);
        check!(PARTIES.accept_token(&y, &m) == Err("expired"), "party: a member's invite dies when the leader closes the party");
        for t in [&l, &m, &x, &y] {
            PARTIES.leave(t);
        }
    }
    {
        // PARTY SETTINGS: join mode (ask to join by default, open, invite only), the party REGION lock, auto-ready.
        let (l, m, a, b, c) = (tok("pset-l"), tok("pset-m"), tok("pset-a"), tok("pset-b"), tok("pset-c"));
        for t in [&l, &m, &a, &b, &c] {
            PARTIES.leave(t);
        }
        PARTIES.invite_token(&l, &m);
        let _ = PARTIES.accept_token(&m, &l);
        check!(PARTIES.settings(&m) == crate::social::PSet::default() && PARTIES.settings(&m).join == 1, "pset: a new party asks to join, region from the leader, no auto-ready");
        check!(PARTIES.ask(&a, &m) == Ok(false) && PARTIES.pid(&a).is_none(), "pset: asking to join waits for an answer");
        check!(PARTIES.asks_for(&l).iter().any(|x| x.0 == a) && PARTIES.asked_pids(&a).contains(&PARTIES.pid(&l).unwrap_or_default()), "pset: the leader sees the request");
        check!(PARTIES.answer(&l, &a, true).is_none() && PARTIES.pid(&a) == PARTIES.pid(&l) && PARTIES.asks_for(&l).is_empty(), "pset: a yes lets the friend in");
        let _ = PARTIES.ask(&b, &m);
        check!(PARTIES.answer(&l, &b, false).is_none() && PARTIES.pid(&b).is_none() && PARTIES.answer(&l, &b, true) == Some("expired"), "pset: a no drops the request");
        check!(PARTIES.set_opt(&m, "join", "0") == Some("notleader") && PARTIES.set_opt(&l, "join", "9") == Some("badarg"), "pset: only the leader, only known values");
        check!(PARTIES.set_opt(&l, "join", "0").is_none() && PARTIES.ask(&b, &m) == Ok(true) && PARTIES.pid(&b) == PARTIES.pid(&l), "pset: an open party takes a friend at once");
        let _ = PARTIES.set_opt(&l, "join", "2");
        check!(PARTIES.ask(&c, &m) == Err("closed"), "pset: invite only refuses a request");
        check!(PARTIES.ask(&c, &l) == Err("closed") && PARTIES.ask(&c, &a) == Err("closed"), "pset: invite only through any member");
        let _ = PARTIES.set_opt(&l, "join", "1");
        check!(PARTIES.ask(&c, &m) == Err("full"), "pset: a full party refuses a request");
        check!(PARTIES.region_code(&m).is_none() && PARTIES.set_opt(&l, "region", "EU").is_none() && PARTIES.region_code(&b) == Some(2) && DED.pref_of(&b) == Some("EU"),
               "pset: the party region locks every member");
        check!(PARTIES.set_opt(&l, "region", "ANY").is_none() && DED.pref_of(&m).is_none() && PARTIES.set_opt(&l, "region", "XX") == Some("badarg"), "pset: region ANY unlocks");
        let _ = PARTIES.set_opt(&l, "region", "");
        let _ = PARTIES.set_ready(&m, false);
        check!(PARTIES.auto_ready(&l).is_empty() && !PARTIES.is_ready(&m), "pset: no auto-ready by default");
        let _ = PARTIES.set_opt(&l, "auto", "1");
        check!(PARTIES.auto_ready(&m).is_empty() && PARTIES.auto_ready(&l).contains(&m) && PARTIES.is_ready(&m), "pset: auto-ready readies members on the leader's search");
        let ex = PARTIES.export();
        check!(ex["pset"][PARTIES.pid(&l).unwrap_or_default()]["auto"] == serde_json::json!(true), "pset: settings are saved with the parties");
        PARTIES.leave(&l);
        check!(PARTIES.pid(&m).is_none() && !PARTIES.any_region(), "pset: a disbanded party forgets its settings");
        for t in [&l, &m, &a, &b, &c] {
            PARTIES.leave(t);
        }
    }
    DED.stop_links();
    WORLD_ON.store(false, std::sync::atomic::Ordering::Relaxed);
    let _ = writeln!(out, "{} checks, {} FAIL(s)", n, fails);
    if fails == 0 {
        0
    } else {
        1
    }
}
