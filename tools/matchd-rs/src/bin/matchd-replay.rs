//! matchd-replay: play a match recording (.t2rr, rec.rs) into one game client on this PC, as a local match server.
//!
//!   matchd-replay info <file.t2rr> [--json]           facts: map, mode, length, players, bytes per kind (--json: one object with the
//!                                                     roster and the timeline marks, replay::info_json, for the fra1 pull job)
//!   matchd-replay log <file.t2rr>                     matchd's own log lines for the match (K_LOG), "mm:ss.s line"
//!   matchd-replay play <file.t2rr> [options]          serve it (see replay.rs)
//!     --bind ADDR        UDP + control address (default 0.0.0.0; the client is pointed at this PC's LAN address)
//!     --udp PORT         game port (default 7001), the client's relay port
//!     --ctl PORT         daemon control port (default 7003): a local daemon-rs with T2R_DEDICATED=2 and
//!                        T2R_REGIONS=loc=<lan ip>:<udp>:<ctl> forms the reviewer's one-player match against this hub
//!     --cmd PORT         replay command port (default 7004, UDP text: pause | play | toggle | seek S | skip +-S | speed X |
//!                        scrub R | scrub end | status; scrub = frame mode at R recording s per wall s, negative = backwards)
//!     --slot N           the reviewer's slot (default: the lowest slot the recording does not use)
//!     --team T           the reviewer's team (default 0)
//!     --secret S         control secret (default env T2R_MATCHD_SECRET, else "replay")
//!     --start S          start at S seconds
//!     --wait             start paused until the first "play"
//!     --idle-exit S      quit when no reviewer packet came for S seconds (0 = never; the ext's local replays use 20)
//!     --ctl 0            no daemon control port (a replay the ext starts on its own)
//!   matchd-replay frames <file.t2rr>                  test: decode every recorded State as frame mode does (scrub.rs) and check
//!                                                     each frame's list and self-contained body
//!   matchd-replay mkcap <hub.t2rr> <out.t2rr> --slot N [--packed]
//!                                                     test: what player N's client would have recorded (its downlink from a live
//!                                                     match fed with the recording + its own uplink), as a client capture
//!   matchd-replay compare <a.t2rr> <b.t2rr> [--slot N] play both offline into the same reviewer slot and compare the players'
//!                                                     positions the reviewer gets, second by second
//!
//! A file is a hub recording (version 1) or a client capture (version 2, cap.rs; imported on load, import.rs).
//!
//! The playback clock starts when the reviewer's client says Hello (it loads the level first).

use matchd::json::{self, Json};
use matchd::log::Log;
use matchd::replay::{info, info_json, Replay};
use matchd::wire as W;
use std::io::{BufRead, BufReader, ErrorKind, Write};
use std::net::{SocketAddr, TcpListener, TcpStream, UdpSocket};
use std::sync::mpsc;
use std::time::{Duration, Instant};

fn arg_val(args: &[String], k: &str) -> Option<String> {
    args.iter().position(|a| a == k).and_then(|i| args.get(i + 1)).cloned()
}

fn main() {
    let args: Vec<String> = std::env::args().collect();
    let (Some(verb), Some(path)) = (args.get(1), args.get(2)) else {
        eprintln!("usage: matchd-replay info|log|play <file.t2rr> [--json] [--bind A] [--udp P] [--ctl P] [--cmd P] [--slot N] [--team T] [--start S] [--wait]");
        std::process::exit(2);
    };
    let bytes = std::fs::read(path).unwrap_or_else(|e| {
        eprintln!("{}: {}", path, e);
        std::process::exit(2);
    });
    match verb.as_str() {
        "info" if args.iter().any(|a| a == "--json") => match info_json(&bytes) {
            Ok(j) => println!("{}", j.dump()),
            Err(e) => {
                eprintln!("{}", e);
                std::process::exit(1);
            }
        },
        "info" => print_info(&bytes),
        "log" => print_log(&bytes),
        "play" => play(&bytes, &args),
        "mkcap" => mkcap(&bytes, &args),
        "compare" => compare(&bytes, &args),
        "frames" => frames_check(&bytes),
        "pace" => pace_check(&bytes, &args),
        _ => {
            eprintln!("unknown command '{}'", verb);
            std::process::exit(2);
        }
    }
}

