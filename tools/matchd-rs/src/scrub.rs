//! Frame mode of the replay hub: any recorded moment, in any order (hold to rewind, scrub, pause on a frame).
//!
//! Normal playback feeds the recording into a live `Match` (replay.rs), which can only go forward. Frame mode instead sends, for every
//! recorded player, its recorded State at the cursor, made self-contained:
//!   - the anim section: the list that player's receivers held at that frame (anim2.rs decodes the whole recording once at load, like
//!     the client does, keyframes and deltas), sent as a raw keyframe (or, past the client's section limit, a packed keyframe with every
//!     name inline), which needs no earlier keyframe and no dictionary;
//!   - weapon / melee ids in full (State3 may send "same", meaning the receiver's copy);
//!   - no shot count (a frame shown backwards must not fire) and no events.
//! Position, rotation, camera, flags, health and spine go as recorded. So the pose and place at every frame are exactly what the
//! other players saw, and going backwards is the same frames in the other order.

use crate::anim2::{self, Dict, KStore, Rx};
use crate::rec::{self, Rec};
use crate::wire as W;
use crate::wire_s3;

/// One recorded State of one player.
#[derive(Clone, Copy, Debug)]
pub struct Frame {
    pub t_ms: u32,
    /// index into the records
    rec: u32,
    /// the keyframe (index into `Frames::ks`) the receiver held after this frame; u32::MAX = none yet
    k: u32,
    /// this frame's anim section as the client took it: 0 none / refused, 1 keyframe, 2 delta
    anim: u8,
    /// the frame whose list the receiver shows at this frame (itself, or the last one it took); u32::MAX = none yet
    list_from: u32,
    /// the sender's anim clock (sendMs) of the list shown at this frame: the time base of the client's pose interpolation. Normal
    /// playback stamps every self-contained list with it, so the client blends poses by when they were made, not by when they reached
    /// the recorder (arrival jitter bunched lists in pairs and the puppet moved in ~15 Hz steps). 0 = unknown.
    pub ms: u32,
    weapon: u64,
    melee: u64,
}

/// A keyframe as the client stored it (anim2::KStore without its index), with its section head.
struct KSnap {
    l: Vec<u32>,
    step: Vec<i32>,
    hoisted: u32,
    kid: u8,
    ms_lo: u16,
    skel: u32,
    epoch: u8,
    /// the dictionary generation (index into `Frames::dicts`)
    dict: u32,
}

#[derive(Default, Debug, Clone)]
pub struct Stats {
    pub frames: u64,
    pub k: u64,
    pub d: u64,
    pub no_anim: u64,
    pub no_base: u64,
    pub refused: u64,
    pub dw_max: usize,
    pub dw_sum: u64,
}

/// The whole recording's frames, per slot, in recording order.
pub struct Frames {
    pub slots: Vec<Vec<Frame>>,
    ks: Vec<KSnap>,
    /// per dictionary generation (a sender's epoch), its table at the generation's end: indices are never reassigned inside one, so a
    /// reference resolves the same at any frame of it
    dicts: Vec<Dict>,
    pub stats: Stats,
}

#[derive(Default)]
struct SlotRx {
    rx: Rx,
    dict: Option<u32>,
    last_seq: Option<u32>,
    weapon: u64,
    melee: u64,
    k: Option<u32>,
    good: Option<u32>,
    /// the full sendMs of the last list taken (a delta's low 16 bits unwrap against it)
    ms: Option<u32>,
}

/// Each sample's place is at most this far from where it was recorded (ms), so shots and deaths stay with the motion.
const EVEN_MAX: i64 = 150;
/// frames each side in the sliding median of (arrival - sender clock)
const EVEN_WIN: usize = 30;

