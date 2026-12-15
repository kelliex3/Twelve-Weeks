use matchd::json::{self, Json};
use matchd::log::Log;
use matchd::rec;
use matchd::rng::Rng;
use matchd::server::Server;
use matchd::wire as W;
use matchd::wire_s3 as S3;
use std::collections::{BTreeMap, HashMap, VecDeque};
use std::net::SocketAddr;

const T0: f64 = 1000.0;
const IP_UDP: u64 = 28;

#[derive(Default)]
struct Link {
    ackq: VecDeque<(f64, u32)>,
    seen: HashMap<u32, u32>,
    helloed: bool,
}

#[derive(Default)]
struct Tally {
    dgrams: u64,
    wire: u64,
    states: u64,
    bundles: u64,
    fixed: u64,
    blocks: u64,
    block_bytes: u64,
    acks: u64,
    events: u64,
    event_bytes: u64,
    resends: u64,
    resend_bytes: u64,
    resend_nth: [u64; 4],
    by_type: BTreeMap<(u8, u8), (u64, u64)>,
    other: u64,
}

fn addr_of(slot: u8) -> SocketAddr {
    format!("10.0.0.{}:{}", slot as u16 + 1, 40000 + slot as u16).parse().unwrap()
}

fn split_block(blk: &[u8]) -> (Vec<u32>, &[u8]) {
    if blk.is_empty() {
        return (Vec::new(), blk);
    }
    let n = blk[0] as usize;
    let end = 1 + n * 4;
    if end > blk.len() {
        return (Vec::new(), &blk[blk.len()..]);
    }
    let acks = (0..n).map(|i| u32::from_le_bytes(blk[1 + i * 4..5 + i * 4].try_into().unwrap())).collect();
    (acks, &blk[end..])
}

fn note_block(blk: &[u8], link: &mut Link, t: &mut Tally, now: f64) {
    if blk.is_empty() {
        return;
    }
    t.blocks += 1;
    t.block_bytes += blk.len() as u64;
    let (acks, rest) = split_block(blk);
    t.acks += acks.len() as u64;
    if rest.is_empty() {
        return;
    }
    let cnt = rest[0] as usize;
    let mut o = 1;
    for _ in 0..cnt {
        if o + 8 > rest.len() {
            return;
        }
        let id = u32::from_le_bytes(rest[o..o + 4].try_into().unwrap());
        let (et, sz) = (rest[o + 4], rest[o + 7] as usize);
        o += 8;
        if o + sz > rest.len() {
            return;
        }
        let sub = if et == matchd::trim::MSG_BACKPACK && sz > 0 { rest[o] } else { 0 };
        o += sz;
        let n = 8 + sz as u64;
        t.events += 1;
        t.event_bytes += n;
        let sends = link.seen.entry(id).or_insert(0);
        *sends += 1;
        if *sends == 1 {
            let e = t.by_type.entry((et, sub)).or_insert((0, 0));
            e.0 += 1;
            e.1 += n;
        } else {
            t.resends += 1;
            t.resend_bytes += n;
            t.resend_nth[(*sends as usize - 2).min(3)] += 1;
        }
        link.ackq.push_back((now, id));
    }
}

fn drain(srv: &mut Server, links: &mut HashMap<u8, Link>, t: &mut Tally, now: f64) {
    let out: Vec<(SocketAddr, Vec<u8>)> = srv.udp_out.drain(..).collect();
    for (addr, d) in out {
        t.dgrams += 1;
        t.wire += d.len() as u64 + IP_UDP;
        if d.len() < 7 + W::HDR_LEN || d[0] != 0x02 {
            t.other += 1;
            continue;
        }
        let slot = d[6];
        if addr != addr_of(slot) {
            t.other += 1;
            continue;
        }
        let pkt = &d[7..];
        let Some((ver, ptype, _sender, _seq)) = W::parse_header(pkt) else {
            t.other += 1;
            continue;
        };
        let Some(fmt) = W::Fmt::of(ver) else {
            t.other += 1;
            continue;
        };
        let body = &pkt[W::HDR_LEN..];
        let link = links.entry(slot).or_default();
        match ptype {
            W::BUNDLE => {
                t.bundles += 1;
                for (_s, _q, b) in S3::bundle_parse(body) {
                    if let Some(p) = fmt.parts(&b) {
                        t.states += 1;
                        t.fixed += p.fixed.len() as u64;
                        note_block(&p.events, link, t, now);
                    }
                }
            }
            W::STATE => {
                if let Some(p) = fmt.parts(body) {
                    t.states += 1;
                    t.fixed += p.fixed.len() as u64;
                    note_block(&p.events, link, t, now);
                }
            }
            _ => t.other += 1,
        }
    }
}

