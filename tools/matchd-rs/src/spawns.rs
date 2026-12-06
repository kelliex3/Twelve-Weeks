//! Respawn spawner picker on the server: port of tools/matchd/spawns.py (itself a port of the ext's host picker, spn_eval with
//! the 2013 weights and the exposure memory), with the world inputs reported by the clients instead of the host's own rays:
//!
//!   ext -> server (event target 0, consumed by the match server), MSG_SRVSPN
//!     op 1  spawner table chunk: [1][map][n total][first][k][k x (f32 x, y, z, f32 fwd x, fwd z)]
//!     op 2  visibility from MY eye: [2][n][u8 Strategist level] + 4 bitmaps of (n + 7) / 8 bytes each (bit c - 1 = spawner c,
//!           little endian): seen now, seen from my place in 1.2/2.4 s, blocked (mine / lockbox within 10 m), bad (inside geometry)
//!     op 3  Interrogation: [3][flags: bit 0/1 team 0/1 has located the enemy lockbox, bit 2/3 position of lockbox 0/1 known] + 2 x 3 f32
//!
//! Interrogation rules (as the ext's host picker): a located enemy lockbox keeps a team's spawns 30 m away, and once either one is located
//! every team respawns only in its own half of the map (the half nearer its own lockbox); while one team has all its intel, its players
//! killed at the enemy lockbox and the defenders get the places of `int_phase_pick`.
//!
//! Every number is the ext's. Times are seconds.

use crate::log::PLog;
use crate::rng::Rng;
use std::collections::{BTreeMap, BTreeSet};

pub const SPN_MAX: usize = 192;
const SEEN_S: f64 = 2.5;
const PRED_S: f64 = 3.5;
const HIST_S: f64 = 12.0;
const VIS_OK_S: f64 = 6.0;
const DEATH_S: f64 = 15.0;
const DEATH13_S: f64 = 40.0;
const RESV_S: f64 = 3.0;
const RESV5_S: f64 = 5.0;
const MAGNET: f64 = 200.0;
const BAND: f64 = 30.0; // rating band the pick is drawn from
const INT_KEEP_M: f64 = 30.0; // a located enemy lockbox
const NEAR_M: f64 = 30.0; // an attacker died "near the enemy lockbox"
const RUN_S_PER_M: f64 = 1.3 / 5.0; // run time = straight distance * 1.3 / 5 m/s
const CLOSE_S: (f64, f64) = (5.0, 10.0);
const FAR_MAX_S: f64 = 12.0;
const BIG: f64 = 1e9;
const HARD_MIN_M: f64 = 25.0; // no living enemy this close to a qualifying spawner (small maps: at most 55 % of the map's spread, never under 14 m)
const BACK_M: f64 = 35.0; // a spawner behind an enemy's back within this range does not qualify
const BACK_DOT: f64 = -0.25; // (spawner - enemy) . enemy facing below this = behind the enemy
const LATE_MATE_W: f64 = 45.0; // late joiner: pull towards a living teammate that is itself away from the enemies

/// Spawner bit masks (up to SPN_MAX bits).
#[derive(Clone, Copy, Default, PartialEq, Eq, Debug)]
pub struct Mask(pub [u64; 3]);

impl Mask {
    pub fn from_le(b: &[u8]) -> Mask {
        let mut m = [0u64; 3];
        for (i, &v) in b.iter().enumerate().take(24) {
            m[i / 8] |= (v as u64) << ((i % 8) * 8);
        }
        Mask(m)
    }
    pub fn has(&self, c: usize) -> bool {
        let i = c - 1;
        i < SPN_MAX && self.0[i / 64] >> (i % 64) & 1 == 1
    }
    pub fn any(&self) -> bool {
        self.0.iter().any(|&w| w != 0)
    }
    pub fn count(&self) -> u32 {
        self.0.iter().map(|w| w.count_ones()).sum()
    }
    pub fn or(&mut self, o: &Mask) {
        for i in 0..3 {
            self.0[i] |= o.0[i];
        }
    }
}

pub fn fall(d: f64, mn: f64, mx: f64) -> f64 {
    let t = (d - mn) / (mx - mn);
    1.0 - if t < 0.0 {
        0.0
    } else if t > 1.0 {
        1.0
    } else {
        t
    }
}

pub fn dist(a: [f64; 3], b: [f64; 3]) -> f64 {
    let (dx, dz, dy) = (a[0] - b[0], a[2] - b[2], (a[1] - b[1]) * 0.5);
    (dx * dx + dy * dy + dz * dz).sqrt()
}

/// g_trk: smoothed xz velocity from the net samples (clamped to 8 m/s).
#[derive(Clone, Default)]
pub struct Track {
    p: [f64; 3],
    v: [f64; 2],
    t: f64,
    ok: bool,
}

impl Track {
    pub fn update(&mut self, w: [f64; 3], now: f64) {
        if !self.ok {
            *self = Track { p: w, v: [0.0, 0.0], t: now, ok: true };
            return;
        }
        let (dx, dz) = (w[0] - self.p[0], w[2] - self.p[2]);
        if dx * dx + dz * dz < 0.0025 {
            return;
        }
        let dt = now - self.t;
        if 0.02 < dt && dt < 0.6 {
            let (mut vx, mut vz) = (dx / dt, dz / dt);
            let sp = vx.hypot(vz);
            if sp > 8.0 {
                vx *= 8.0 / sp;
                vz *= 8.0 / sp;
            }
            self.v = [0.5 * self.v[0] + 0.5 * vx, 0.5 * self.v[1] + 0.5 * vz];
        } else {
            self.v = [0.0, 0.0];
        }
        self.p = w;
        self.t = now;
    }
}