/// Move every recorded State from the time it reached the recorder to the time its sender made it (sender clock + the sliding median of
/// the link delay), and put the records back in time order. Link jitter is stretched with everything else in slow motion (30 ms is 120 ms
/// at 1/4 speed), more than the reviewer's client can buffer. Order within a player stays; a HELLO is never crossed.
pub fn even_times(recs: &mut Vec<Rec>) {
    let f = Frames::build(recs, &|_| true);
    let end = recs.iter().map(|r| r.t_ms).max().unwrap_or(0) as i64;
    for (slot, v) in f.slots.iter().enumerate() {
        let hellos: Vec<(u32, i64)> = recs
            .iter()
            .enumerate()
            .filter(|(_, r)| r.kind == rec::K_UP && r.slot as usize == slot && W::parse_header(&r.data).is_some_and(|h| h.1 == W::HELLO))
            .map(|(i, r)| (i as u32, r.t_ms as i64))
            .collect();
        let off = |fr: &Frame| fr.t_ms as i64 - fr.ms as i64;
        let (mut a, mut last) = (0usize, 0i64);
        while a < v.len() {
            // a run on one sender clock, between two HELLOs
            let next = hellos.iter().find(|h| h.0 > v[a].rec);
            let floor = hellos.iter().rev().find(|h| h.0 < v[a].rec).map_or(0, |h| h.1);
            let ceil = next.map_or(end, |h| h.1);
            let mut b = a + 1;
            while b < v.len() && next.map_or(true, |h| v[b].rec < h.0) && (v[b].ms != 0) == (v[a].ms != 0) && (v[a].ms == 0 || (off(&v[b]) - off(&v[b - 1])).abs() < 1000) {
                b += 1;
            }
            for i in a..b {
                let t0 = v[i].t_ms as i64;
                let mut t = t0;
                if v[i].ms != 0 {
                    let (lo, hi) = (i.saturating_sub(EVEN_WIN).max(a), (i + EVEN_WIN + 1).min(b));
                    let mut o: Vec<i64> = v[lo..hi].iter().map(&off).collect();
                    let m = o.len() / 2;
                    let med = *o.select_nth_unstable(m).1;
                    t = (v[i].ms as i64 + med).clamp(t0 - EVEN_MAX, t0 + EVEN_MAX);
                }
                t = t.clamp(floor, ceil.max(floor)).max(last);
                last = t;
                recs[v[i].rec as usize].t_ms = t as u32;
            }
            a = b;
        }
    }
    if recs.len() > 1 {
        recs[1..].sort_by_key(|r| r.t_ms); // stable; META stays first
    }
}