fn measured_pings(data: &[u8]) -> HashMap<u8, f64> {
    let mut all: HashMap<u8, Vec<u16>> = HashMap::new();
    let mut o = 6;
    while o + rec::HDR <= data.len() {
        let (kind, slot) = (data[o], data[o + 1]);
        let len = u16::from_le_bytes([data[o + 2], data[o + 3]]) as usize;
        o += rec::HDR;
        if o + len > data.len() {
            break;
        }
        let pkt = &data[o..o + len];
        o += len;
        if kind != rec::K_UP {
            continue;
        }
        let Some((ver, ptype, _, _)) = W::parse_header(pkt) else { continue };
        if ptype != W::STATE {
            continue;
        }
        let Some(p) = W::Fmt::of(ver).and_then(|f| f.parts(&pkt[W::HDR_LEN..])) else { continue };
        let (_, rest) = split_block(&p.events);
        let mut q = 1;
        for _ in 0..rest.first().copied().unwrap_or(0) {
            if q + 8 > rest.len() {
                break;
            }
            let (et, sz) = (rest[q + 4], rest[q + 7] as usize);
            q += 8;
            if q + sz > rest.len() {
                break;
            }
            if et == W::EV_PING && sz >= W::PING_LEN && rest[q + 6] == 0 {
                let ms = W::rd_u16(rest, q + 4);
                if ms != 0xFFFF {
                    all.entry(slot).or_default().push(ms);
                }
            }
            q += sz;
        }
    }
    all.into_iter()
        .map(|(s, mut v)| {
            v.sort_unstable();
            (s, v[v.len() / 2] as f64 / 1000.0)
        })
        .collect()
}

fn rewrite_uplink(pkt: &[u8], link: &mut Link, now: f64, rtt: f64) -> Vec<u8> {
    let Some((ver, ptype, sender, seq)) = W::parse_header(pkt) else { return pkt.to_vec() };
    if ptype != W::STATE {
        return pkt.to_vec();
    }
    let Some(fmt) = W::Fmt::of(ver) else { return pkt.to_vec() };
    let Some(p) = fmt.parts(&pkt[W::HDR_LEN..]) else { return pkt.to_vec() };
    let (_, rest) = split_block(&p.events);
    let mut acks = Vec::new();
    while acks.len() < 255 {
        match link.ackq.front() {
            Some(&(at, id)) if at + rtt <= now => {
                acks.push(id);
                link.ackq.pop_front();
            }
            _ => break,
        }
    }
    let has_events = rest.first().copied().unwrap_or(0) > 0;
    let mut blk = Vec::new();
    if !acks.is_empty() || has_events {
        blk.push(acks.len() as u8);
        for a in &acks {
            blk.extend_from_slice(&a.to_le_bytes());
        }
        if has_events {
            blk.extend_from_slice(rest);
        } else {
            blk.push(0);
        }
    }
    W::packet_v(W::STATE, sender, seq, ver, &fmt.with_block(&p.fixed, &blk))
}

