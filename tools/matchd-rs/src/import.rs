//! Client capture (cap.rs) -> hub recording (rec.rs version 1), so replay.rs plays a match recorded on a player's PC.
//!
//! What the hub got from each player is rebuilt from what it sent to the recording client:
//!   - the recording player: its own uplink packets, as sent (HELLO, States with their event blocks, AnimCmd, GOODBYE);
//!   - another player: each State forwarded under its slot (msg 5 header sender, or a Bundle entry) is that player's State fixed part
//!     exactly as the hub took it (forward_state sends the fixed part with only the event block swapped). Its own events come back
//!     from the receiver blocks (sender byte = that slot) and ride in a rebuilt uplink block with fresh ids. A HELLO (name + look from
//!     the hub's Welcome / Roster) goes in before its first State, a GOODBYE when the roster drops it. AnimCmd (msg 7) is passed on.
//!   - the server: events with sender 0 of the kinds only the server authors (clock, verdict, grants, weather, honours, loot answers)
//!     become K_SRV records.
//! Carriers (a repeat of a player's last State, or the server marker State under a free slot) give their block only.
//! Lost against a hub recording: events a player aimed at ANOTHER single player, the other players' exact send times (arrival here
//! instead), States the hub held back under its rate cap.

use crate::cap::{Capture, K_DOWN, K_MYUP};
use crate::channel::EventChannel;
use crate::game::{is_host_only, MSG_HONOURS, MSG_WEATHER};
use crate::json::Json;
use crate::rec::{Rec, K_CTL, K_END, K_LOG, K_META, K_SRV, K_UP};
use crate::wire::{self as W, Fmt};
use std::collections::BTreeMap;

/// events the clients drop from anybody but the server, and the server's own ping answers (not replayed: the replay hub answers the
/// reviewer itself)
fn server_kind(etype: u8, data: &[u8]) -> bool {
    matches!(etype, W::EV_TIMER_SYNC | W::EV_MATCH_OVER | W::EV_RESPAWN_GRANT | MSG_WEATHER | MSG_HONOURS) || is_host_only(etype, data)
}

#[derive(Default, Clone)]
struct Slot {
    name: String,
    look: String,
    team: u8,
    hello: bool,
    gone: bool,
    last_seq: Option<u32>,
    last_fixed: Option<Vec<u8>>,
    /// events this player sent, waiting for its next State: (type, target, data, since t_ms)
    pending: Vec<(u8, u8, Vec<u8>, u32)>,
    next_id: u32,
}

pub struct Imported {
    pub recs: Vec<Rec>,
    pub me: Option<u8>,
    pub version: u16,
    pub players: usize,
    pub states: u64,
    pub events: u64,
    pub srv_events: u64,
}

/// how long a player's event may wait for that player's next State before it goes out in a repeat of its last one
const EVENT_WAIT_MS: u32 = 60;