/// Interrogation: what the picker has to know (boxes / located from the clients' op 3, the rest from the daemon's progress report).
#[derive(Clone, Default)]
pub struct IntInfo {
    pub on: bool,
    pub boxes: [Option<[f64; 3]>; 2],
    pub rev: [bool; 2],
    pub full: [bool; 2],
    pub stages: [i64; 2],
    pub team_n: [usize; 2],
}

impl IntInfo {
    /// (role of `team`: 1 attacker, 2 defender; the lockbox being opened; the attackers' own lockbox)
    fn phase(&self, team: usize) -> Option<(u8, [f64; 3], [f64; 3])> {
        if !self.on || self.full[0] == self.full[1] {
            return None;
        }
        let att = if self.full[0] { 0 } else { 1 };
        if self.stages[att] >= 3 {
            return None;
        }
        Some((if att == team { 1 } else { 2 }, self.boxes[att ^ 1]?, self.boxes[att]?))
    }

    fn zones(&self) -> bool {
        self.on && (self.rev[0] || self.rev[1])
    }

    /// the spawner lies in the other team's half
    fn wrong_half(&self, p: [f64; 3], team: usize) -> bool {
        match (self.zones(), self.boxes[team], self.boxes[team ^ 1]) {
            (true, Some(a), Some(b)) => flat(b, p) < flat(a, p),
            _ => false,
        }
    }

    fn near_enemy_box(&self, p: [f64; 3], team: usize) -> bool {
        self.on && self.rev[team] && self.boxes[team ^ 1].map_or(false, |b| flat(b, p) < INT_KEEP_M)
    }
}

pub fn flat(a: [f64; 3], b: [f64; 3]) -> f64 {
    (a[0] - b[0]).hypot(a[2] - b[2])
}

/// Lockbox phase (int_phase_spawn.h): index into `c` (place, allowed), None = the normal pick.
#[allow(clippy::too_many_arguments)]
pub fn int_phase_pick(
    role: u8,
    own_n: usize,
    enemy_n: usize,
    streak: u32,
    near: bool,
    c: &[([f64; 3], bool)],
    target: [f64; 3],
    home: [f64; 3],
    rnd: u32,
) -> Option<(usize, &'static str)> {
    let mid = [(target[0] + home[0]) * 0.5, (target[1] + home[1]) * 0.5, (target[2] + home[2]) * 0.5];
    let min_by = |f: &dyn Fn([f64; 3]) -> f64| -> Option<usize> {
        c.iter().enumerate().filter(|(_, x)| x.1).min_by(|a, b| f(a.1 .0).total_cmp(&f(b.1 .0))).map(|(i, _)| i)
    };
    let run = |p: [f64; 3]| flat(p, target) * RUN_S_PER_M;
    let (how, r) = match role {
        1 if !near => return None,
        1 if (own_n <= 1 && enemy_n <= 1) || rnd & 1 == 1 => ("attacker: middle", min_by(&|p| flat(p, mid))),
        1 => ("attacker: own side", min_by(&|p| flat(p, home))),
        // the longest run up to FAR_MAX_S; none = the shortest one above it
        2 if streak >= 2 || own_n >= 3 => ("defender: far", min_by(&|p| if run(p) <= FAR_MAX_S { -run(p) } else { run(p) })),
        2 if rnd & 1 == 1 => ("defender: middle", min_by(&|p| flat(p, mid))),
        2 => (
            "defender: close",
            min_by(&|p| {
                let t = run(p);
                if t < CLOSE_S.0 {
                    CLOSE_S.0 - t + 100.0
                } else if t > CLOSE_S.1 {
                    t - CLOSE_S.1 + 100.0
                } else {
                    (t - 7.5).abs()
                }
            }),
        ),
        _ => return None,
    };
    r.map(|i| (i, how))
}

/// One spawner that passed the keep-away rules.
struct Cand {
    c: usize,
    sc: f64,
    den: f64,
    tier: u8, // bit 0: every hard rule, bit 1: and not exposed
    seen: bool,
    exposed: bool,
    near_death: bool,
    back: bool, // behind an enemy's back within BACK_M
}

pub struct SpawnPicker {
    log: PLog,
    pub spn: Vec<[f64; 3]>, // index c (1..=n); [0] unused
    fwd: Vec<[f64; 2]>,
    pub n: usize,
    pub spread: f64,
    chunks: BTreeMap<usize, [f64; 5]>,
    table_from: Option<u8>,
    pub seen_until: [Vec<f64>; 2],
    pred_until: [Vec<f64>; 2],
    hist_until: [Vec<f64>; 2],
    hist_d: [Vec<f64>; 2],
    vis_at: [f64; 2],
    blocked: BTreeMap<u8, (Mask, f64)>,
    bad: Mask,
    strat: BTreeMap<u8, u8>,
    deaths: Vec<([f64; 3], f64, u8)>, // (pos, at, team), last 8
    used: Vec<f64>,
    resv: BTreeMap<u8, ([f64; 3], f64, f64)>, // slot -> (pos, until, until5)
    pub wait: BTreeMap<u8, f64>,              // slot -> first deferral time
    trk: BTreeMap<u8, Track>,
    face: BTreeMap<u8, [f64; 2]>, // slot -> unit xz facing from its State (body or camera rotation)
    /// slots whose next pick is a late joiner's first spawn (set by game.rs, cleared on commit)
    pub late: BTreeSet<u8>,
    logged: u32,
    logged_odd: u32,
    pub int: IntInfo,
    box_rep: [BTreeMap<u8, [f64; 3]>; 2], // lockbox places by reporting slot: the place most clients name counts
    rev_rep: BTreeMap<u8, (u8, bool)>,    // slot -> (team, "we located the enemy lockbox")
    last_death: BTreeMap<u8, [f64; 3]>,
    streak: [u32; 2],                  // deaths of a team in a row without the other team losing a player
    hist: BTreeMap<u8, Vec<usize>>,    // the slot's last 3 spawners, newest first
    team_hist: [Vec<usize>; 2],        // the team's last 4
}