fn print_info(bytes: &[u8]) {
    let recs = matchd::import::load_any(bytes).unwrap_or_else(|e| {
        eprintln!("{}", e);
        std::process::exit(1);
    });
    let inf = info(&recs).unwrap_or_else(|e| {
        eprintln!("{}", e);
        std::process::exit(1);
    });
    let m = &inf.meta;
    println!("match {:08x} gen {:08x}  map {}  mode '{}'  recorded {:.1} s  ({} bytes, {:.1} MB per hour)", m.sid, m.gen as u32, m.map, m.mode, inf.dur_s, bytes.len(), bytes.len() as f64 / inf.dur_s.max(1.0) * 3600.0 / 1e6);
    println!("ended: {}", inf.ended.as_deref().unwrap_or("(no END record: cut short)"));
    for (s, (n, b, t0, t1, name)) in &inf.slots {
        println!("  slot {} '{}': {} packets, {} bytes, {:.1}..{:.1} s ({:.0} B/s)", s, name, n, b, t0, t1, *b as f64 / (t1 - t0).max(1.0));
    }
    for (k, (n, b)) in &inf.kinds {
        let name = match *k {
            1 => "META",
            2 => "UP",
            3 => "SRV",
            4 => "CTL",
            5 => "END",
            6 => "LOG",
            _ => "?",
        };
        println!("  {:5} {} records, {} bytes", name, n, b);
    }
    let ev: Vec<String> = inf.srv_events.iter().map(|(t, n)| format!("0x{:02x} x{}", t, n)).collect();
    println!("  server events: {}", ev.join(", "));
}

/// test: decode every recorded State as frame mode does (scrub.rs) and check it
fn frames_check(bytes: &[u8]) {
    let recs = matchd::import::load_any(bytes).unwrap_or_else(|e| {
        eprintln!("{}", e);
        std::process::exit(1);
    });
    let t0 = std::time::Instant::now();
    let f = matchd::scrub::Frames::build(&recs, &|_| true);
    let built = t0.elapsed().as_secs_f64();
    println!("{:?}  ({:.2} s)", f.stats, built);
    for (s, v) in f.slots.iter().enumerate().filter(|(_, v)| !v.is_empty()) {
        println!("  slot {}: {} frames, {:.1}..{:.1} s", s, v.len(), v[0].t_ms as f64 / 1000.0, v[v.len() - 1].t_ms as f64 / 1000.0);
    }
    // spacing of the lists each slot showed: by arrival at the recorder (what playback used to stamp) and by the sender's own clock
    // (what it stamps now); a puppet looks stepped when arrival gaps bunch (many < 8 ms next to many > 50 ms)
    for (s, v) in f.slots.iter().enumerate().filter(|(_, v)| v.len() > 2) {
        let (mut arr, mut snd) = (Vec::new(), Vec::new());
        let mut last: Option<(u32, u32)> = None;
        for fr in v.iter().filter(|fr| fr.ms != 0) {
            if let Some((lt, lm)) = last {
                if fr.ms != lm {
                    arr.push(fr.t_ms.wrapping_sub(lt) as i32);
                    snd.push(fr.ms.wrapping_sub(lm) as i32);
                }
            }
            if last.map_or(true, |(_, lm)| fr.ms != lm) {
                last = Some((fr.t_ms, fr.ms));
            }
        }
        let desc = |g: &mut Vec<i32>| {
            if g.is_empty() {
                return String::from("-");
            }
            g.sort_unstable();
            let q = |p: f64| g[((g.len() - 1) as f64 * p) as usize];
            let short = g.iter().filter(|&&x| x < 8).count() as f64 * 100.0 / g.len() as f64;
            let long = g.iter().filter(|&&x| x > 50).count() as f64 * 100.0 / g.len() as f64;
            format!("p10 {} p50 {} p90 {} max {} ms, <8 ms {:.0}%, >50 ms {:.0}%", q(0.1), q(0.5), q(0.9), g[g.len() - 1], short, long)
        };
        println!("  slot {} new lists {}: arrival {} | sender clock {}", s, arr.len(), desc(&mut arr), desc(&mut snd));
    }
    // how often a new list is the same as the one before (a sender whose pose changed only every other State steps at half rate)
    for (s, v) in f.slots.iter().enumerate().filter(|(_, v)| v.len() > 2) {
        let (mut same, mut tot, mut run, mut runs2) = (0u64, 0u64, 0u32, 0u64);
        let mut prev: Option<Vec<u32>> = None;
        for i in 0..v.len() {
            let Some((l, _, _)) = f.list(&recs, s as u8, i) else { continue };
            tot += 1;
            if prev.as_ref() == Some(&l) {
                same += 1;
                run += 1;
            } else {
                if run >= 1 {
                    runs2 += 1;
                }
                run = 0;
            }
            prev = Some(l);
        }
        println!("  slot {} lists {}: same as the one before {} ({:.0}%), held runs {}", s, tot, same, same as f64 * 100.0 / tot.max(1) as f64, runs2);
    }
    let (n, bad, bb, big) = f.verify(&recs);
    println!("verify: {} frames, {} list mismatches, {} bad bodies, largest body {} B  ({:.2} s)", n, bad, bb, big, t0.elapsed().as_secs_f64() - built);
    if bad > 0 || bb > 0 {
        std::process::exit(1);
    }
}