pub fn import(c: &Capture) -> Result<Imported, String> {
    let mut out: Vec<Rec> = Vec::new();
    let mut slots: BTreeMap<u8, Slot> = BTreeMap::new();
    let mut me: Option<u8> = None;
    let mut fmt: Option<Fmt> = None;
    let mut version: u16 = 0;
    let mut chan = EventChannel::new();
    let (mut n_states, mut n_events, mut n_srv) = (0u64, 0u64, 0u64);
    let mut roster_seen = false;
    let mut meta_ext: Option<Json> = None;
    let mut last_t: u32 = 0;
    let mut ended: Option<String> = None;
    let mut my_hello: Option<(u32, Vec<u8>)> = None;
    let dbg = std::env::var("T2R_IMPORT_DEBUG").is_ok();
    let mut dbg_ev: BTreeMap<(u8, u8, u8), u32> = BTreeMap::new();

    // the version: the client's own first HELLO, else the first packet the hub sent
    for r in &c.recs {
        if (r.kind == K_MYUP || r.kind == K_DOWN) && r.data.len() >= W::HDR_LEN {
            if let Some((v, _, _, _)) = W::parse_header(&r.data) {
                if Fmt::of(v).is_some() {
                    version = v;
                    fmt = Fmt::of(v);
                    break;
                }
                return Err(format!("capture protocol {} is not one this build plays ({:?}; {} slots)", v, W::HUB_VERSIONS, W::MAX_SLOTS));
            }
        }
    }
    let fmt = fmt.ok_or("capture has no game packets")?;

    let push_up = |out: &mut Vec<Rec>, slot: u8, t: u32, ptype: u8, seq: u32, body: &[u8]| {
        out.push(Rec { kind: K_UP, slot, t_ms: t, data: W::packet_v(ptype, slot, seq, version, body) });
    };

    // a rebuilt uplink State of `s` carrying its pending events
    fn block_of(sl: &mut Slot) -> Vec<u8> {
        if sl.pending.is_empty() {
            return Vec::new();
        }
        let mut b = vec![0u8, 0u8];
        let mut n = 0u8;
        let take: Vec<(u8, u8, Vec<u8>, u32)> = std::mem::take(&mut sl.pending);
        let mut rest = Vec::new();
        for (et, tg, d, t) in take {
            if n == 255 || b.len() + 8 + d.len() > 1000 {
                rest.push((et, tg, d, t));
                continue;
            }
            if sl.next_id == 0 {
                sl.next_id = 1;
            }
            b.extend_from_slice(&sl.next_id.to_le_bytes());
            sl.next_id = sl.next_id.wrapping_add(1);
            b.push(et);
            b.push(0); // sender: patched by the caller (the slot)
            b.push(tg);
            b.push(d.len() as u8);
            b.extend_from_slice(&d);
            n += 1;
        }
        sl.pending = rest;
        b[1] = n;
        b
    }
    fn patch_sender(b: &mut [u8], slot: u8) {
        if b.len() < 2 {
            return;
        }
        let n = b[1] as usize;
        let mut o = 2;
        for _ in 0..n {
            if o + 8 > b.len() {
                return;
            }
            b[o + 5] = slot;
            let sz = b[o + 7] as usize;
            o += 8 + sz;
        }
    }

    let ensure_hello = |out: &mut Vec<Rec>, slots: &mut BTreeMap<u8, Slot>, s: u8, t: u32| {
        let sl = slots.entry(s).or_default();
        if sl.hello {
            return;
        }
        sl.hello = true;
        sl.gone = false;
        let mut body = vec![0u8; W::NAME_LEN + W::LOOK_LEN];
        let n: Vec<u8> = sl.name.chars().map(|ch| if (ch as u32) < 256 { ch as u32 as u8 } else { b'?' }).take(W::NAME_LEN - 1).collect();
        body[..n.len()].copy_from_slice(&n);
        let l: Vec<u8> = sl.look.bytes().take(W::LOOK_LEN - 1).collect();
        body[W::NAME_LEN..W::NAME_LEN + l.len()].copy_from_slice(&l);
        out.push(Rec { kind: K_UP, slot: s, t_ms: t, data: W::packet_v(W::HELLO, s, 0, version, &body) });
    };

    let roster_json = |slots: &BTreeMap<u8, Slot>| -> Json {
        Json::Obj(
            slots
                .iter()
                .filter(|(_, s)| !s.gone && !s.name.is_empty())
                .map(|(k, s)| (k.to_string(), Json::obj(vec![("name", Json::str(&s.name)), ("team", Json::Int(s.team as i64))])))
                .collect(),
        )
    };

    for r in &c.recs {
        let t = r.t_ms;
        last_t = last_t.max(t);
        // events that waited too long for their player's State: a repeat of its last State carries them
        let late: Vec<u8> = slots.iter().filter(|(_, s)| s.pending.first().map_or(false, |p| t.saturating_sub(p.3) > EVENT_WAIT_MS) && s.last_fixed.is_some()).map(|(k, _)| *k).collect();
        for s in late {
            let sl = slots.get_mut(&s).unwrap();
            let mut blk = block_of(sl);
            patch_sender(&mut blk, s);
            let body = fmt.with_block(sl.last_fixed.as_ref().unwrap(), &blk);
            let seq = sl.last_seq.unwrap_or(0);
            push_up(&mut out, s, t, W::STATE, seq, &body);
        }
        match r.kind {
            K_META => meta_ext = crate::json::parse(&String::from_utf8_lossy(&r.data)).ok(),
            K_LOG => out.push(Rec { kind: K_LOG, slot: 0, t_ms: t, data: r.data.clone() }),
            K_END => ended = Some(String::from_utf8_lossy(&r.data).to_string()),
            K_MYUP => {
                let Some((_, ptype, sender, _)) = W::parse_header(&r.data) else { continue };
                if ptype == W::HELLO {
                    // winmm says Hello (sender 0xFF: no slot yet) until the Welcome; the hub took the first. It goes in under our slot
                    // once the Welcome names it.
                    if my_hello.is_none() {
                        my_hello = Some((t, r.data.clone()));
                    }
                    continue;
                }
                let Some(s) = me else { continue };
                if sender != s {
                    continue;
                }
                out.push(Rec { kind: K_UP, slot: s, t_ms: t, data: r.data.clone() });
            }
            K_DOWN => {
                let Some((_, ptype, sender, seq)) = W::parse_header(&r.data) else { continue };
                let body = &r.data[W::HDR_LEN..];
                match ptype {
                    W::WELCOME | W::ROSTER => {
                        let (yours, rows) = W::parse_roster(body);
                        if ptype == W::WELCOME {
                            // a new link (first join or a rejoin): the hub's event ids for us start again at 1
                            chan = EventChannel::new();
                        }
                        if ptype == W::WELCOME && (yours as usize) < W::MAX_SLOTS && me.is_none() {
                            me = Some(yours);
                            if let Some((ht, mut h)) = my_hello.take() {
                                h[7] = yours;
                                let (name, look) = W::parse_hello(&h[W::HDR_LEN..]);
                                let sl = slots.entry(yours).or_default();
                                sl.hello = true;
                                sl.name = name;
                                sl.look = look;
                                out.push(Rec { kind: K_UP, slot: yours, t_ms: ht, data: h });
                            }
                        }
                        let mut changed = false;
                        let mut active: Vec<u8> = Vec::new();
                        for (slot, act, team, name, look) in rows {
                            if act == 0 || slot as usize >= W::MAX_SLOTS {
                                continue;
                            }
                            active.push(slot);
                            let sl = slots.entry(slot).or_default();
                            if sl.name != name || sl.team != team || sl.gone {
                                changed = true;
                            }
                            sl.name = name;
                            sl.look = look;
                            sl.team = team;
                            sl.gone = false;
                        }
                        // dropped from the roster: the player left
                        let left: Vec<u8> = slots.iter().filter(|(k, s)| !s.gone && !active.contains(k) && !s.name.is_empty()).map(|(k, _)| *k).collect();
                        for s in left {
                            if Some(s) != me {
                                let sl = slots.get_mut(&s).unwrap();
                                if sl.hello {
                                    push_up(&mut out, s, t, W::GOODBYE, 0, &[]);
                                }
                                sl.gone = true;
                                sl.hello = false;
                                sl.last_seq = None;
                                sl.last_fixed = None;
                                sl.pending.clear();
                                changed = true;
                            }
                        }
                        if changed || !roster_seen {
                            let op = if roster_seen { "roster" } else { "create" };
                            roster_seen = true;
                            let j = Json::obj(vec![("op", Json::str(op)), ("roster", roster_json(&slots))]);
                            out.push(Rec { kind: K_CTL, slot: 0, t_ms: t, data: j.dump().into_bytes() });
                        }
                    }
                    W::STATE | W::BUNDLE => {
                        let entries: Vec<(u8, u32, Vec<u8>)> = if ptype == W::STATE { vec![(sender, seq, body.to_vec())] } else { crate::wire_s3::bundle_parse(body) };
                        for (s, sq, b) in entries {
                            let Some(p) = fmt.parts(&b) else { continue };
                            // the block: server events and the players' own events
                            for (et, snd, tg, d) in chan.read_block(&p.events) {
                                if dbg {
                                    *dbg_ev.entry((snd, et, tg)).or_insert(0u32) += 1;
                                }
                                if snd == W::SERVER_SLOT && server_kind(et, &d) {
                                    if et == W::EV_PING {
                                        continue;
                                    }
                                    let mut v = vec![et, tg];
                                    v.extend_from_slice(&d);
                                    out.push(Rec { kind: K_SRV, slot: 0, t_ms: t, data: v });
                                    n_srv += 1;
                                } else if et == W::EV_PING && tg != W::BROADCAST {
                                    continue; // a player-to-player ping answer to us
                                } else if (snd as usize) < W::MAX_SLOTS && Some(snd) != me {
                                    slots.entry(snd).or_default().pending.push((et, tg, d, t));
                                    n_events += 1;
                                }
                            }
                            if (s as usize) >= W::MAX_SLOTS || Some(s) == me {
                                continue;
                            }
                            // the server's own carrier: no player behind it (marker far below the map)
                            if p.pos[1] < -9000.0 {
                                continue;
                            }
                            let known = slots.get(&s).map_or(false, |x| !x.gone && !x.name.is_empty());
                            if !known {
                                continue;
                            }
                            // a carrier repeating the player's last State (same sequence): block only
                            if let Some(ls) = slots[&s].last_seq {
                                if sq == ls || (sq.wrapping_sub(ls) as i32) < 0 {
                                    continue;
                                }
                            }
                            ensure_hello(&mut out, &mut slots, s, t);
                            let sl = slots.get_mut(&s).unwrap();
                            let mut blk = block_of(sl);
                            patch_sender(&mut blk, s);
                            let body2 = fmt.with_block(&p.fixed, &blk);
                            sl.last_seq = Some(sq);
                            sl.last_fixed = Some(p.fixed.clone());
                            push_up(&mut out, s, t, W::STATE, sq, &body2);
                            n_states += 1;
                        }
                    }
                    W::ANIMCMD => {
                        if (sender as usize) < W::MAX_SLOTS && Some(sender) != me && slots.get(&sender).map_or(false, |x| x.hello) {
                            out.push(Rec { kind: K_UP, slot: sender, t_ms: t, data: r.data.clone() });
                        }
                    }
                    _ => {}
                }
            }
            _ => {}
        }
    }

    if dbg {
        eprintln!("import: events from the downlink (sender, type, target) -> n: {:?}", dbg_ev);
    }
    // META in front: map / mode / roster from the ext's META, the head as a fallback
    let mj = meta_ext.unwrap_or(Json::Null);
    let gi = |k: &str, d: i64| mj.get(k).and_then(|v| v.as_i64()).unwrap_or_else(|| c.int(k, d));
    let gs = |k: &str, d: &str| mj.get(k).map(|v| v.as_string()).filter(|s| !s.is_empty()).unwrap_or_else(|| c.get(k).unwrap_or(d).to_string());
    let first_roster = out.iter().find(|r| r.kind == K_CTL).and_then(|r| crate::json::parse(&String::from_utf8_lossy(&r.data)).ok()).and_then(|j| j.get("roster").cloned()).unwrap_or(Json::Obj(Vec::new()));
    let meta = Json::obj(vec![
        ("sid", Json::Int(gi("sid", 0))),
        ("gen", Json::Int(0)),
        ("map", Json::Int(gi("map_idx", 0))),
        ("mode", Json::str(&gs("mode_id", &gs("mode", "supply-raid")))),
        ("duration", Json::Num(mj.get("duration").and_then(|v| v.as_f64()).unwrap_or(900.0))),
        ("lives", Json::Int(gi("lives", 20))),
        ("spawns", Json::Int(gi("spawns", 8))),
        ("roster", first_roster),
        ("seed", Json::str("0000000000000001")),
        ("state_hz", Json::Num(0.0)),
        ("unix", Json::Int(gi("unix", 0))),
        ("slots", Json::Int(W::MAX_SLOTS as i64)),
        ("matchd", Json::str("client capture")),
        ("me", Json::Int(me.map_or(-1, |m| m as i64))),
    ]);
    let mut recs = Vec::with_capacity(out.len() + 2);
    recs.push(Rec { kind: K_META, slot: 0, t_ms: 0, data: meta.dump().into_bytes() });
    // records were pushed in capture order; late-event repeats and HELLOs keep that order (stable by time)
    recs.extend(out);
    let why = ended.unwrap_or_else(|| "{\"why\":\"capture end\"}".into());
    recs.push(Rec { kind: K_END, slot: 0, t_ms: last_t, data: why.into_bytes() });
    let players = slots.values().filter(|s| !s.name.is_empty()).count();
    Ok(Imported { recs, me, version, players, states: n_states, events: n_events, srv_events: n_srv })
}

/// The import as T2RR version 1 bytes (what Replay::load and info read).
pub fn to_v1(imp: &Imported) -> Vec<u8> {
    let mut v = Vec::new();
    v.extend_from_slice(crate::rec::MAGIC);
    v.extend_from_slice(&crate::rec::VERSION.to_le_bytes());
    for r in &imp.recs {
        v.extend_from_slice(&crate::cap::rec_bytes(r));
    }
    v
}

/// Any recording as version 1 records: a hub recording as it is, a client capture imported.
pub fn load_any(bytes: &[u8]) -> Result<Vec<Rec>, String> {
    match crate::cap::version_of(bytes) {
        Some(crate::cap::VERSION) => {
            let c = crate::cap::read(bytes)?;
            Ok(import(&c)?.recs)
        }
        _ => crate::rec::read_all(bytes),
    }
}