/// (pos, team) of the living players by slot.
pub type Living = BTreeMap<u8, ([f64; 3], u8)>;

impl SpawnPicker {
    pub fn new(log: PLog) -> SpawnPicker {
        let z = || vec![0.0; SPN_MAX + 1];
        SpawnPicker {
            log,
            spn: vec![[0.0; 3]; SPN_MAX + 1],
            fwd: vec![[0.0; 2]; SPN_MAX + 1],
            n: 0,
            spread: 0.0,
            chunks: BTreeMap::new(),
            table_from: None,
            seen_until: [z(), z()],
            pred_until: [z(), z()],
            hist_until: [z(), z()],
            hist_d: [z(), z()],
            vis_at: [0.0, 0.0],
            blocked: BTreeMap::new(),
            bad: Mask::default(),
            strat: BTreeMap::new(),
            deaths: Vec::new(),
            used: z(),
            resv: BTreeMap::new(),
            wait: BTreeMap::new(),
            trk: BTreeMap::new(),
            face: BTreeMap::new(),
            late: BTreeSet::new(),
            logged: 0,
            logged_odd: 0,
            int: IntInfo::default(),
            box_rep: [BTreeMap::new(), BTreeMap::new()],
            rev_rep: BTreeMap::new(),
            last_death: BTreeMap::new(),
            streak: [0; 2],
            hist: BTreeMap::new(),
            team_hist: [Vec::new(), Vec::new()],
        }
    }

    /// rows: [(x, y, z, fx, fz)] for spawners first.. (1-based).
    pub fn table_chunk(&mut self, slot: u8, n: usize, first: usize, rows: &[[f64; 5]]) {
        if !(2..=SPN_MAX).contains(&n) || first < 1 {
            return;
        }
        if self.n > 0 && self.table_from.is_some() {
            let same = rows.iter().enumerate().all(|(i, r)| {
                let c = first + i;
                c <= self.n && dist(self.spn[c], [r[0], r[1], r[2]]) < 0.5
            });
            if !same {
                self.log.line(&format!("spawn pick: slot {}'s spawner table differs from slot {}'s - ignored", slot, self.table_from.unwrap()));
            }
            return;
        }
        for (i, r) in rows.iter().enumerate() {
            self.chunks.insert(first + i, *r);
        }
        if (1..=n).all(|c| self.chunks.contains_key(&c)) {
            for c in 1..=n {
                let r = self.chunks[&c];
                self.spn[c] = [r[0], r[1], r[2]];
                self.fwd[c] = [r[3], r[4]];
            }
            self.n = n;
            self.table_from = Some(slot);
            let mut sp: f64 = 0.0;
            for i in 1..=n {
                for j in i + 1..=n {
                    sp = sp.max((self.spn[i][0] - self.spn[j][0]).hypot(self.spn[i][2] - self.spn[j][2]));
                }
            }
            self.spread = sp;
            self.log.line(&format!("spawn pick: {} spawners from slot {} (spread {:.0} m)", n, slot, sp));
        }
    }

    #[allow(clippy::too_many_arguments)]
    pub fn vis_report(&mut self, slot: u8, team: u8, pos: Option<[f64; 3]>, seen: Mask, pred: Mask, blocked: Mask, bad: Mask, strat: u8, now: f64) {
        if team > 1 {
            return;
        }
        let t = team as usize;
        self.vis_at[t] = now;
        for c in 1..=self.n.min(SPN_MAX) {
            let d = pos.map(|p| dist(p, self.spn[c])).unwrap_or(0.0);
            if seen.has(c) {
                self.seen_until[t][c] = now + SEEN_S;
                if self.hist_until[t][c] <= now || d < self.hist_d[t][c] {
                    self.hist_d[t][c] = d;
                }
                self.hist_until[t][c] = now + HIST_S;
            }
            if pred.has(c) {
                self.pred_until[t][c] = now + PRED_S;
                self.hist_until[t][c] = now + HIST_S;
                self.hist_d[t][c] = d;
            }
        }
        self.blocked.insert(slot, (blocked, now));
        if bad.any() && !self.bad.any() {
            self.log.line(&format!("spawn check: slot {} reports bad spawners mask {:x}{:016x}{:016x}", slot, bad.0[2], bad.0[1], bad.0[0]));
        }
        self.bad.or(&bad);
        self.strat.insert(slot, strat);
    }

    pub fn note_position(&mut self, slot: u8, pos: [f64; 3], now: f64) {
        self.trk.entry(slot).or_default().update(pos, now);
    }