/// test: play `span` recording seconds from `from` at `speed` in simulated time and measure what the reviewer's client has to buffer: how
/// late each new pose arrives against its own clock (the client's least-delay rule over 4 s), and the step of that clock in wall ms
fn pace_check(bytes: &[u8], args: &[String]) {
    let num = |k: &str, d: f64| arg_val(args, k).and_then(|v| v.parse::<f64>().ok()).unwrap_or(d);
    let (speed, from, span) = (num("--speed", 1.0), num("--from", 120.0), num("--span", 30.0));
    let slot = arg_val(args, "--slot").and_then(|v| v.parse::<u8>().ok());
    let mut rp = Replay::load(bytes, slot, 0, Log::Null).unwrap_or_else(|e| {
        eprintln!("{}", e);
        std::process::exit(1);
    });
    let mut body = b"REVIEWER".to_vec();
    body.resize(64, 0);
    rp.reviewer_packet(&W::packet_v(W::HELLO, 0, 1, W::PROTO_NETPACK, &body), 1000.0);
    rp.step(0.01, 1000.0);
    rp.seek(from, 1000.0);
    rp.command(&format!("speed {}", speed), 1000.0);
    rp.out.clear();
    let sp = rp.spectator;
    let mut seen: std::collections::BTreeMap<u8, Vec<(f64, f64)>> = Default::default();
    let mut kinds: std::collections::BTreeMap<u8, u32> = Default::default();
    let n = (span / speed * 1000.0) as u64;
    let clicks = args.iter().any(|a| a == "--clicks"); // a speed change, pause, skip or scrub every 700 ms
    for k in 1..=n {
        let now = 1000.0 + k as f64 / 1000.0;
        if k % 1000 == 1 {
            rp.reviewer_packet(&W::packet_v(W::HELLO, 0, 1, W::PROTO_NETPACK, &body), now); // the reviewer's link stays alive
        }
        if clicks && k % 700 == 0 {
            const C: [&str; 10] = ["speed 0.5", "speed 1", "toggle", "toggle", "speed 0.25", "skip 5", "speed 1", "scrub -1", "scrub end", "play"];
            rp.command(C[(k / 700) as usize % C.len()], now);
        }
        rp.step(0.001, now);
        rp.flush_due(now);
        if k % 16 == 0 {
            rp.tick(now);
        }
        let mut states: Vec<(u8, Vec<u8>)> = Vec::new();
        for pkt in rp.out.drain(..) {
            let Some((_, ptype, sender, _)) = W::parse_header(&pkt) else { continue };
            *kinds.entry(ptype).or_insert(0u32) += 1;
            let body = &pkt[W::HDR_LEN..];
            match ptype {
                W::STATE => states.push((sender, body.to_vec())),
                W::BUNDLE => states.extend(matchd::wire_s3::bundle_parse(body).into_iter().map(|(s, _, b)| (s, b))),
                _ => {}
            }
        }
        for (sender, b) in states {
            let Some(p) = matchd::wire_s3::parse(&b) else { continue };
            if p.a_len < 10 {
                continue;
            }
            let s = &b[p.a_off..p.a_off + p.a_len];
            let ms = (u16::from_le_bytes([s[1], s[2]]) as u32 | (u16::from_le_bytes([s[8], s[9]]) as u32) << 16) as f64;
            let v = seen.entry(sender).or_default();
            if v.last().map_or(true, |l| ms > l.1) {
                v.push((k as f64, ms));
            }
        }
    }
    println!("spectator {} cursor {:.2} paused {} players {:?} packets {:?}", sp, rp.cursor, rp.paused, seen.iter().map(|(s, v)| (*s, v.len())).collect::<Vec<_>>(), kinds);
    for (s, v) in &seen {
        let mut late: Vec<f64> = Vec::new();
        for (i, x) in v.iter().enumerate().filter(|(_, x)| x.0 > 4000.0 / speed.max(1.0)) {
            let best = v[..=i].iter().rev().take_while(|y| x.0 - y.0 < 4000.0).map(|y| y.1 - y.0).fold(f64::MIN, f64::max);
            late.push(best - (x.1 - x.0));
        }
        if late.len() < 10 {
            continue;
        }
        late.sort_by(|a, b| a.partial_cmp(b).unwrap());
        let q = |p: f64| late[((late.len() - 1) as f64 * p) as usize];
        let step = (v[v.len() - 1].1 - v[0].1) / (v.len() - 1) as f64;
        println!("  slot {} x{}: {} poses, clock step {:.1} ms, clock/wall {:.3}, late p50 {:.0} p95 {:.0} max {:.0} ms", s, speed, v.len(), step, (v[v.len() - 1].1 - v[0].1) / (v[v.len() - 1].0 - v[0].0), q(0.5), q(0.95), q(1.0));
    }
}

