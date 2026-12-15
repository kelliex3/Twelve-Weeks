use crate::wire as W;
use std::collections::BTreeMap;

pub const MSG_BACKPACK: u8 = 0x5B;
pub const BP_TRACK: u8 = 0x54;
pub const BP_ROOT_TRACK: u8 = 0x55;
pub const BP_ROOT_SAMPLE: usize = 15;
pub const MSG_CAMOFS: u8 = 0x9F;
pub const PING_RELAY_S: f64 = 3.0;
const NEVER: f64 = f64::NEG_INFINITY;

pub const MSG_CUSTOM_LOOK: u8 = 0x59;
pub const MSG_GUN_MODELS: u8 = 0x5A;
pub const STATE_REFRESH_S: f64 = 5.0;
pub const STATE_TYPES: [u8; 2] = [MSG_CUSTOM_LOOK, MSG_GUN_MODELS];
pub const BP_SAMPLES: usize = 320;
pub const BP_SAMPLE: usize = 7;
pub const BP_CLIPS: u8 = 32;
pub const BP_REFRESH_S: f64 = 120.0;
const BP_WORDS: usize = BP_SAMPLES / 64;

pub fn dead(etype: u8, data: &[u8]) -> bool {
    etype == MSG_BACKPACK && data.len() >= 5 && data[0] == BP_ROOT_TRACK && data.len() < 6 + data[4] as usize * BP_ROOT_SAMPLE
}

pub fn track_chunk(etype: u8, data: &[u8]) -> Option<(u8, usize, usize)> {
    if etype != MSG_BACKPACK || data.len() < 6 || data[0] != BP_TRACK {
        return None;
    }
    let (clip, i0, n) = (data[1], data[2] as usize | (data[3] as usize) << 8, data[4] as usize);
    (clip < BP_CLIPS && i0 + n <= BP_SAMPLES && data.len() >= 6 + n * BP_SAMPLE).then_some((clip, i0, n))
}