    /// Facing of a slot from a rotation quaternion (x, y, z, w; forward = +z rotated by it). Garbage (not unit, not finite) is dropped.
    pub fn note_rotation(&mut self, slot: u8, q: [f64; 4]) {
        if !q.iter().all(|v| v.is_finite()) {
            return;
        }
        let (fx, fz) = (2.0 * (q[0] * q[2] + q[3] * q[1]), 1.0 - 2.0 * (q[0] * q[0] + q[1] * q[1]));
        let l = fx.hypot(fz);
        if l > 0.1 && l.is_finite() {
            self.face.insert(slot, [fx / l, fz / l]);
        }
    }

    pub fn forget_slot(&mut self, slot: u8) {
        self.face.remove(&slot);
        self.late.remove(&slot);
    }

    /// op 3 of a client. A place must lie in the map (the spawner table's surroundings); what most clients say counts.
    pub fn int_report(&mut self, slot: u8, team: u8, flags: u8, boxes: [[f64; 3]; 2]) {
        if self.n < 2 || team > 1 {
            return;
        }
        for t in 0..2 {
            let b = boxes[t];
            if flags >> (2 + t) & 1 == 0 || !b.iter().all(|v| v.is_finite()) || !(1..=self.n).any(|c| flat(self.spn[c], b) < 60.0) {
                continue;
            }
            self.box_rep[t].insert(slot, b);
            let votes = |p: [f64; 3]| self.box_rep[t].values().filter(|&&q| flat(p, q) < 1.0).count();
            if self.int.boxes[t].map_or(true, |old| votes(b) > votes(old)) {
                self.int.boxes[t] = Some(b);
                self.log.line(&format!("spawn pick: lockbox of team {} at {:.1} {:.1} {:.1} (slot {})", t, b[0], b[1], b[2], slot));
            }
        }
        // a client speaks for its own team only: "we located the enemy lockbox"
        let t = team as usize;
        self.rev_rep.insert(slot, (team, flags >> t & 1 == 1));
        let rev = self.rev_rep.values().any(|&r| r == (team, true)); // (not latched: a client may still hold the last match's state at the start)
        let new = rev && !self.int.rev[t];
        self.int.rev[t] = rev;
        if new {
            self.log.line(&format!("spawn pick: team {} located the enemy lockbox (slot {}) - every team respawns in its own half", t, slot));
        }
    }

    pub fn note_death(&mut self, slot: u8, pos: [f64; 3], team: u8, now: f64) {
        self.last_death.insert(slot, pos);
        self.streak[(team & 1) as usize] += 1;
        self.streak[(team & 1) as usize ^ 1] = 0;
        self.deaths.push((pos, now, team));
        if self.deaths.len() > 8 {
            let k = self.deaths.len() - 8;
            self.deaths.drain(..k);
        }
    }

    fn excluded(&self, c: usize, now: f64) -> bool {
        let nbad = self.bad.count() as usize;
        if self.bad.has(c) && nbad * 2 <= self.n {
            return true; // ext: more than half 'bad' = rays distrusted, none excluded
        }
        self.blocked.values().any(|(m, at)| m.has(c) && now - at < 3.0)
    }

    /// players: living players (fresh positions). Returns (spawner or 0, qualified).
    pub fn eval(&mut self, slot: u8, players: &Living, team_of: &dyn Fn(u8) -> u8, now: f64, commit: bool, rng: &mut Rng) -> (usize, bool) {
        let r = self.eval_in(slot, players, team_of, now, commit, rng, false);
        if r.0 == 0 && self.n >= 2 && self.int.zones() {
            // the team's half has no usable spawner: the whole map
            return self.eval_in(slot, players, team_of, now, commit, rng, true);
        }
        r
    }

