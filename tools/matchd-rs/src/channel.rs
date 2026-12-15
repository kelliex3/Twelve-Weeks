//! Reliable event channel, one per link (winmm's event channel, same wire block). Port of tools/matchd/channel.py.
//!
//! Block: [u8 ackCount][ackCount x u32 id][u8 count][count x (u32 id, u8 type, u8 sender, u8 target, u8 size, data)].
//! Resend until acked, give up after 5 s, dedupe incoming ids (last 4096). The resend interval follows the link's measured
//! ack round trip (smoothed, plus four times its deviation), never under 0.1 s and never over RESEND_MAX_S. An event's first two
//! resends wait one interval each, every later one twice as long as the one before, up to RESEND_BACKOFF_S (a link that went quiet).
//! Round trip samples: the ack of an event that went out once; the ack of a resent one counts from its first copy while there is no
//! sample yet or when it comes too soon after the last copy to answer that one (a link slower than the interval would never give
//! a sample otherwise, every event going out twice). `fixed`: every resend 0.1 s after the last copy, the old interval.

use std::collections::{HashSet, VecDeque};

pub const RESEND_S: f64 = 0.1;
pub const RESEND_MAX_S: f64 = 0.4;
pub const RESEND_BACKOFF_S: f64 = 1.0;
pub const EXPIRE_S: f64 = 5.0;
pub const MAX_PAYLOAD: usize = 200;
pub const RECENT_CAP: usize = 4096;

#[derive(Clone, Debug)]
pub struct Pending {
    pub id: u32,
    pub etype: u8,
    pub sender: u8,
    pub target: u8,
    pub data: Vec<u8>,
    pub first: f64,
    pub last: f64,
    pub sends: u32,
}

/// (type, sender, target, data)
pub type Event = (u8, u8, u8, Vec<u8>);

#[derive(Default)]
pub struct EventChannel {
    pub pending: Vec<Pending>,
    pub acks: Vec<u32>,
    recent: VecDeque<u32>,
    recent_set: HashSet<u32>,
    next_id: u32,
    pub expired: u64,
    srtt: f64,
    rttvar: f64,
    pub resent: u64,
    pub fixed: bool,
}

fn wait(rto: f64, sends: u32, fixed: bool) -> f64 {
    if fixed {
        return RESEND_S;
    }
    (rto * f64::from(1u32 << sends.saturating_sub(2).min(4))).min(RESEND_BACKOFF_S.max(rto))
}

impl EventChannel {
    pub fn new() -> Self {
        EventChannel { next_id: 1, ..Default::default() }
    }

    pub fn with_fixed(fixed: bool) -> Self {
        EventChannel { fixed, ..Self::new() }
    }

    pub fn queue(&mut self, etype: u8, sender: u8, target: u8, data: &[u8], now: f64) {
        let data = data[..data.len().min(MAX_PAYLOAD)].to_vec();
        self.pending.push(Pending { id: self.next_id, etype, sender, target, data, first: now, last: 0.0, sends: 0 });
        self.next_id = self.next_id.wrapping_add(1);
        if self.next_id == 0 {
            self.next_id = 1;
        }
    }

    pub fn rto(&self) -> f64 {
        if self.srtt <= 0.0 {
            RESEND_S
        } else {
            (self.srtt + 4.0 * self.rttvar).clamp(RESEND_S, RESEND_MAX_S)
        }
    }

    fn sample(&mut self, rtt: f64) {
        if !(0.0..=EXPIRE_S).contains(&rtt) {
            return;
        }
        if self.srtt <= 0.0 {
            self.srtt = rtt.max(0.001);
            self.rttvar = rtt / 2.0;
        } else {
            self.rttvar = 0.75 * self.rttvar + 0.25 * (self.srtt - rtt).abs();
            self.srtt = (0.875 * self.srtt + 0.125 * rtt).max(0.001);
        }
    }

    /// True when a write would carry something (acks or an event due for (re)send).
    pub fn due(&self, now: f64) -> bool {
        if !self.acks.is_empty() {
            return true;
        }
        let rto = self.rto();
        self.pending.iter().any(|e| now - e.first <= EXPIRE_S && (e.last <= 0.0 || now - e.last >= wait(rto, e.sends, self.fixed)))
    }

    /// True when an event waits that was never sent yet (its first send), not counting the ones `routine` names.
    pub fn fresh(&self, now: f64, routine: fn(u8, &[u8]) -> bool) -> bool {
        self.pending.iter().any(|e| e.last <= 0.0 && now - e.first <= EXPIRE_S && !routine(e.etype, &e.data))
    }