fn main() {
    let a: Vec<String> = std::env::args().collect();
    if a.len() < 2 {
        eprintln!("usage: replay <match.t2rr> [rtt_ms]   (no rtt_ms: each player's own median ping from the recording)");
        std::process::exit(2);
    }
    let fixed_rtt = a.get(2).and_then(|v| v.parse::<f64>().ok()).map(|v| v / 1000.0);
    let data = std::fs::read(&a[1]).expect("recording");
    let pings = if fixed_rtt.is_none() { measured_pings(&data) } else { HashMap::new() };
    assert!(data.len() >= 6 && &data[..4] == rec::MAGIC, "not a T2RR file");
    let mut srv = Server::new("replay", BTreeMap::new(), Rng::new(1), Log::Null, 0.0);
    let mut links: HashMap<u8, Link> = HashMap::new();
    let mut t = Tally::default();
    let mut sid = 0u32;
    let period = 1.0 / matchd::server::TICK_HZ;
    let mut next_tick = T0;
    let mut o = 6;
    let mut last = T0;
    let mut up = (0u64, 0u64);
    let mut pass_at = f64::NAN;
    while o + rec::HDR <= data.len() {
        let (kind, slot) = (data[o], data[o + 1]);
        let len = u16::from_le_bytes([data[o + 2], data[o + 3]]) as usize;
        let now = T0 + u32::from_le_bytes(data[o + 4..o + 8].try_into().unwrap()) as f64 / 1000.0;
        o += rec::HDR;
        if o + len > data.len() {
            break;
        }
        let body = &data[o..o + len];
        o += len;
        if now > pass_at {
            srv.flush_due(pass_at);
            drain(&mut srv, &mut links, &mut t, pass_at);
            pass_at = f64::NAN;
        }
        while next_tick <= now {
            srv.flush_due(next_tick);
            srv.tick(next_tick);
            drain(&mut srv, &mut links, &mut t, next_tick);
            next_tick += period;
        }
        last = now;
        match kind {
            rec::K_META => {
                let meta = json::parse(std::str::from_utf8(body).expect("meta")).expect("meta json");
                sid = meta.get("sid").and_then(|v| v.as_i64()).expect("sid") as u32;
                let mut req = vec![("op", Json::str("create"))];
                for k in ["sid", "gen", "roster", "map", "spawns", "mode", "lives", "duration"] {
                    if let Some(v) = meta.get(k) {
                        req.push((k, v.clone()));
                    }
                }
                srv.control(&Json::obj(req), now);
            }
            rec::K_CTL => {
                if let Ok(req) = json::parse(std::str::from_utf8(body).unwrap_or("")) {
                    srv.control(&req, now);
                }
            }
            rec::K_UP => {
                let link = links.entry(slot).or_default();
                if !link.helloed {
                    link.helloed = true;
                    let mut h = vec![0x00];
                    h.extend_from_slice(&sid.to_le_bytes());
                    h.push(slot);
                    srv.datagram(&h, addr_of(slot), now);
                }
                let rtt = fixed_rtt.or(pings.get(&slot).copied()).unwrap_or(0.06);
                let pkt = rewrite_uplink(body, link, now, rtt);
                up.0 += 1;
                up.1 += pkt.len() as u64 + 7 + IP_UDP;
                let mut d = vec![0x02];
                d.extend_from_slice(&sid.to_le_bytes());
                d.push(slot);
                d.push(0);
                d.extend_from_slice(&pkt);
                srv.datagram(&d, addr_of(slot), now);
                pass_at = now;
            }
            rec::K_END => break,
            _ => {}
        }
        drain(&mut srv, &mut links, &mut t, now);
    }
    let secs = (last - T0).max(1.0);
    let mb = |b: u64| b as f64 / 1048576.0;
    let mut pv: Vec<(u8, f64)> = pings.iter().map(|(s, v)| (*s, *v)).collect();
    pv.sort_by_key(|p| p.0);
    let delay = match fixed_rtt {
        Some(r) => format!("{:.0} ms", r * 1000.0),
        None => format!("per player {:?} ms", pv.iter().map(|p| (p.1 * 1000.0) as i64).collect::<Vec<_>>()),
    };
    println!("match {:08x}: {:.0} s, {} links, ack delay {}", sid, secs, links.len(), delay);
    println!("uplink   {:>9} datagrams {:>8.2} MB", up.0, mb(up.1));
    println!("downlink {:>9} datagrams {:>8.2} MB  ({:.1} kbit/s per link)", t.dgrams, mb(t.wire), t.wire as f64 * 8.0 / secs / links.len().max(1) as f64 / 1000.0);
    println!("  states {} in {} bundles + {} plain, {:.2} states per datagram", t.states, t.bundles, t.dgrams - t.bundles - t.other, t.states as f64 / (t.dgrams - t.other).max(1) as f64);
    let framing = t.wire.saturating_sub(t.fixed + t.block_bytes);
    println!("  state + anim {:>8.2} MB {:>5.1} %", mb(t.fixed), 100.0 * t.fixed as f64 / t.wire as f64);
    println!("  event blocks {:>8.2} MB {:>5.1} %  ({} blocks)", mb(t.block_bytes), 100.0 * t.block_bytes as f64 / t.wire as f64, t.blocks);
    println!("    events     {:>8.2} MB  {} sent, of them {} resends ({:.2} MB)", mb(t.event_bytes), t.events, t.resends, mb(t.resend_bytes));
    println!("      resends by copy: 2nd {} 3rd {} 4th {} later {}", t.resend_nth[0], t.resend_nth[1], t.resend_nth[2], t.resend_nth[3]);
    println!("    acks       {:>8.2} MB  {}", mb(t.acks * 4), t.acks);
    println!("  framing      {:>8.2} MB {:>5.1} %  (IP/UDP, relay, headers, bundle entries)", mb(framing), 100.0 * framing as f64 / t.wire as f64);
    let mut ty: Vec<((u8, u8), (u64, u64))> = t.by_type.into_iter().collect();
    ty.sort_by(|a, b| b.1 .1.cmp(&a.1 .1));
    println!("  first sends by type (count, MB):");
    for ((et, sub), (n, b)) in ty.iter().take(14) {
        let name = if *sub != 0 { format!("0x{:02x}/{:02x}", et, sub) } else { format!("0x{:02x}   ", et) };
        println!("    {} {:>8} {:>7.2}", name, n, mb(*b));
    }
    for m in srv.matches.values() {
        println!("  hub: {:?}", m.trim_stats);
    }
}