fn print_log(bytes: &[u8]) {
    let recs = matchd::import::load_any(bytes).unwrap_or_else(|e| {
        eprintln!("{}", e);
        std::process::exit(1);
    });
    let inf = info(&recs).unwrap_or_else(|e| {
        eprintln!("{}", e);
        std::process::exit(1);
    });
    let mut o = std::io::stdout().lock();
    for (t, l) in &inf.log {
        let _ = writeln!(o, "{:02}:{:04.1} {}", (*t as u64) / 60, t % 60.0, l);
    }
}

enum Ctl {
    Req(Json, TcpStream),
}

fn control_thread(listener: TcpListener, secret: String, tx: mpsc::Sender<Ctl>) {
    for s in listener.incoming().flatten() {
        let (tx, secret) = (tx.clone(), secret.clone());
        std::thread::spawn(move || {
            let Ok(rd) = s.try_clone() else { return };
            let mut rd = BufReader::new(rd);
            let mut first = String::new();
            if rd.read_line(&mut first).unwrap_or(0) == 0 {
                return;
            }
            let ok = json::parse(first.trim()).ok().and_then(|j| j.get("auth").map(|a| a.as_string())).map_or(false, |a| a == secret);
            if !ok {
                return;
            }
            loop {
                let mut line = String::new();
                match rd.read_line(&mut line) {
                    Ok(0) | Err(_) => break,
                    Ok(_) => {
                        if let Ok(j) = json::parse(line.trim()) {
                            let Ok(w) = s.try_clone() else { break };
                            if tx.send(Ctl::Req(j, w)).is_err() {
                                break;
                            }
                        }
                    }
                }
            }
        });
    }
}

/// 1 ms system timer while the hub plays: its socket read times out after 1 ms, which Windows rounds up to the 15.6 ms default tick,
/// so packets went out on a 15.6 ms grid (two lists in one tick, none in the next). ntdll, not winmm: the hub runs from the game
/// folder, where winmm.dll is the mod itself.
#[cfg(windows)]
fn fine_timer() {
    #[link(name = "ntdll")]
    extern "system" {
        fn NtSetTimerResolution(want: u32, set: u8, cur: *mut u32) -> i32;
    }
    let mut cur = 0u32;
    unsafe { NtSetTimerResolution(10_000, 1, &mut cur) };
}

#[cfg(not(windows))]
fn fine_timer() {}