    /// Event bytes per State: 700 keeps one State (12 + 175 + anim + events) well under a 1200 B datagram on tunnelled / VPN links
    /// (was 1024: a burst filled a State to ~1250 B on the wire). T2R_MATCHD_EVENT_CAP = another value (64..1024).
    pub fn write_block(&mut self, now: f64) -> Vec<u8> {
        self.write_block_cap(now, event_cap())
    }

    pub fn write_block_cap(&mut self, now: f64, cap: usize) -> Vec<u8> {
        let n0 = self.pending.len();
        self.pending.retain(|e| now - e.first <= EXPIRE_S);
        self.expired += (n0 - self.pending.len()) as u64;
        let mut out = Vec::new();
        // acks that fit (with the event count byte): a backlog bigger than the cap goes over several blocks instead of stalling the link
        let k = self.acks.len().min(255).min(cap.saturating_sub(2) / 4);
        if 1 + k * 4 > cap {
            return out;
        }
        out.push(k as u8);
        for a in &self.acks[..k] {
            out.extend_from_slice(&a.to_le_bytes());
        }
        self.acks.drain(..k);
        if out.len() + 1 > cap {
            return out;
        }
        let cpos = out.len();
        out.push(0);
        let mut count = 0usize;
        let rto = self.rto();
        let fixed = self.fixed;
        let mut resent = 0u64;
        for e in self.pending.iter_mut() {
            if e.last > 0.0 && now - e.last < wait(rto, e.sends, fixed) {
                continue;
            }
            let need = 8 + e.data.len();
            if out.len() + need > cap || count >= 255 {
                break;
            }
            out.extend_from_slice(&e.id.to_le_bytes());
            out.extend_from_slice(&[e.etype, e.sender, e.target, e.data.len() as u8]);
            out.extend_from_slice(&e.data);
            e.last = now;
            resent += (e.sends > 0) as u64;
            e.sends += 1;
            count += 1;
        }
        self.resent += resent;
        out[cpos] = count as u8;
        out
    }

    /// Apply acks, return the NEW events (duplicates acked, not returned). Bounds-checked like the Python: a short block
    /// ends the read where it runs out.
    pub fn read_block(&mut self, buf: &[u8]) -> Vec<Event> {
        self.read_block_at(buf, f64::NAN)
    }

    pub fn read_block_at(&mut self, buf: &[u8], now: f64) -> Vec<Event> {
        let mut out = Vec::new();
        let n = buf.len();
        let mut o = 0usize;
        if o >= n {
            return out;
        }
        let ackc = buf[o] as usize;
        o += 1;
        for _ in 0..ackc {
            if o + 4 > n {
                return out;
            }
            let a = u32::from_le_bytes(buf[o..o + 4].try_into().unwrap());
            o += 4;
            if let Some(i) = self.pending.iter().position(|e| e.id == a) {
                let e = self.pending.remove(i);
                if now.is_finite() {
                    if e.sends == 1 {
                        self.sample(now - e.last);
                    } else if e.sends > 1 && (self.srtt <= 0.0 || now - e.last < 0.5 * self.srtt) {
                        self.sample(now - e.first);
                    }
                }
            }
        }
        if o >= n {
            return out;
        }
        let cnt = buf[o] as usize;
        o += 1;
        for _ in 0..cnt {
            if o + 8 > n {
                return out;
            }
            let eid = u32::from_le_bytes(buf[o..o + 4].try_into().unwrap());
            let (et, snd, tgt, sz) = (buf[o + 4], buf[o + 5], buf[o + 6], buf[o + 7] as usize);
            o += 8;
            if o + sz > n {
                return out;
            }
            self.acks.push(eid);
            if !self.seen(eid) {
                out.push((et, snd, tgt, buf[o..o + sz].to_vec()));
            }
            o += sz;
        }
        out
    }

    fn seen(&mut self, eid: u32) -> bool {
        if self.recent_set.contains(&eid) {
            return true;
        }
        if self.recent.len() >= RECENT_CAP {
            if let Some(old) = self.recent.pop_front() {
                self.recent_set.remove(&old);
            }
        }
        self.recent.push_back(eid);
        self.recent_set.insert(eid);
        false
    }
}

fn event_cap() -> usize {
    static CAP: std::sync::OnceLock<usize> = std::sync::OnceLock::new();
    *CAP.get_or_init(|| std::env::var("T2R_MATCHD_EVENT_CAP").ok().and_then(|v| v.trim().parse::<usize>().ok()).unwrap_or(700).clamp(64, 1024))
}