impl Frames {
    /// Decode every recorded State (K_UP, msg 5) of every slot `keep` accepts, in order, as each receiver did.
    pub fn build(recs: &[Rec], keep: &dyn Fn(u8) -> bool) -> Frames {
        let mut f = Frames { slots: vec![Vec::new(); W::MAX_SLOTS], ks: Vec::new(), dicts: Vec::new(), stats: Stats::default() };
        let mut st: Vec<SlotRx> = (0..W::MAX_SLOTS).map(|_| SlotRx::default()).collect();
        for (ri, r) in recs.iter().enumerate() {
            if r.kind != rec::K_UP || (r.slot as usize) >= W::MAX_SLOTS || !keep(r.slot) {
                continue;
            }
            let Some((_, ptype, sender, seq)) = W::parse_header(&r.data) else { continue };
            if ptype != W::STATE || sender != r.slot {
                continue;
            }
            let s = &mut st[r.slot as usize];
            if let Some(l) = s.last_seq {
                if (seq.wrapping_sub(l) as i32) <= 0 {
                    continue; // not newer: the hub dropped it
                }
            }
            let body = &r.data[W::HDR_LEN..];
            let Some(p) = wire_s3::parse(body) else { continue };
            s.last_seq = Some(seq);
            match p.weapon.2 {
                0 => s.weapon = 0,
                2 => s.weapon = p.weapon.3,
                _ => {}
            }
            match p.melee.2 {
                0 => s.melee = 0,
                2 => s.melee = p.melee.3,
                3 => s.melee = s.weapon,
                _ => {}
            }
            let idx = f.slots[r.slot as usize].len() as u32;
            let mut anim = 0u8;
            if p.a_len >= 3 {
                let sec = &body[p.a_off..p.a_off + p.a_len];
                let head = anim2::peek(sec);
                if let Some(h) = head.filter(|h| h.is_k) {
                    let new_gen = s.rx.epoch_now() != Some(h.epoch) || s.dict.is_none();
                    if new_gen {
                        if let Some(d) = s.dict {
                            f.dicts[d as usize] = s.rx.dict.clone(); // the old generation's final table, before the reset
                        }
                    }
                    s.rx.epoch(h.epoch);
                    if new_gen {
                        f.dicts.push(Dict::default());
                        s.dict = Some(f.dicts.len() as u32 - 1);
                    }
                }
                match (head, s.rx.decode(sec)) {
                    (Some(h), Ok(l)) => {
                        f.stats.dw_max = f.stats.dw_max.max(l.len());
                        f.stats.dw_sum += l.len() as u64;
                        s.ms = Some(if h.is_k {
                            h.ms
                        } else {
                            match s.ms {
                                Some(last) => last.wrapping_add((h.ms_lo.wrapping_sub(last as u16) as i16) as i32 as u32),
                                None => h.ms_lo as u32,
                            }
                        });
                        if h.is_k {
                            let (kl, step, hoisted) = s.rx.k.parts();
                            f.ks.push(KSnap { l: kl, step, hoisted, kid: h.kid, ms_lo: h.ms_lo, skel: h.skel, epoch: h.epoch, dict: s.dict.unwrap_or(0) });
                            s.k = Some(f.ks.len() as u32 - 1);
                            anim = 1;
                            f.stats.k += 1;
                        } else {
                            anim = 2;
                            f.stats.d += 1;
                        }
                    }
                    (_, Err(anim2::Fail::NoBase)) => f.stats.no_base += 1,
                    _ => {
                        f.stats.refused += 1;
                        if head.is_some_and(|h| h.is_k) {
                            s.k = None; // the client dropped its keyframe (have = false) before the failed decode
                        }
                    }
                }
            } else {
                f.stats.no_anim += 1;
            }
            if anim != 0 {
                s.good = Some(idx);
            }
            f.stats.frames += 1;
            f.slots[r.slot as usize].push(Frame {
                t_ms: r.t_ms,
                rec: ri as u32,
                k: s.k.unwrap_or(u32::MAX),
                anim,
                list_from: s.good.unwrap_or(u32::MAX),
                ms: if s.good.is_some() { s.ms.unwrap_or(0) } else { 0 },
                weapon: s.weapon,
                melee: s.melee,
            });
        }
        for s in &st {
            if let Some(d) = s.dict {
                f.dicts[d as usize] = s.rx.dict.clone();
            }
        }
        f
    }

    pub fn is_empty(&self) -> bool {
        self.slots.iter().all(|v| v.is_empty())
    }

    /// The frame of `slot` shown at recording time `t_ms` (its last frame at or before it), None before its first.
    pub fn at(&self, slot: u8, t_ms: u32) -> Option<usize> {
        let v = self.slots.get(slot as usize)?;
        let n = v.partition_point(|f| f.t_ms <= t_ms);
        if n == 0 {
            None
        } else {
            Some(n - 1)
        }
    }

    /// The list `slot`'s receivers showed at frame `i`, with that keyframe's skeleton and dictionary epoch.
    pub fn list(&self, recs: &[Rec], slot: u8, i: usize) -> Option<(Vec<u32>, u32, u8)> {
        let v = &self.slots[slot as usize];
        let fr = v.get(i)?;
        let src = v.get(fr.list_from as usize)?;
        let ks = self.ks.get(src.k as usize)?;
        let l = match src.anim {
            1 => ks.l.clone(),
            2 => {
                let k = KStore::from_parts(ks.l.clone(), ks.step.clone(), ks.hoisted, ks.kid, ks.ms_lo)?;
                let body = &recs[src.rec as usize].data[W::HDR_LEN..];
                let p = wire_s3::parse(body)?;
                Rx::decode_d(&body[p.a_off..p.a_off + p.a_len], &k, &self.dicts[ks.dict as usize])?
            }
            _ => return None,
        };
        Some((l, ks.skel, ks.epoch))
    }