fn play(bytes: &[u8], args: &[String]) {
    let log = Log::Stdout;
    fine_timer();
    let bind = arg_val(args, "--bind").unwrap_or_else(|| "0.0.0.0".into());
    let udp: u16 = arg_val(args, "--udp").and_then(|v| v.parse().ok()).unwrap_or(7001);
    let ctl: u16 = arg_val(args, "--ctl").and_then(|v| v.parse().ok()).unwrap_or(7003);
    let cmdp: u16 = arg_val(args, "--cmd").and_then(|v| v.parse().ok()).unwrap_or(7004);
    let slot = arg_val(args, "--slot").and_then(|v| v.parse::<u8>().ok());
    let team = arg_val(args, "--team").and_then(|v| v.parse::<i64>().ok()).unwrap_or(0);
    let start = arg_val(args, "--start").and_then(|v| v.parse::<f64>().ok()).unwrap_or(0.0);
    let idle_exit = arg_val(args, "--idle-exit").and_then(|v| v.parse::<f64>().ok()).unwrap_or(0.0);
    let secret = arg_val(args, "--secret").or_else(|| std::env::var("T2R_MATCHD_SECRET").ok()).unwrap_or_else(|| "replay".into());
    let mut rp = Replay::load(bytes, slot, team, log.clone()).unwrap_or_else(|e| {
        eprintln!("{}", e);
        std::process::exit(1);
    });
    if args.iter().any(|a| a == "--wait") {
        rp.paused = true;
    }
    log.line(&format!(
        "replay: match {:08x}, map {}, mode '{}', {:.1} s; reviewer slot {}{}; udp {}:{}, control {}, commands {}",
        rp.meta.sid,
        rp.meta.map,
        rp.meta.mode,
        rp.dur,
        rp.spectator,
        rp.hidden.map(|h| format!(" (recorded slot {} not shown)", h)).unwrap_or_default(),
        bind,
        udp,
        ctl,
        cmdp
    ));

    let sock = UdpSocket::bind(format!("{}:{}", bind, udp)).expect("UDP bind");
    sock.set_read_timeout(Some(Duration::from_millis(1))).unwrap();
    let csock = UdpSocket::bind(format!("{}:{}", bind, cmdp)).expect("command port bind");
    csock.set_nonblocking(true).unwrap();
    let (tx, rx) = mpsc::channel::<Ctl>();
    if ctl != 0 {
        let l = TcpListener::bind(format!("{}:{}", bind, ctl)).expect("control bind");
        std::thread::spawn(move || control_thread(l, secret, tx));
    }
    println!("ready udp {} cmd {} slot {} dur {:.1}", udp, cmdp, rp.spectator, rp.dur);

    let t0 = Instant::now();
    let clock = || 1000.0 + t0.elapsed().as_secs_f64();
    let mut buf = vec![0u8; 65536];
    let mut reviewer: Option<(SocketAddr, u32, u8)> = None; // address, relay sid, relay slot (the client's own framing)
    let mut started = false;
    let mut last = clock();
    let mut next_tick = clock();
    let mut next_status = clock();
    let mut last_rx = clock();
    loop {
        if idle_exit > 0.0 && clock() - last_rx > idle_exit {
            log.line(&format!("no reviewer packet for {:.0} s: quitting", idle_exit));
            std::process::exit(0);
        }
        for _ in 0..256 {
            match sock.recv_from(&mut buf) {
                Ok((n, addr)) => {
                    let d = &buf[..n];
                    let now = clock();
                    last_rx = now;
                    match d.first() {
                        Some(0x03) if n >= 5 => {
                            let mut r = vec![0x04];
                            r.extend_from_slice(&d[1..5]);
                            let _ = sock.send_to(&r, addr);
                        }
                        Some(0x00) if n >= 6 => {
                            // relay register: whatever slot the client's daemon gave it, this hub's reviewer slot is its own
                            let sid = u32::from_le_bytes(d[1..5].try_into().unwrap());
                            if reviewer.map(|r| r.0) != Some(addr) {
                                log.line(&format!("reviewer client {} (relay sid {:08x} slot {})", addr, sid, d[5]));
                            }
                            reviewer = Some((addr, sid, d[5]));
                            let _ = sock.send_to(&[0x01], addr);
                        }
                        Some(0x02) if n >= 7 => {
                            let sid = u32::from_le_bytes(d[1..5].try_into().unwrap());
                            if reviewer.map(|r| r.0) != Some(addr) {
                                log.line(&format!("reviewer client {} (relay sid {:08x} slot {}, first DATA)", addr, sid, d[5]));
                            }
                            reviewer = Some((addr, sid, d[5]));
                            if !started {
                                if let Some((_, ptype, _, _)) = matchd::wire::parse_header(&d[7..]) {
                                    if ptype == matchd::wire::HELLO {
                                        started = true;
                                        if start > 0.0 {
                                            rp.seek(start, now);
                                        }
                                        log.line("reviewer Hello: playback clock running");
                                    }
                                }
                            }
                            rp.reviewer_packet(&d[7..], now);
                        }
                        _ => {}
                    }
                }
                Err(e) if matches!(e.kind(), ErrorKind::WouldBlock | ErrorKind::TimedOut) => break,
                Err(_) => continue,
            }
        }
        // replay commands
        loop {
            match csock.recv_from(&mut buf) {
                Ok((n, addr)) => {
                    let cmd = String::from_utf8_lossy(&buf[..n]).to_string();
                    let now = clock();
                    let st = rp.command(cmd.trim(), now);
                    if !cmd.trim().starts_with("status") {
                        log.line(&format!("command '{}': {}", cmd.trim(), st));
                    }
                    let _ = csock.send_to(st.as_bytes(), addr);
                }
                Err(_) => break,
            }
        }
        // daemon control (a local daemon-rs forming the reviewer's match)
        while let Ok(Ctl::Req(req, mut w)) = rx.try_recv() {
            let op = req.get("op").map(|o| o.as_string()).unwrap_or_default();
            let sid = req.get("sid").cloned().unwrap_or(Json::Null);
            let rep = match op.as_str() {
                "ping" => Some(Json::obj(vec![("ev", Json::str("pong")), ("t", req.get("t").cloned().unwrap_or(Json::Null)), ("matches", Json::Int(1))])),
                "create" => Some(Json::obj(vec![("ev", Json::str("created")), ("sid", sid)])),
                "roster" => Some(Json::obj(vec![("ev", Json::str("roster")), ("sid", sid), ("ok", Json::Bool(true))])),
                "join" => Some(Json::obj(vec![("ev", Json::str("joined")), ("sid", sid), ("slot", req.get("slot").cloned().unwrap_or(Json::Null)), ("ok", Json::Bool(true))])),
                "end" => Some(Json::obj(vec![("ev", Json::str("ended")), ("sid", sid), ("ok", Json::Bool(true))])),
                "intstate" => Some(Json::obj(vec![("ev", Json::str("intstate")), ("sid", sid), ("ok", Json::Bool(true))])),
                "status" => Some(Json::obj(vec![("ev", Json::str("status")), ("matches", Json::Arr(vec![]))])),
                _ => None,
            };
            if op == "create" {
                log.line(&format!("daemon create: sid {}, map {} (recording map {})", req.get("sid").map(|v| v.dump()).unwrap_or_default(), req.get("map").map(|v| v.dump()).unwrap_or_default(), rp.meta.map));
            }
            if let Some(r) = rep {
                let _ = w.write_all(format!("{}\n", r.dump()).as_bytes());
            }
        }
        let now = clock();
        let dt = now - last;
        last = now;
        if started {
            rp.step(dt, now);
            rp.flush_due(now);
        }
        if now >= next_tick {
            if started {
                rp.tick(now);
            }
            next_tick += 1.0 / matchd::server::TICK_HZ;
            if now - next_tick > 0.25 {
                next_tick = now;
            }
        }
        if now >= next_status {
            next_status = now + 10.0;
            if started {
                log.line(&rp.status());
            }
        }
        if let Some((addr, sid, rslot)) = reviewer {
            for pkt in rp.out.drain(..) {
                let mut d = Vec::with_capacity(7 + pkt.len());
                d.push(0x02);
                d.extend_from_slice(&sid.to_le_bytes());
                d.push(0);
                d.push(rslot);
                d.extend_from_slice(&pkt);
                let _ = sock.send_to(&d, addr);
            }
        } else {
            rp.out.clear();
        }
    }
}