    #[allow(clippy::too_many_arguments)]
    fn eval_in(&mut self, slot: u8, players: &Living, team_of: &dyn Fn(u8) -> u8, now: f64, commit: bool, rng: &mut Rng, relax: bool) -> (usize, bool) {
        if self.n < 2 {
            return (0, false);
        }
        let mut pp: Vec<[f64; 3]> = Vec::new();
        let mut pt: Vec<u8> = Vec::new();
        let mut pf: Vec<Option<[f64; 2]>> = Vec::new();
        for (&s, &(pos, t)) in players {
            if s == slot {
                continue;
            }
            let mut pos = pos;
            if let Some(tr) = self.trk.get(&s) {
                if tr.ok {
                    let ahead = (now - tr.t + 0.5).min(1.4);
                    pos = [pos[0] + tr.v[0] * ahead, pos[1], pos[2] + tr.v[1] * ahead];
                }
            }
            pp.push(pos);
            pt.push(t);
            // facing from its State; else the way it is running (a standing enemy of unknown facing is never 'behind')
            let run = self.trk.get(&s).filter(|tr| tr.ok).and_then(|tr| {
                let sp = tr.v[0].hypot(tr.v[1]);
                if sp > 1.5 {
                    Some([tr.v[0] / sp, tr.v[1] / sp])
                } else {
                    None
                }
            });
            pf.push(self.face.get(&s).copied().or(run));
        }
        let myteam = team_of(slot);
        let late = self.late.contains(&slot);
        let enemies = pt.iter().filter(|&&t| t != myteam).count();
        let et = (myteam ^ 1) as usize;
        let vis_ok = et <= 1 && now - self.vis_at[et] < VIS_OK_S;
        // 25 m (or 0.3 x the map's spread when that is more), but on a small map never more than 55 % of its spread and never under 14 m
        let minen = (0.3 * self.spread).max(HARD_MIN_M).min(0.55 * self.spread).max(14.0);
        // no line-of-sight data yet: the distance rule alone has to be stricter. Beyond `sat` a spawner is simply safe: the rating stops
        // growing there, so the map's far corner does not win every time.
        let need_d = if vis_ok { minen } else { 1.5 * minen };
        let sat = (need_d + 16.0).clamp(40.0, 90.0);
        let mt = (myteam & 1) as usize;
        let mut ecen = [0.0f64; 3];
        for (p, &t) in pp.iter().zip(&pt) {
            if t != myteam {
                for k in 0..3 {
                    ecen[k] += p[k];
                }
            }
        }
        if enemies > 0 {
            for v in ecen.iter_mut() {
                *v /= enemies as f64;
            }
        }
        let nearest_enemy = |p: [f64; 3]| -> f64 { pp.iter().zip(&pt).filter(|(_, &t)| t != myteam).map(|(q, _)| dist(p, *q)).fold(BIG, f64::min) };
        let tsafe: Vec<bool> = pp.iter().zip(&pt).map(|(p, &t)| t == myteam && nearest_enemy(*p) >= 0.8 * minen).collect();
        let mut ally: Option<usize> = None;
        if self.strat.get(&slot).copied().unwrap_or(0) >= 3 {
            let mut bd = -1.0;
            for (i, p) in pp.iter().enumerate() {
                if pt[i] != myteam {
                    continue;
                }
                let de = nearest_enemy(*p);
                if de > bd {
                    bd = de;
                    ally = Some(i);
                }
            }
        }
        let late_mates: Vec<[f64; 3]> = if late { pp.iter().zip(&tsafe).enumerate().filter(|(i, (_, &s))| s && pt[*i] == myteam).map(|(_, (p, _))| *p).collect() } else { Vec::new() };
        let enres = self.resv.iter().filter(|(&s, r)| s != slot && r.2 > now && team_of(s) != myteam).count();
        let mut cands: Vec<Cand> = Vec::new();
        let (mut nq, mut nstrict) = (0usize, 0usize);
        for c in 1..=self.n {
            let sp = self.spn[c];
            let (mut dall, mut den) = (BIG, BIG);
            let mut dcen = 100.0;
            let (mut mate_here, mut dmate_resv) = (false, BIG);
            for (p, &t) in pp.iter().zip(&pt) {
                let d = dist(*p, sp);
                if t != myteam {
                    dall = dall.min(d);
                    den = den.min(d);
                }
            }
            // an enemy that was just handed a spawner is still a dead body in `players`: its new place counts as a living enemy for 5 s
            for (&s, &(rp, until, until5)) in &self.resv {
                if s == slot {
                    continue;
                }
                let d = dist(rp, sp);
                if team_of(s) != myteam {
                    if until5 > now {
                        dall = dall.min(d);
                        den = den.min(d);
                    }
                } else if until > now {
                    mate_here = mate_here || d < 1.5;
                    dmate_resv = dmate_resv.min(d);
                }
            }
            if self.excluded(c, now) || dall < 12.0 || mate_here || self.int.near_enemy_box(sp, mt) || (!relax && self.int.wrong_half(sp, mt)) {
                continue;
            }
            if enemies > 0 {
                dcen = (ecen[0] - sp[0]).hypot(ecen[2] - sp[2]).min(100.0);
            }
            let seen = enemies > 0 && vis_ok && self.seen_until[et][c] > now;
            let (mut hot, mut deathpen, mut near_death) = (60.0f64, 0.0f64, false);
            for &(dp, at, dt_team) in &self.deaths {
                if now - at > 20.0 {
                    continue;
                }
                let d = dist(dp, sp);
                hot = hot.min(d);
                if d < 10.0 && now - at <= DEATH_S {
                    near_death = true;
                }
                if dt_team == myteam && now - at <= DEATH13_S {
                    deathpen += 15.0 * fall(d, 20.0, 60.0);
                }
            }
            let mut faces = false;
            let [fx, fz] = self.fwd[c];
            if enemies > 0 && (fx != 0.0 || fz != 0.0) {
                for (p, &t) in pp.iter().zip(&pt) {
                    if t == myteam {
                        continue;
                    }
                    let (dx, dz) = (p[0] - sp[0], p[2] - sp[2]);
                    let dl = dx.hypot(dz);
                    if 0.1 < dl && dl < 40.0 && (dx * fx + dz * fz) / dl > 0.5 {
                        faces = true;
                    }
                }
            }
            let mut sc = 2.0 * den.min(sat) + 0.5 * dcen.min(sat + 10.0) + 0.5 * hot.min(40.0) - if seen { 30.0 } else { 0.0 } - if faces { 6.0 } else { 0.0 } - deathpen
                - if near_death { 20.0 } else { 0.0 };
            if enemies == 0 && enres == 0 {
                sc = 150.0;
            }
            for (i, p) in pp.iter().enumerate() {
                if tsafe[i] {
                    sc += 7.0 * fall(dist(*p, sp), 12.0, 60.0);
                }
            }
            for (&s, &(rp, _until, until5)) in &self.resv {
                if s != slot && until5 > now && team_of(s) != myteam {
                    sc -= 15.0 * fall(dist(rp, sp), 10.0, 40.0);
                }
            }
            if let Some(a) = ally {
                sc += 150.0 * fall(dist(pp[a], sp), 8.0, 35.0);
            }
            if dmate_resv < 1e8 {
                sc += MAGNET * fall(dmate_resv, 4.0, 30.0);
            }
            let age = now - self.used[c];
            sc += 3.0 * if age > 20.0 { 1.0 } else { age / 20.0 };
            // not the same places again: this slot's last 3 (and spawners within 8 m of them), the team's last 4
            for (k, &r) in self.hist.get(&slot).into_iter().flatten().enumerate() {
                let d = dist(self.spn[r], sp);
                if d < 8.0 {
                    sc -= [24.0, 14.0, 8.0][k.min(2)] * (1.0 - d / 8.0);
                }
            }
            sc -= 6.0 * self.team_hist[mt].iter().filter(|&&r| dist(self.spn[r], sp) < 5.0).count() as f64;
            if late {
                // a late joiner has no wave mates: it goes to the team, near a teammate that is away from the enemies
                let pull = late_mates.iter().map(|m| LATE_MATE_W * fall(dist(*m, sp), 10.0, 45.0)).fold(0.0, f64::max);
                sc += pull;
            }
            let mut back = false;
            for (i, (p, &t)) in pp.iter().zip(&pt).enumerate() {
                if t == myteam {
                    continue;
                }
                let (dx, dz) = (sp[0] - p[0], sp[2] - p[2]);
                let dl = dx.hypot(dz);
                if dl > 0.1 && dl < BACK_M {
                    // facing known from its State; else the way it is running (a standing enemy of unknown facing is not 'behind')
                    if let Some([fx, fz]) = pf[i] {
                        if (dx * fx + dz * fz) / dl < BACK_DOT {
                            back = true;
                        }
                    }
                }
            }
            let pred = enemies > 0 && vis_ok && self.pred_until[et][c] > now;
            let hist = enemies > 0 && vis_ok && self.hist_until[et][c] > now;
            let hd = if hist { self.hist_d[et][c] } else { BIG };
            if hist {
                sc -= 25.0 * fall(hd, 15.0, 75.0);
            }
            if pred {
                sc -= 12.0;
            }
            let exposed = pred || (hist && hd < 55.0);
            let ok = (enemies == 0 && enres == 0) || (den >= need_d && !seen && !near_death && !back);
            cands.push(Cand { c, sc, den, tier: ok as u8 | if ok && !exposed { 2 } else { 0 }, seen, exposed: pred || hist, near_death, back });
            nq += ok as usize;
            nstrict += (ok && !exposed) as usize;
        }
        if cands.is_empty() {
            return (0, nq > 0);
        }
        let need = if nstrict > 0 {
            2
        } else if nq > 0 {
            1
        } else {
            0
        };
        let fits = |x: &Cand| need == 0 || x.tier & need != 0;
        let mut forced: Option<(usize, &'static str)> = None;
        // (only among spawners that pass the hard rules, and not the slot's previous place again while another one passes)
        if let (Some((role, target, home)), true) = (self.int.phase(mt), need != 0) {
            let last = self.hist.get(&slot).and_then(|h| h.first()).map(|&c| self.spn[c]);
            let fresh = |x: &Cand| fits(x) && last.map_or(true, |l| dist(l, self.spn[x.c]) >= 3.0);
            let any_fresh = cands.iter().any(|x| fresh(x));
            let places: Vec<([f64; 3], bool)> = cands.iter().map(|x| (self.spn[x.c], if any_fresh { fresh(x) } else { fits(x) })).collect();
            let near = self.last_death.get(&slot).map_or(false, |&p| flat(p, target) < NEAR_M);
            let streak = self.streak[if role == 2 { mt } else { mt ^ 1 }];
            forced = int_phase_pick(role, self.int.team_n[mt], self.int.team_n[mt ^ 1], streak, near, &places, target, home, rng.u32());
        }
        let best = cands.iter().filter(|x| fits(x)).map(|x| x.sc).fold(f64::NEG_INFINITY, f64::max);
        let mut fallback = false;
        let i = if let Some((i, _)) = forced {
            i
        } else if need == 0 && (enemies > 0 || enres > 0) {
            // nothing passes the hard rules: the spawner farthest from the nearest enemy, but never one an enemy sees while an unseen one exists
            // (spawn_fallback.h, with sight as a gate instead of a 10 m discount)
            let any_unseen = cands.iter().any(|x| !x.seen);
            fallback = true;
            let live = |x: &Cand| !any_unseen || !x.seen;
            let safety = |x: &Cand| x.den.min(sat) - if x.exposed { 5.0 } else { 0.0 } - if x.near_death { 10.0 } else { 0.0 } - if x.back { 8.0 } else { 0.0 };
            let top = cands.iter().filter(|x| live(x)).map(safety).fold(f64::NEG_INFINITY, f64::max);
            (0..cands.len()).filter(|&i| live(&cands[i]) && safety(&cands[i]) >= top - 1.0).max_by(|&a, &b| cands[a].sc.total_cmp(&cands[b].sc)).unwrap_or(0)
        } else {
            let mut pool: Vec<usize> = (0..cands.len()).filter(|&i| fits(&cands[i]) && cands[i].sc >= best - BAND).collect();
            if let Some(&last) = self.hist.get(&slot).and_then(|h| h.first()) {
                let other: Vec<usize> = pool.iter().copied().filter(|&i| dist(self.spn[last], self.spn[cands[i].c]) >= 3.0).collect();
                if !other.is_empty() {
                    pool = other;
                }
            }
            let w = |i: usize| cands[i].sc - (best - BAND) + 6.0;
            let sum: f64 = pool.iter().map(|&i| w(i)).sum();
            let mut r = rng.below(1_000_000) as f64 / 1e6 * sum;
            let mut p = pool[pool.len() - 1];
            for &i in &pool {
                r -= w(i);
                if r < 0.0 {
                    p = i;
                    break;
                }
            }
            p
        };
        let pick = &cands[i];
        if commit {
            let c = pick.c;
            let h = self.hist.entry(slot).or_default();
            h.insert(0, c);
            h.truncate(3);
            self.team_hist[mt].insert(0, c);
            self.team_hist[mt].truncate(4);
            self.used[c] = now;
            self.resv.insert(slot, (self.spn[c], now + RESV_S, now + RESV5_S));
            self.late.remove(&slot);
            // one line per pick; the odd ones (a late joiner, nothing passing, a close or seen result) have their own budget so they survive a long match
            let odd = late || fallback || pick.seen || pick.back || (enemies > 0 && pick.den < HARD_MIN_M);
            let room = if odd { self.logged_odd < 400 } else { self.logged < 300 };
            if room {
                if odd {
                    self.logged_odd += 1;
                } else {
                    self.logged += 1;
                }
                self.log.line(&format!(
                    "spawn pick: slot {} team {} -> R{} ({}{}{}rating {:.0}, nearest enemy {:.1} m, LOS {}{}, {} of {} qualify, {} unexposed, enemies {}, min {:.0} m{})",
                    slot,
                    myteam,
                    c,
                    if late { "late joiner, " } else { "" },
                    if fallback { "FALLBACK nothing passes, " } else { "" },
                    forced.map_or(String::new(), |(_, how)| format!("{}, ", how)),
                    pick.sc,
                    if pick.den < 1e8 { pick.den } else { -1.0 },
                    if pick.seen {
                        "SEEN"
                    } else if vis_ok {
                        "clear"
                    } else {
                        "unknown"
                    },
                    if pick.back { ", behind an enemy" } else { "" },
                    nq,
                    cands.len(),
                    nstrict,
                    enemies,
                    minen,
                    if relax {
                        ", own half full: whole map"
                    } else if self.int.zones() {
                        ", own half"
                    } else {
                        ""
                    }
                ));
            }
        }
        (pick.c, nq > 0)
    }

    /// No usable table: winmm's own rule (repl PickRespawnPoint): random among the 3 spawners farthest from the nearest
    /// enemy; uniform 1..count without positions or enemies.
    pub fn fallback(&self, slot: u8, players: &Living, team_of: &dyn Fn(u8) -> u8, count: usize, rng: &mut Rng) -> usize {
        let myteam = team_of(slot);
        let enemies: Vec<[f64; 3]> = players.iter().filter(|(&s, &(_, t))| s != slot && t != myteam).map(|(_, &(p, _))| p).collect();
        if self.n >= 2 && !enemies.is_empty() {
            // the spawner farthest from the nearest enemy (ties within 2 m are random), never one an enemy sees while an unseen one exists
            let et = (myteam ^ 1) as usize;
            let now = self.vis_at[et];
            let fresh = now > 0.0 && self.seen_until[et].iter().any(|&u| u > now);
            let seen = |c: usize| fresh && self.seen_until[et][c] > now;
            let any_unseen = (1..=self.n).any(|c| !seen(c));
            let scored: Vec<(f64, usize)> = (1..=self.n)
                .filter(|&c| !any_unseen || !seen(c))
                .map(|c| (enemies.iter().map(|e| dist(*e, self.spn[c])).fold(BIG, f64::min), c))
                .collect();
            let top = scored.iter().map(|x| x.0).fold(f64::NEG_INFINITY, f64::max);
            let best: Vec<usize> = scored.iter().filter(|x| x.0 >= top - 2.0).map(|x| x.1).collect();
            return best[rng.below(best.len())];
        }
        let n = if self.n >= 2 { self.n } else { count.max(1) };
        rng.range_incl(1, n as i64) as usize
    }

    pub fn waiting(&self) -> BTreeSet<u8> {
        self.wait.keys().copied().collect()
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::log::Log;
    use std::sync::{Arc, Mutex};

    fn picker(xs: &[f64]) -> (SpawnPicker, Arc<Mutex<Vec<String>>>) {
        let cap = Arc::new(Mutex::new(Vec::new()));
        let mut p = SpawnPicker::new(Log::Capture(cap.clone()).prefixed("[t]".into()));
        let rows: Vec<[f64; 5]> = xs.iter().map(|&x| [x, 0.0, 0.0, 0.0, 0.0]).collect();
        p.table_chunk(0, xs.len(), 1, &rows);
        assert_eq!(p.n, xs.len());
        (p, cap)
    }

    fn team(s: u8) -> u8 {
        (s >= 4) as u8
    }

    fn mask(bits: &[usize]) -> Mask {
        let mut m = Mask::default();
        for &c in bits {
            m.0[(c - 1) / 64] |= 1 << ((c - 1) % 64);
        }
        m
    }

    /// the enemy team's clients report what they see now (and so the line-of-sight data counts as fresh)
    fn enemy_sees(p: &mut SpawnPicker, seen: &[usize], now: f64) {
        p.vis_report(4, 1, Some([0.0; 3]), mask(seen), Mask::default(), Mask::default(), Mask::default(), 0, now);
    }

    fn living(l: &[(u8, f64)]) -> Living {
        l.iter().map(|&(s, x)| (s, ([x, 0.0, 0.0], team(s)))).collect()
    }

    fn x_of(p: &SpawnPicker, c: usize) -> f64 {
        p.spn[c][0]
    }

    #[test]
    fn late_joiner_with_enemies_at_the_team_start() {
        // team 0's start is x 0..30 and the enemies stand in it; the team's living mate is at x 155
        let xs = [0.0, 10.0, 20.0, 30.0, 60.0, 100.0, 140.0, 150.0, 160.0, 170.0];
        for seed in 0..20u64 {
            let (mut p, cap) = picker(&xs);
            enemy_sees(&mut p, &[], 100.0);
            p.late.insert(0);
            let pl = living(&[(1, 155.0), (4, 15.0), (5, 40.0)]);
            let (c, qual) = p.eval(0, &pl, &team, 100.0, true, &mut Rng::new(seed));
            assert!(qual && c > 0, "a spawner passes the hard rules");
            assert!(x_of(&p, c) >= 140.0, "seed {}: late joiner lands with its team, not at the start (x {})", seed, x_of(&p, c));
            let log = cap.lock().unwrap().join("\n");
            assert!(log.contains("late joiner") && log.contains("nearest enemy"), "{}", log);
            assert!(!p.late.contains(&0), "the late flag is spent on the pick");
        }
    }

    #[test]
    fn never_inside_the_minimum_distance_when_another_passes() {
        let xs = [0.0, 20.0, 40.0, 60.0, 120.0];
        for seed in 0..20u64 {
            let (mut p, _) = picker(&xs);
            enemy_sees(&mut p, &[], 100.0);
            let pl = living(&[(4, 10.0), (5, 50.0)]);
            let (c, _) = p.eval(0, &pl, &team, 100.0, true, &mut Rng::new(seed));
            let d = [10.0f64, 50.0].iter().map(|e| (e - x_of(&p, c)).abs()).fold(1e9, f64::min);
            assert!(d >= 25.0, "seed {}: nearest enemy {} m", seed, d);
        }
    }

    #[test]
    fn all_candidates_in_sight_takes_the_farthest() {
        let xs = [0.0, 40.0, 80.0, 120.0, 160.0];
        let (mut p, cap) = picker(&xs);
        enemy_sees(&mut p, &[1, 2, 3, 4, 5], 100.0);
        let pl = living(&[(4, 0.0)]);
        let (c, qual) = p.eval(0, &pl, &team, 100.0, true, &mut Rng::new(1));
        assert!(!qual, "nothing passes");
        assert_eq!(x_of(&p, c), 160.0, "farthest from the nearest enemy");
        let log = cap.lock().unwrap().join("\n");
        assert!(log.contains("FALLBACK") && log.contains("SEEN"), "{}", log);
    }

    #[test]
    fn an_unseen_spawner_beats_a_farther_seen_one() {
        let xs = [0.0, 40.0, 80.0, 120.0, 160.0];
        let (mut p, _) = picker(&xs);
        enemy_sees(&mut p, &[3, 4, 5], 100.0); // 80, 120, 160 are in sight, 40 is not (and is only 40 m from the enemy)
        let pl = living(&[(4, 0.0)]);
        for seed in 0..10u64 {
            let (c, _) = p.eval(0, &pl, &team, 100.0, false, &mut Rng::new(seed));
            assert_eq!(x_of(&p, c), 40.0, "a failing-sight spawner is never picked while a non-sight one exists");
        }
    }

    #[test]
    fn small_map_scales_the_minimum() {
        // 30 m of map: the 25 m rule shrinks to 55 % of the spread (16.5 m)
        let xs = [0.0, 10.0, 20.0, 30.0];
        for seed in 0..10u64 {
            let (mut p, cap) = picker(&xs);
            enemy_sees(&mut p, &[], 100.0);
            let pl = living(&[(4, 0.0)]);
            let (c, qual) = p.eval(0, &pl, &team, 100.0, true, &mut Rng::new(seed));
            assert!(qual, "something still qualifies on a small map");
            assert!(x_of(&p, c) >= 20.0, "seed {}: x {}", seed, x_of(&p, c));
            assert!(!cap.lock().unwrap().join("\n").contains("FALLBACK"));
        }
    }

    #[test]
    fn small_map_and_everything_close_still_returns_the_farthest() {
        let xs = [0.0, 6.0, 12.0];
        let (mut p, cap) = picker(&xs);
        enemy_sees(&mut p, &[], 100.0);
        let pl = living(&[(4, 0.0), (5, 6.0)]);
        let (c, qual) = p.eval(0, &pl, &team, 100.0, true, &mut Rng::new(3));
        assert!(!qual && c == 0, "every spawner is inside the 12 m keep-away");
        let f = p.fallback(0, &pl, &team, 3, &mut Rng::new(3));
        assert_eq!(x_of(&p, f), 12.0, "the fallback takes the farthest from the nearest enemy");
        let _ = cap;
    }

    #[test]
    fn not_behind_an_enemys_back() {
        // the enemy faces +x: the spawner at -30 is behind it, the one at +30 is in front (and not in sight)
        let (mut p, cap) = picker(&[-30.0, 30.0]);
        p.note_rotation(4, [0.0, 0.5f64.sqrt(), 0.0, 0.5f64.sqrt()]);
        enemy_sees(&mut p, &[], 100.0);
        let pl = living(&[(4, 0.0)]);
        for seed in 0..10u64 {
            let (c, qual) = p.eval(0, &pl, &team, 100.0, false, &mut Rng::new(seed));
            assert!(qual);
            assert_eq!(x_of(&p, c), 30.0, "the spawner behind the enemy does not qualify");
        }
        let _ = cap;
    }
}