    /// Frame `i` of `slot` as a self-contained State body (eventBytes 0), its anim section a raw keyframe (a packed one when the raw one
    /// passes the client's section limit) with id `kid` and sender clock `ms`. None if the record is malformed.
    pub fn body(&self, recs: &[Rec], slot: u8, i: usize, kid: u8, ms: u32) -> Option<Vec<u8>> {
        let fr = self.slots[slot as usize].get(i)?;
        let body = &recs[fr.rec as usize].data[W::HDR_LEN..];
        let sec = self.list(recs, slot, i).and_then(|(l, skel, epoch)| anim2::standalone(&l, kid, ms, skel, epoch));
        wire_s3::self_contained(body, fr.weapon, fr.melee, sec.as_deref())
    }

    /// The frame of `slot` made from record `rec` (frames are in record order), None if that record is not one of its frames.
    pub fn by_rec(&self, slot: u8, rec: usize) -> Option<usize> {
        let v = self.slots.get(slot as usize)?;
        let n = v.partition_point(|f| (f.rec as usize) < rec);
        (n < v.len() && v[n].rec as usize == rec).then_some(n)
    }

    /// Normal playback: frame `i` with the list its receivers held as a raw keyframe, like `body`, but its events and shot count
    /// kept. Every State then stands alone: after a seek or a pause the puppet's pose comes with the first frame, never "the next keyframe".
    pub fn body_live(&self, recs: &[Rec], slot: u8, i: usize, kid: u8, ms: u32) -> Option<Vec<u8>> {
        let fr = self.slots[slot as usize].get(i)?;
        let body = &recs[fr.rec as usize].data[W::HDR_LEN..];
        let sec = self.list(recs, slot, i).and_then(|(l, skel, epoch)| anim2::standalone(&l, kid, ms, skel, epoch));
        wire_s3::self_contained_live(body, fr.weapon, fr.melee, sec.as_deref())
    }

    /// Test (matchd-replay frames): every frame's list from `list` (stored keyframes, deltas decoded again) against a second in-order
    /// decode, and every frame's self-contained body parsed back with its raw keyframe decoded. -> (frames checked, mismatches,
    /// bodies that failed, largest body).
    pub fn verify(&self, recs: &[Rec]) -> (u64, u64, u64, usize) {
        let (mut n, mut bad, mut bodies_bad, mut big) = (0u64, 0u64, 0u64, 0usize);
        for (slot, v) in self.slots.iter().enumerate() {
            let mut rx = Rx::default();
            let mut cur: Option<Vec<u32>> = None;
            for (i, fr) in v.iter().enumerate() {
                let body = &recs[fr.rec as usize].data[W::HDR_LEN..];
                let p = wire_s3::parse(body).unwrap();
                if p.a_len >= 3 {
                    let sec = &body[p.a_off..p.a_off + p.a_len];
                    if let Some(h) = anim2::peek(sec).filter(|h| h.is_k) {
                        rx.epoch(h.epoch);
                    }
                    if let Ok(l) = rx.decode(sec) {
                        cur = Some(l);
                    }
                }
                n += 1;
                let got = self.list(recs, slot as u8, i).map(|x| x.0);
                if got != cur {
                    bad += 1;
                    if std::env::var("T2R_FRAMES_DEBUG").is_ok() && bad <= 3 {
                        let (g, c) = (got.clone().unwrap_or_default(), cur.clone().unwrap_or_default());
                        let at = g.iter().zip(c.iter()).position(|(a, b)| a != b);
                        eprintln!("slot {} frame {} anim {} list_from {} k {}: len {} vs {}, first diff {:?} {:?}", slot, i, fr.anim, fr.list_from, fr.k, g.len(), c.len(), at, at.map(|a| (g[a], c[a])));
                    }
                }
                match self.body(recs, slot as u8, i, 3, 123_456) {
                    Some(b) => {
                        big = big.max(b.len());
                        let q = wire_s3::parse(&b);
                        let ok = q.as_ref().is_some_and(|q| {
                            let l2 = if q.a_len > 0 { Rx::default().decode(&b[q.a_off..q.a_off + q.a_len]).ok() } else { None };
                            q.pos == p.pos && !q.view.slow_same && l2 == got
                        });
                        if !ok {
                            bodies_bad += 1;
                        }
                    }
                    None => bodies_bad += 1,
                }
            }
        }
        (n, bad, bodies_bad, big)
    }
}