/// Test: player `--slot`'s client capture of a hub recording. A live Match (not a replay) is fed the recording; what it sends that slot is
/// the downlink, that slot's own uplink is passed on.
fn mkcap(bytes: &[u8], args: &[String]) {
    use matchd::game::{roster_from_json, Match, MatchCfg};
    use matchd::rec::{Rec, K_CTL, K_SRV, K_UP};
    let out_path = args.get(3).cloned().unwrap_or_else(|| {
        eprintln!("usage: matchd-replay mkcap <hub.t2rr> <out.t2rr> --slot N [--packed]");
        std::process::exit(2);
    });
    let slot = arg_val(args, "--slot").and_then(|v| v.parse::<u8>().ok()).unwrap_or_else(|| {
        eprintln!("--slot N: the player whose client recorded");
        std::process::exit(2);
    });
    let recs = matchd::rec::read_all(bytes).unwrap_or_else(|e| {
        eprintln!("{}", e);
        std::process::exit(1);
    });
    let inf = info(&recs).unwrap_or_else(|e| {
        eprintln!("{}", e);
        std::process::exit(1);
    });
    let meta = &inf.meta;
    let cfg = MatchCfg { map_idx: meta.map, spawns: meta.spawns, mode: meta.mode.clone(), duration: meta.duration, lives: meta.lives, state_hz: 0.0 };
    let mut m = Match::new(meta.sid, meta.roster.clone(), cfg, Vec::new(), matchd::rng::Rng::new(meta.seed), Log::Null.prefixed(String::new()));
    let mut cap: Vec<Rec> = Vec::new();
    let ext_meta = Json::obj(vec![
        ("sid", Json::Int(meta.sid as i64)),
        ("map_idx", Json::Int(meta.map)),
        ("mode_id", Json::str(&meta.mode)),
        ("duration", Json::Num(meta.duration)),
        ("lives", Json::Int(meta.lives)),
        ("spawns", Json::Int(meta.spawns as i64)),
        ("unix", Json::Int(meta.unix)),
    ]);
    cap.push(Rec { kind: matchd::rec::K_META, slot: 0, t_ms: 0, data: ext_meta.dump().into_bytes() });
    let step = 1.0 / matchd::server::TICK_HZ;
    let mut tnext = 0.0f64;
    let base = 1000.0;
    let collect = |m: &mut Match, t: f64, cap: &mut Vec<Rec>| {
        for (s, pkt) in m.out.drain(..) {
            if s == slot {
                cap.push(Rec { kind: matchd::cap::K_DOWN, slot, t_ms: (t * 1000.0) as u32, data: pkt });
            }
        }
        m.results.clear();
        // and this hub's events to it are taken as acked once sent
        if let Some(p) = m.peers.get_mut(&slot) {
            p.chan.pending.retain(|e| e.last <= 0.0);
        }
    };
    for r in recs.iter().skip(1) {
        let t = r.t_ms as f64 / 1000.0;
        while tnext <= t {
            m.tick(base + tnext);
            m.flush_out();
            collect(&mut m, tnext, &mut cap);
            tnext += step;
        }
        match r.kind {
            K_UP => {
                // the recording client's acks name the LIVE hub's event ids: fed as they are they would cancel this hub's own events
                let mut d = r.data.clone();
                if r.slot == slot {
                    if let Some((v, matchd::wire::STATE, _, sq)) = matchd::wire::parse_header(&d) {
                        if let Some(f) = matchd::wire::Fmt::of(v) {
                            if let Some(p) = f.parts(&d[matchd::wire::HDR_LEN..]) {
                                let e = &p.events;
                                if !e.is_empty() && 1 + 4 * e[0] as usize <= e.len() {
                                    let mut nb = vec![0u8];
                                    nb.extend_from_slice(&e[1 + 4 * e[0] as usize..]);
                                    d = matchd::wire::packet_v(matchd::wire::STATE, slot, sq, v, &f.with_block(&p.fixed, &nb));
                                }
                            }
                        }
                    }
                }
                m.on_packet(r.slot, &d, base + t);
                if r.slot == slot {
                    cap.push(Rec { kind: matchd::cap::K_MYUP, slot, t_ms: r.t_ms, data: r.data.clone() });
                }
            }
            K_CTL => {
                if let Ok(req) = json::parse(&String::from_utf8_lossy(&r.data)) {
                    match req.get("op").map(|o| o.as_string()).unwrap_or_default().as_str() {
                        "create" | "roster" => {
                            m.roster = roster_from_json(req.get("roster"));
                            m.broadcast_roster();
                        }
                        "join" => {
                            let s = req.get("slot").and_then(|v| v.as_i64()).unwrap_or(-1);
                            let name = req.get("name").map(|v| v.as_string()).unwrap_or_default();
                            let team = req.get("team").and_then(|v| v.as_i64()).unwrap_or(s & 1);
                            m.add_joiner(s, &name, team);
                        }
                        _ => {}
                    }
                }
            }
            K_SRV => {}
            _ => {}
        }
        m.flush_due(base + t);
        collect(&mut m, t, &mut cap);
    }
    if let Some(p) = m.peers.get(&slot) {
        eprintln!("mkcap: slot {} link: {} events expired unsent, {} pending; hub stats relayed {}", slot, p.chan.expired, p.chan.pending.len(), m.stats.relayed_events);
    }
    let mut raw = Vec::new();
    for r in &cap {
        raw.extend_from_slice(&matchd::cap::rec_bytes(r));
    }
    let head = format!("v=1\nmlid=test-{:08x}\nclan_day=0\nmap=MAP {}\nmap_idx={}\nmode={}\nresult=-1\nlen_s={}\nunix={}\nsid={}\nslot={}\n", meta.sid, meta.map, meta.map, meta.mode, inf.dur_s as i64, meta.unix, meta.sid, slot);
    let algo = if args.iter().any(|a| a == "--packed") { matchd::cap::ALGO_XPRESS_HUFF } else { matchd::cap::ALGO_STORED };
    let file = matchd::cap::write(&head, &raw, algo, false).unwrap_or_else(|e| {
        eprintln!("{}", e);
        std::process::exit(1);
    });
    std::fs::write(&out_path, &file).expect("write");
    let down = cap.iter().filter(|r| r.kind == matchd::cap::K_DOWN).count();
    let up = cap.iter().filter(|r| r.kind == matchd::cap::K_MYUP).count();
    println!("{}: slot {} capture, {} downlink + {} uplink packets, {} raw bytes, {} in the file", out_path, slot, down, up, raw.len(), file.len());
}