pub fn routine(etype: u8, data: &[u8]) -> bool {
    etype == W::EV_PING
        || etype == MSG_CAMOFS
        || STATE_TYPES.contains(&etype)
        || (etype == MSG_BACKPACK && matches!(data.first(), Some(&BP_TRACK) | Some(&BP_ROOT_TRACK)))
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub struct Parts {
    pub dead: bool,
    pub flush: bool,
    pub resend: bool,
    pub ping: bool,
    pub team: bool,
    pub repeats: bool,
}

impl Parts {
    pub const NONE: Parts = Parts { dead: false, flush: false, resend: false, ping: false, team: false, repeats: false };
    pub const SAFE: Parts = Parts { dead: true, flush: true, resend: true, ..Parts::NONE };
    pub const ALL: Parts = Parts { dead: true, flush: true, resend: true, ping: true, team: true, repeats: true };

    pub fn parse(v: Option<&str>) -> Parts {
        let Some(v) = v.map(str::trim) else { return Parts::SAFE };
        match v {
            "" | "safe" => Parts::SAFE,
            "0" | "off" => Parts::NONE,
            "1" | "all" => Parts::ALL,
            _ => {
                let mut p = Parts::NONE;
                for w in v.split(',').map(str::trim) {
                    match w {
                        "safe" => p = Parts { dead: true, flush: true, resend: true, ..p },
                        "dead" => p.dead = true,
                        "flush" => p.flush = true,
                        "resend" => p.resend = true,
                        "ping" => p.ping = true,
                        "team" => p.team = true,
                        "repeats" => p.repeats = true,
                        _ => {}
                    }
                }
                p
            }
        }
    }

    pub fn from_env() -> Parts {
        Parts::parse(std::env::var("T2R_MATCHD_EVTRIM").ok().as_deref())
    }

    pub fn names(self) -> String {
        let all = [
            (self.dead, "dead"),
            (self.flush, "flush"),
            (self.resend, "resend"),
            (self.ping, "ping"),
            (self.team, "team"),
            (self.repeats, "repeats"),
        ];
        let on: Vec<&str> = all.iter().filter(|x| x.0).map(|x| x.1).collect();
        if on.is_empty() {
            "off".into()
        } else {
            on.join(",")
        }
    }
}

#[derive(Clone, Copy, Debug, Default)]
pub struct TrimStats {
    pub dead: u64,
    pub ping_replies: u64,
    pub ping_requests: u64,
    pub team: u64,
    pub repeats: u64,
    pub bytes: u64,
}

struct Seen {
    val: Vec<u8>,
    at: [f64; W::MAX_SLOTS],
}

struct Track {
    val: Vec<[u8; BP_SAMPLE - 1]>,
    have: [u64; BP_WORDS],
    got: [[u64; BP_WORDS]; W::MAX_SLOTS],
    since: [f64; W::MAX_SLOTS],
}

#[derive(Default)]
pub struct Repeats {
    seen: BTreeMap<(u8, u8), Seen>,
    tracks: BTreeMap<(u8, u8), Track>,
}

impl Repeats {
    pub fn len(&self) -> usize {
        self.seen.len() + self.tracks.len()
    }

    pub fn is_empty(&self) -> bool {
        self.seen.is_empty() && self.tracks.is_empty()
    }

    pub fn note(&mut self, sender: u8, etype: u8, data: &[u8]) {
        let Some((clip, i0, n)) = track_chunk(etype, data) else { return };
        let t = self.tracks.entry((sender, clip)).or_insert_with(|| Track {
            val: vec![[0; BP_SAMPLE - 1]; BP_SAMPLES],
            have: [0; BP_WORDS],
            got: [[0; BP_WORDS]; W::MAX_SLOTS],
            since: [NEVER; W::MAX_SLOTS],
        });
        for j in 0..n {
            let e = &data[6 + j * BP_SAMPLE..6 + (j + 1) * BP_SAMPLE];
            if e[0] == 0 {
                continue;
            }
            let (i, bit) = ((i0 + j) / 64, 1u64 << ((i0 + j) % 64));
            if t.have[i] & bit == 0 || t.val[i0 + j][..] != e[1..] {
                t.val[i0 + j].copy_from_slice(&e[1..]);
                t.have[i] |= bit;
                for g in t.got.iter_mut() {
                    g[i] &= !bit;
                }
            }
        }
    }

    pub fn pass(&mut self, sender: u8, to: u8, etype: u8, data: &[u8], now: f64) -> bool {
        let r = to as usize;
        if r >= W::MAX_SLOTS {
            return true;
        }
        if let Some((clip, i0, n)) = track_chunk(etype, data) {
            let Some(t) = self.tracks.get_mut(&(sender, clip)) else { return true };
            if now - t.since[r] >= BP_REFRESH_S {
                t.since[r] = now;
                t.got[r] = [0; BP_WORDS];
            }
            let mut news = false;
            for j in (0..n).filter(|j| data[6 + j * BP_SAMPLE] != 0) {
                let (i, bit) = ((i0 + j) / 64, 1u64 << ((i0 + j) % 64));
                news |= t.got[r][i] & bit == 0;
                t.got[r][i] |= bit;
            }
            return news;
        }
        if !STATE_TYPES.contains(&etype) {
            return true;
        }
        let e = self.seen.entry((sender, etype)).or_insert_with(|| Seen { val: Vec::new(), at: [NEVER; W::MAX_SLOTS] });
        if e.val != data {
            e.val = data.to_vec();
            e.at = [NEVER; W::MAX_SLOTS];
        }
        if now - e.at[r] < STATE_REFRESH_S {
            return false;
        }
        e.at[r] = now;
        true
    }

    pub fn forget(&mut self, slot: u8) {
        self.seen.retain(|k, _| k.0 != slot);
        self.tracks.retain(|k, _| k.0 != slot);
        let r = slot as usize;
        if r < W::MAX_SLOTS {
            for e in self.seen.values_mut() {
                e.at[r] = NEVER;
            }
            for t in self.tracks.values_mut() {
                t.got[r] = [0; BP_WORDS];
                t.since[r] = NEVER;
            }
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn chunk(clip: u8, i0: u16, n: u8, fill: u8) -> Vec<u8> {
        let mut b = vec![BP_TRACK, clip, i0 as u8, (i0 >> 8) as u8, n, 0];
        for _ in 0..n {
            b.push(1);
            b.extend_from_slice(&[fill; BP_SAMPLE - 1]);
        }
        b
    }

    fn go(r: &mut Repeats, sender: u8, to: &[u8], data: &[u8], now: f64) -> Vec<bool> {
        r.note(sender, MSG_BACKPACK, data);
        to.iter().map(|&t| r.pass(sender, t, MSG_BACKPACK, data, now)).collect()
    }

    #[test]
    fn a_short_root_chunk_is_dead_and_a_whole_one_is_not() {
        let mut b = vec![BP_ROOT_TRACK, 1, 0, 0, 16, 0];
        b.resize(200, 7);
        assert!(dead(MSG_BACKPACK, &b));
        b.resize(6 + 16 * BP_ROOT_SAMPLE, 7);
        assert!(!dead(MSG_BACKPACK, &b));
        let mut c = vec![BP_ROOT_TRACK, 1, 0, 0, 12, 0];
        c.resize(6 + 12 * BP_ROOT_SAMPLE, 7);
        assert!(!dead(MSG_BACKPACK, &c));
        assert!(!dead(MSG_BACKPACK, &chunk(1, 0, 24, 3)));
        assert!(!dead(0x5C, &b[..200]));
    }

    #[test]
    fn parts_parse() {
        assert_eq!(Parts::parse(None), Parts::SAFE);
        assert_eq!(Parts::parse(Some(" safe ")), Parts::SAFE);
        assert_eq!(Parts::parse(Some("0")), Parts::NONE);
        assert_eq!(Parts::parse(Some("1")), Parts::ALL);
        assert_eq!(Parts::parse(Some("all")), Parts::ALL);
        assert_eq!(Parts::parse(Some("safe,ping")), Parts { ping: true, ..Parts::SAFE });
        assert_eq!(Parts::parse(Some("dead, team,bogus")), Parts { dead: true, team: true, ..Parts::NONE });
        assert_eq!(Parts::parse(Some("dead,flush,resend,ping,team,repeats")), Parts::ALL);
        assert_eq!(Parts::SAFE.names(), "dead,flush,resend");
        assert_eq!(Parts::NONE.names(), "off");
    }

    #[test]
    fn routine_types_do_not_include_combat() {
        assert!(routine(W::EV_PING, &[0; 7]));
        assert!(routine(MSG_CAMOFS, &[0; 36]));
        assert!(routine(MSG_CUSTOM_LOOK, &[0; 24]));
        assert!(routine(MSG_BACKPACK, &chunk(1, 0, 24, 3)));
        assert!(!routine(MSG_BACKPACK, &[1, 2, 3]));
        assert!(!routine(W::EV_DEATH, &[0; 11]));
        assert!(!routine(0x6C, &[1, 0, 0, 2]));
        assert!(!routine(0x4B, &[4; 10]));
    }

    #[test]
    fn a_chunk_goes_only_to_receivers_that_lack_one_of_its_samples() {
        let mut r = Repeats::default();
        let a = chunk(1, 0, 24, 3);
        assert_eq!(go(&mut r, 2, &[0, 1], &a, 10.0), [true, true]);
        assert_eq!(go(&mut r, 2, &[0, 1], &a, 20.0), [false, false], "the whole track again after a close: nothing new");
        assert_eq!(go(&mut r, 2, &[0], &chunk(1, 10, 14, 3), 21.0), [false], "the same samples under other chunk borders");
        assert_eq!(go(&mut r, 2, &[0], &chunk(1, 10, 24, 3), 21.0), [true], "ten samples past the ones it holds");
        assert_eq!(go(&mut r, 3, &[0], &a, 22.0), [true], "another sender's track is its own");
        assert_eq!(go(&mut r, 2, &[0], &chunk(2, 0, 24, 3), 22.0), [true], "another clip is its own");
    }

    #[test]
    fn a_changed_sample_sends_its_chunk_to_everyone_once() {
        let mut r = Repeats::default();
        let (a, b) = (chunk(1, 0, 24, 3), chunk(1, 24, 24, 3));
        go(&mut r, 2, &[0, 1], &a, 10.0);
        go(&mut r, 2, &[0, 1], &b, 10.0);
        let mut a2 = a.clone();
        a2[6 + 5 * BP_SAMPLE + 2] = 9;
        assert_eq!(go(&mut r, 2, &[0, 1], &a2, 11.0), [true, true]);
        assert_eq!(go(&mut r, 2, &[0, 1], &a2, 12.0), [false, false]);
        assert_eq!(go(&mut r, 2, &[0, 1], &b, 12.0), [false, false], "the untouched chunk stays home");
        assert_eq!(go(&mut r, 2, &[0, 1], &a, 13.0), [true, true], "back to the old value is a change too");
    }

    #[test]
    fn holes_carry_nothing() {
        let mut r = Repeats::default();
        let mut h = chunk(1, 0, 4, 3);
        for j in 0..4 {
            h[6 + j * BP_SAMPLE] = 0;
        }
        assert_eq!(go(&mut r, 2, &[0], &h, 10.0), [false], "a chunk of holes changes nothing at the receiver");
        h[6] = 1;
        assert_eq!(go(&mut r, 2, &[0], &h, 10.0), [true]);
    }

    #[test]
    fn a_track_is_sent_again_after_the_refresh() {
        let mut r = Repeats::default();
        let a = chunk(1, 0, 24, 3);
        assert_eq!(go(&mut r, 2, &[0], &a, 10.0), [true]);
        assert_eq!(go(&mut r, 2, &[0], &a, 10.0 + BP_REFRESH_S - 1.0), [false]);
        assert_eq!(go(&mut r, 2, &[0], &a, 10.0 + BP_REFRESH_S), [true]);
        assert_eq!(go(&mut r, 2, &[0], &a, 11.0 + BP_REFRESH_S), [false]);
    }

    #[test]
    fn chunks_the_receiver_would_refuse_pass_untouched() {
        let mut r = Repeats::default();
        let mut cut = chunk(1, 0, 24, 3);
        cut.truncate(60);
        assert!(track_chunk(MSG_BACKPACK, &cut).is_none());
        assert_eq!(go(&mut r, 2, &[0], &cut, 10.0), [true]);
        assert_eq!(go(&mut r, 2, &[0], &cut, 11.0), [true]);
        assert!(track_chunk(MSG_BACKPACK, &chunk(1, 310, 24, 3)).is_none(), "past the end of the track");
        assert!(track_chunk(MSG_BACKPACK, &chunk(BP_CLIPS, 0, 4, 3)).is_none());
        assert!(r.is_empty());
    }

    #[test]
    fn an_unchanged_state_goes_once_per_receiver_until_the_refresh() {
        let mut r = Repeats::default();
        let (a, b) = ([4u8; 24], [5u8; 24]);
        assert!(r.pass(2, 0, MSG_CUSTOM_LOOK, &a, 10.0));
        assert!(r.pass(2, 1, MSG_CUSTOM_LOOK, &a, 10.0));
        assert!(!r.pass(2, 0, MSG_CUSTOM_LOOK, &a, 11.0));
        assert!(r.pass(2, 0, MSG_GUN_MODELS, &a, 11.0), "each type is its own state");
        assert!(r.pass(3, 0, MSG_CUSTOM_LOOK, &a, 11.0), "each sender is its own state");
        assert!(r.pass(2, 0, MSG_CUSTOM_LOOK, &b, 12.0));
        assert!(r.pass(2, 1, MSG_CUSTOM_LOOK, &b, 12.0));
        assert!(r.pass(2, 0, MSG_CUSTOM_LOOK, &a, 13.0), "back to the old value is a change");
        assert!(!r.pass(2, 0, MSG_CUSTOM_LOOK, &a, 13.0 + STATE_REFRESH_S - 0.1));
        assert!(r.pass(2, 0, MSG_CUSTOM_LOOK, &a, 13.0 + STATE_REFRESH_S));
        assert!(r.pass(2, 0, 0x42, &a, 14.0) && r.pass(2, 0, 0x42, &a, 14.0), "a type that is not listed always goes");
    }

    #[test]
    fn a_player_that_leaves_is_forgotten_both_ways() {
        let mut r = Repeats::default();
        let a = chunk(1, 0, 24, 3);
        go(&mut r, 2, &[0, 3], &a, 10.0);
        go(&mut r, 3, &[0, 2], &a, 10.0);
        assert!(r.pass(3, 2, MSG_CUSTOM_LOOK, &[4; 24], 10.0));
        r.forget(2);
        assert_eq!(r.len(), 2);
        assert_eq!(go(&mut r, 2, &[0], &a, 11.0), [true], "the returning sender's track goes again");
        assert_eq!(go(&mut r, 3, &[0, 2], &a, 11.0), [false, true], "and it gets the others' again");
        assert!(r.pass(3, 2, MSG_CUSTOM_LOOK, &[4; 24], 11.0));
    }
}