/// Play `a` and `b` offline into the same reviewer slot; per second, the players' positions in the States the reviewer got.
fn compare(bytes: &[u8], args: &[String]) {
    let pb = args.get(3).cloned().unwrap_or_else(|| {
        eprintln!("usage: matchd-replay compare <a.t2rr> <b.t2rr> [--slot N]");
        std::process::exit(2);
    });
    let bytes_b = std::fs::read(&pb).expect("read b");
    let slot = arg_val(args, "--slot").and_then(|v| v.parse::<u8>().ok());
    let run = |b: &[u8]| -> (std::collections::BTreeMap<(u8, u32), [f64; 3]>, u8, f64) {
        let mut rp = Replay::load(b, slot, 0, Log::Null).unwrap_or_else(|e| {
            eprintln!("{}", e);
            std::process::exit(1);
        });
        let sp = rp.spectator;
        let ver = matchd::import::load_any(b)
            .ok()
            .and_then(|recs| recs.iter().find(|r| r.kind == matchd::rec::K_UP).and_then(|r| matchd::wire::parse_header(&r.data)).map(|h| h.0))
            .unwrap_or(matchd::wire::PROTO_VERSION);
        let fmt = matchd::wire::Fmt::of(ver).unwrap_or(matchd::wire::Fmt::Full);
        let mut hb = vec![0u8; 64];
        hb[..6].copy_from_slice(b"REVIEW");
        let hello = matchd::wire::packet_v(matchd::wire::HELLO, sp, 0, ver, &hb);
        let mut now = 1000.0;
        rp.reviewer_packet(&hello, now);
        let mut pos = std::collections::BTreeMap::new();
        let mut types: std::collections::BTreeMap<u8, u32> = std::collections::BTreeMap::new();
        let step = 1.0 / matchd::server::TICK_HZ;
        let mut t = 0.0;
        let mut kseq = 0u32;
        let mut ch = matchd::channel::EventChannel::new();
        let mut evs: std::collections::BTreeMap<(u8, u8), u32> = std::collections::BTreeMap::new();
        while t < rp.dur + 1.0 {
            now += step;
            t += step;
            if (t * 10.0) as u64 != ((t - step) * 10.0) as u64 {
                // the reviewer's client keeps its link alive (a marker State every 0.1 s)
                kseq += 1;
                let st = matchd::wire::packet_v(matchd::wire::STATE, sp, kseq, ver, &fmt.server_state(&[0, 0]));
                rp.reviewer_packet(&st, now);
            }
            rp.step(step, now);
            rp.flush_due(now);
            rp.tick(now);
            for pkt in rp.out.drain(..) {
                let Some((_, ptype, sender, seq)) = matchd::wire::parse_header(&pkt) else { continue };
                *types.entry(ptype).or_insert(0u32) += 1;
                let body = &pkt[matchd::wire::HDR_LEN..];
                let ents = if ptype == matchd::wire::STATE { vec![(sender, seq, body.to_vec())] } else if ptype == matchd::wire::BUNDLE { matchd::wire_s3::bundle_parse(body) } else { vec![] };
                for (s, _, b) in ents {
                    if let Some(p) = fmt.parts(&b) {
                        for (et, snd, _, _) in ch.read_block(&p.events) {
                            *evs.entry((snd, et)).or_insert(0u32) += 1;
                        }
                        if p.pos[1] > -9000.0 {
                            pos.insert((s, t as u32), p.pos);
                        }
                    }
                }
            }
        }
        eprintln!("reviewer got packet types {:?} (version {})", types, ver);
        eprintln!("  events (sender, type) -> n: {:?}", evs);
        (pos, sp, rp.dur)
    };
    let (a, spa, da) = run(bytes);
    let (b, spb, db) = run(&bytes_b);
    println!("a: reviewer slot {}, {:.1} s, {} slot-seconds; b: reviewer slot {}, {:.1} s, {} slot-seconds", spa, da, a.len(), spb, db, b.len());
    let mut per: std::collections::BTreeMap<u8, (u32, u32, u32, f64)> = std::collections::BTreeMap::new(); // both, only a, only b, max dist
    for (k, pa) in &a {
        let e = per.entry(k.0).or_default();
        match b.get(k) {
            Some(pb) => {
                e.0 += 1;
                let d = ((pa[0] - pb[0]).powi(2) + (pa[1] - pb[1]).powi(2) + (pa[2] - pb[2]).powi(2)).sqrt();
                if d > e.3 {
                    e.3 = d;
                }
            }
            None => e.1 += 1,
        }
    }
    for k in b.keys() {
        if !a.contains_key(k) {
            per.entry(k.0).or_default().2 += 1;
        }
    }
    for (s, (both, oa, ob, md)) in per {
        println!("  slot {}: {} seconds in both, {} only in a, {} only in b, largest gap {:.2} m (same second, last State of it)", s, both, oa, ob, md);
    }
}
