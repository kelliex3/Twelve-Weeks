//! anim-codec2 receiver (winmm src/net/anim/anim-codec2.hpp, protocol 52+): the decoder the game runs on every State's anim section,
//! ported line for line so the replay hub holds exactly the list each client had. The replay's frame mode (scrub.rs) decodes a
//! recording once and can then send ANY recorded moment as a raw keyframe (kind 3: the list's dwords as they are), which the client
//! takes on its own: no keyframe before it, no dictionary.
//!
//! Section: u8 b0 ([1:0] kind 1 K / 2 D / 3 raw K, [5:2] kid), u16 sendMs low; K / raw K add u32 skelId, u8 dictEpoch, u16 sendMs high;
//! then a bitstream, MSB first. A dictionary reference is [1] def, [10] index, [64] key when def (per sender, reset by a new epoch).

pub const OP_HEADER: u32 = 0x03;
pub const OP_TERM: u32 = 0x04;
pub const OP_CLIP: u32 = 0x07;
pub const OP_BLEND: u32 = 0x08;
pub const OP_FEATHER: u32 = 0x09;
pub const OP_FLIP: u32 = 0x0A;
pub const OP_MIRROR: u32 = 0x0B;
pub const OP_EMPTY: u32 = 0x0D;
pub const OP_0F: u32 = 0x0F;
pub const OP_PLUGIN: u32 = 0x19;
const SID_LEGFIXIK: u64 = 0xAE11F3FB9EB0B934;
pub const MAX_DW: usize = 1280;
const MAX_FIELDS: usize = 512;
pub const KIND_K: u8 = 1;
pub const KIND_D: u8 = 2;
pub const KIND_RAWK: u8 = 3;
pub const SEC_HEAD_D: usize = 3;
pub const SEC_HEAD_K: usize = 10;
/// the client's limit on one anim section (net-state2.hpp kMaxAnimSection)
pub const MAX_SECTION: usize = 2880;
pub const DICT_CAP: usize = 1023;

#[inline]
fn op(d0: u32) -> u32 {
    d0 & 0xFFFF
}
#[inline]
fn sz(d0: u32) -> usize {
    (d0 >> 16) as usize
}
#[inline]
fn mk(op: u32, sz: u32) -> u32 {
    (sz << 16) | op
}
#[inline]
fn f2b(f: f32) -> u32 {
    f.to_bits()
}
#[inline]
fn b2f(b: u32) -> f32 {
    f32::from_bits(b)
}
#[inline]
fn u64_at(c: &[u32], i: usize) -> u64 {
    c[i] as u64 | (c[i + 1] as u64) << 32
}

/// MSB-first bit reader (anim2::R): a read past the end clears `ok` and gives 0.
pub struct R<'a> {
    b: &'a [u8],
    n: usize,
    pos: usize,
    pub ok: bool,
}

impl<'a> R<'a> {
    pub fn new(b: &'a [u8]) -> R<'a> {
        R { b, n: b.len() * 8, pos: 0, ok: true }
    }
    pub fn get(&mut self, k: usize) -> u64 {
        if !self.ok || self.pos + k > self.n {
            self.ok = false;
            return 0;
        }
        let mut v = 0u64;
        for _ in 0..k {
            v = (v << 1) | ((self.b[self.pos >> 3] >> (7 - (self.pos & 7))) & 1) as u64;
            self.pos += 1;
        }
        v
    }
}

fn phase_q(bits: u32) -> Option<i32> {
    let f = b2f(bits);
    if !(f >= 0.0 && f < 255.99) {
        return None;
    }
    let k = (f * 256.0f32 + 0.5f32) as u32;
    if f2b(k as f32 * (1.0f32 / 256.0f32)) != bits {
        return None;
    }
    Some(k as i32)
}
fn phase_from_q(q: i32) -> u32 {
    f2b((q as u32) as f32 * (1.0f32 / 256.0f32))
}
fn weight_from_q(q: u32) -> u32 {
    f2b(q as f32 * (1.0f32 / 65535.0f32))
}

fn packable(c: &[u32]) -> bool {
    let s = c.len();
    match op(c[0]) {
        OP_CLIP => s == 6 && c[4] < 64,
        OP_BLEND => s == 6 && c[1] < 64 && c[2] < 64 && c[3] < 64,
        OP_FEATHER => s == 12 && c[2] < 64 && c[3] < 64 && c[4] < 16 && u64_at(c, 6) == 0 && u64_at(c, 8) == 0,
        OP_HEADER | OP_TERM => s == 2,
        OP_FLIP | OP_MIRROR | OP_EMPTY => s == 2 && c[1] < 64,
        OP_0F => s == 4 && c[1] < 64 && c[2] < 64,
        OP_PLUGIN => s == 10 && u64_at(c, 2) == SID_LEGFIXIK && c[1] == 0 && c[4] == 0 && c[5] == 0 && c[8] == 0 && c[9] == 0 && c[6] < 64 && c[7] < 64,
        _ => false,
    }
}

const FK_PHASE: u8 = 0;
const FK_WEIGHT: u8 = 1;

/// the field dwords of a list (what a D may change): (dword index, kind). None = the list does not tile.
fn fields(l: &[u32]) -> Option<Vec<(usize, u8)>> {
    let mut f = Vec::new();
    let mut i = 0;
    while i < l.len() {
        let s = sz(l[i]);
        if s == 0 || i + s > l.len() {
            return None;
        }
        if packable(&l[i..i + s]) {
            let k = match op(l[i]) {
                OP_CLIP => Some((i + 5, FK_PHASE)),
                OP_BLEND | OP_FEATHER => Some((i + 5, FK_WEIGHT)),
                OP_0F => Some((i + 3, 2)),
                _ => None,
            };
            if let Some(k) = k {
                if f.len() >= MAX_FIELDS {
                    return None;
                }
                f.push(k);
            }
        }
        i += s;
    }
    Some(f)
}

fn zig_un(u: u32) -> i32 {
    (u >> 1) as i32 ^ -((u & 1) as i32)
}
fn get_step(r: &mut R) -> i32 {
    if r.get(1) == 0 {
        return 0;
    }
    let l = r.get(4) as usize + 1;
    zig_un(r.get(l) as u32)
}
fn get_phase_k(r: &mut R) -> u32 {
    if r.get(1) != 0 {
        phase_from_q(r.get(16) as i32)
    } else {
        r.get(32) as u32
    }
}
fn get_weight_k(r: &mut R) -> u32 {
    if r.get(1) != 0 {
        weight_from_q(r.get(16) as u32)
    } else {
        r.get(32) as u32
    }
}
fn get_slot(r: &mut R, top: u32) -> u32 {
    let c = r.get(2) as u32;
    if c <= 2 {
        top.wrapping_sub(c)
    } else {
        r.get(6) as u32
    }
}
fn get_mode(r: &mut R) -> u32 {
    if r.get(1) != 0 {
        return 1;
    }
    match r.get(2) {
        0 => 2,
        1 => 6,
        _ => r.get(32) as u32,
    }
}
fn get_d3(r: &mut R) -> u32 {
    if r.get(1) != 0 {
        r.get(32) as u32
    } else {
        r.get(16) as u32
    }
}

const C_CLIP: u32 = 0;
const C_BLENDW: u32 = 1;
const C_BLEND1: u32 = 2;
const C_BLEND0: u32 = 3;
const C_0F: u32 = 4;
const C_LEGFIX: u32 = 5;
const C_FEATHER: u32 = 6;
const C_HEADER: u32 = 7;
const C_TERM: u32 = 8;
const C_FLIP: u32 = 9;
const C_MIRROR: u32 = 10;
const C_EMPTY: u32 = 11;
const C_RAW: u32 = 12;
const C_COUNT: u32 = 13;
const CODES: [(u32, u32); 13] = [(0x0, 2), (0x1, 2), (0x4, 3), (0x5, 3), (0xC, 4), (0xD, 4), (0x1C, 5), (0x1D, 5), (0x3C, 6), (0x3D, 6), (0x3E, 6), (0x7E, 7), (0x7F, 7)];

fn get_code(r: &mut R) -> u32 {
    let mut v = 0u32;
    for len in 1..=7u32 {
        v = (v << 1) | r.get(1) as u32;
        if !r.ok {
            return C_COUNT;
        }
        for (c, &(bits, l)) in CODES.iter().enumerate() {
            if l == len && bits == v {
                return c as u32;
            }
        }
    }
    C_COUNT
}

/// One sender's dictionary (the client's rxKey / rxHave for that slot).
#[derive(Clone)]
pub struct Dict {
    key: Vec<u64>,
    have: Vec<bool>,
}

impl Default for Dict {
    fn default() -> Self {
        Dict { key: vec![0; DICT_CAP], have: vec![false; DICT_CAP] }
    }
}

impl Dict {
    fn get_ref(&mut self, r: &mut R) -> Option<u64> {
        let def = r.get(1);
        let idx = r.get(10) as usize;
        if !r.ok {
            return None;
        }
        if def != 0 {
            let key = r.get(64);
            if !r.ok {
                return None;
            }
            if idx < DICT_CAP {
                self.key[idx] = key;
                self.have[idx] = true;
            }
            return Some(key);
        }
        if idx >= DICT_CAP || !self.have[idx] {
            return None;
        }
        Some(self.key[idx])
    }
}

/// The last keyframe as the receiver holds it (anim2::KStore).
#[derive(Clone, Default)]
pub struct KStore {
    pub l: Vec<u32>,
    f: Vec<(usize, u8)>,
    step: Vec<i32>,
    cmd_at: Vec<usize>,
    cmd_field: Vec<i32>,
    hoisted: u32,
    pub kid: u8,
    pub ms_lo: u16,
    pub have: bool,
}

impl KStore {
    /// what the frame index keeps of a keyframe: its list, phase steps and hoisted skeleton (the rest is rebuilt by `from_parts`)
    pub fn parts(&self) -> (Vec<u32>, Vec<i32>, u32) {
        (self.l.clone(), self.step.clone(), self.hoisted)
    }
    pub fn from_parts(l: Vec<u32>, step: Vec<i32>, hoisted: u32, kid: u8, ms_lo: u16) -> Option<KStore> {
        let mut k = KStore { l, hoisted, kid, ms_lo, have: true, ..Default::default() };
        if !index(&mut k) || k.f.len() != step.len() {
            return None;
        }
        k.step = step;
        Some(k)
    }
}

fn first_skel(l: &[u32]) -> u32 {
    let mut i = 0;
    while i < l.len() {
        let s = sz(l[i]);
        if s == 0 || i + s > l.len() {
            return 0;
        }
        if op(l[i]) == OP_CLIP {
            return l[i + 1];
        }
        i += s;
    }
    0
}

fn index(k: &mut KStore) -> bool {
    let Some(f) = fields(&k.l) else { return false };
    k.f = f;
    k.cmd_at.clear();
    k.cmd_field.clear();
    let mut fi = 0;
    let mut i = 0;
    while i < k.l.len() {
        let s = sz(k.l[i]);
        if k.cmd_at.len() >= MAX_DW / 2 {
            return false;
        }
        k.cmd_at.push(i);
        if fi < k.f.len() && k.f[fi].0 >= i && k.f[fi].0 < i + s {
            k.cmd_field.push(fi as i32);
            fi += 1;
        } else {
            k.cmd_field.push(-1);
        }
        i += s;
    }
    fi == k.f.len()
}

fn top_after(c: &[u32], top: u32) -> u32 {
    if !packable(c) {
        return top;
    }
    match op(c[0]) {
        OP_CLIP => c[4] + 1,
        OP_BLEND | OP_FEATHER => c[3] + 1,
        OP_FLIP | OP_MIRROR | OP_EMPTY => c[1] + 1,
        _ => top,
    }
}
fn field_off(c: &[u32]) -> usize {
    if !packable(c) {
        return 0;
    }
    match op(c[0]) {
        OP_CLIP | OP_BLEND | OP_FEATHER => 5,
        OP_0F => 3,
        _ => 0,
    }
}

/// One command, K form, appended to `out`. -> its phase step (K bodies), None on failure.
fn decode_cmd(r: &mut R, out: &mut Vec<u32>, top: &mut u32, hoisted: u32, with_step: bool, dict: &mut Dict) -> Option<i32> {
    let mut step = 0;
    let code = get_code(r);
    if !r.ok || code >= C_COUNT {
        return None;
    }
    let at = out.len();
    let room = |o: usize, k: usize| o + k <= MAX_DW;
    match code {
        C_CLIP => {
            let skel = if r.get(1) != 0 { hoisted } else { r.get(32) as u32 };
            if !r.ok {
                return None;
            }
            let key = dict.get_ref(r)?;
            let slot = get_slot(r, *top);
            let ph = get_phase_k(r);
            if with_step {
                step = get_step(r);
            }
            if !r.ok || !room(at, 6) {
                return None;
            }
            out.extend_from_slice(&[mk(OP_CLIP, 6), skel, key as u32, (key >> 32) as u32, slot, ph]);
        }
        C_BLENDW | C_BLEND1 | C_BLEND0 => {
            let a = get_slot(r, *top);
            let b = get_slot(r, *top);
            let d = get_slot(r, *top);
            let md = get_mode(r);
            let wt = if code == C_BLEND1 {
                f2b(1.0)
            } else if code == C_BLEND0 {
                f2b(0.0)
            } else {
                get_weight_k(r)
            };
            if !r.ok || !room(at, 6) {
                return None;
            }
            out.extend_from_slice(&[mk(OP_BLEND, 6), a, b, d, md, wt]);
        }
        C_FEATHER => {
            let d1 = if r.get(1) != 0 { 0 } else { r.get(32) as u32 };
            let sa = get_slot(r, *top);
            let sb = get_slot(r, *top);
            let md = r.get(4) as u32;
            let wt = if r.get(1) != 0 { f2b(1.0) } else { get_weight_k(r) };
            if !r.ok {
                return None;
            }
            let fb = dict.get_ref(r)?;
            if !room(at, 12) {
                return None;
            }
            out.extend_from_slice(&[mk(OP_FEATHER, 12), d1, sa, sb, md, wt, 0, 0, 0, 0, fb as u32, (fb >> 32) as u32]);
        }
        C_HEADER => {
            let s = r.get(1);
            let v = r.get(if s != 0 { 6 } else { 32 }) as u32;
            if !r.ok || !room(at, 2) {
                return None;
            }
            out.extend_from_slice(&[mk(OP_HEADER, 2), v]);
        }
        C_TERM => {
            let s = r.get(1);
            let v = r.get(if s != 0 { 8 } else { 32 }) as u32;
            if !r.ok || !room(at, 2) {
                return None;
            }
            out.extend_from_slice(&[mk(OP_TERM, 2), v]);
        }
        C_FLIP | C_MIRROR | C_EMPTY => {
            let slot = get_slot(r, *top);
            if !r.ok || !room(at, 2) {
                return None;
            }
            let o = if code == C_FLIP {
                OP_FLIP
            } else if code == C_MIRROR {
                OP_MIRROR
            } else {
                OP_EMPTY
            };
            out.extend_from_slice(&[mk(o, 2), slot]);
        }
        C_0F => {
            let a = get_slot(r, *top);
            let b = get_slot(r, *top);
            let d3 = get_d3(r);
            if !r.ok || !room(at, 4) {
                return None;
            }
            out.extend_from_slice(&[mk(OP_0F, 4), a, b, d3]);
        }
        C_LEGFIX => {
            let a = get_slot(r, *top);
            let b = get_slot(r, *top);
            if !r.ok || !room(at, 10) {
                return None;
            }
            out.extend_from_slice(&[mk(OP_PLUGIN, 10), 0, SID_LEGFIXIK as u32, (SID_LEGFIXIK >> 32) as u32, 0, 0, a, b, 0, 0]);
        }
        C_RAW => {
            let s = r.get(8) as usize;
            if !r.ok || s == 0 || !room(at, s) {
                return None;
            }
            for _ in 0..s {
                out.push(r.get(32) as u32);
            }
            if !r.ok || sz(out[at]) != s || packable(&out[at..]) {
                return None;
            }
            return Some(0); // top unchanged across RAW
        }
        _ => return None,
    }
    if !packable(&out[at..]) {
        return None;
    }
    *top = top_after(&out[at..], *top);
    Some(step)
}

fn decode_k_body(r: &mut R, k: &mut KStore, dict: &mut Dict) -> bool {
    k.hoisted = r.get(32) as u32;
    k.l.clear();
    let mut top = 0u32;
    let mut steps = Vec::new();
    loop {
        let at = k.l.len();
        let Some(st) = decode_cmd(r, &mut k.l, &mut top, k.hoisted, true, dict) else { return false };
        if field_off(&k.l[at..]) != 0 {
            if steps.len() >= MAX_FIELDS {
                return false;
            }
            steps.push(st);
        }
        if op(k.l[at]) == OP_TERM {
            break;
        }
    }
    if !index(k) || k.f.len() != steps.len() {
        return false;
    }
    k.step = k.f.iter().zip(steps).map(|(f, s)| if f.1 == FK_PHASE { s } else { 0 }).collect();
    true
}

fn get_phase_d(r: &mut R, k: u32, step: i32, n: u32) -> Option<u32> {
    if r.get(1) == 0 {
        let qk = phase_q(k)?;
        let q = qk + n as i32 * step;
        if !(0..=65535).contains(&q) {
            return None;
        }
        return Some(phase_from_q(q));
    }
    if r.get(1) == 0 {
        let qk = phase_q(k)?;
        let q = qk + n as i32 * step + zig_un(r.get(4) as u32 + 1);
        if !(0..=65535).contains(&q) {
            return None;
        }
        return Some(phase_from_q(q));
    }
    if r.get(1) == 0 {
        return Some(phase_from_q(r.get(16) as i32));
    }
    Some(r.get(32) as u32)
}
fn get_weight_d(r: &mut R, k: u32) -> u32 {
    if r.get(1) == 0 {
        return k;
    }
    if r.get(1) == 0 {
        return weight_from_q(r.get(16) as u32);
    }
    if r.get(1) == 0 {
        return f2b(1.0);
    }
    if r.get(1) == 0 {
        return f2b(0.0);
    }
    r.get(32) as u32
}
fn get_d3_d(r: &mut R, k: u32) -> u32 {
    if r.get(1) == 0 {
        return k;
    }
    if r.get(1) != 0 {
        r.get(32) as u32
    } else {
        r.get(16) as u32
    }
}
fn get_field_d(r: &mut R, k: &KStore, fi: usize, n: u32) -> Option<u32> {
    let at = k.f[fi].0;
    let v = match k.f[fi].1 {
        FK_PHASE => get_phase_d(r, k.l[at], k.step[fi], n)?,
        FK_WEIGHT => get_weight_d(r, k.l[at]),
        _ => get_d3_d(r, k.l[at]),
    };
    if r.ok {
        Some(v)
    } else {
        None
    }
}
fn get_run(r: &mut R) -> usize {
    if r.get(1) != 0 {
        r.get(10) as usize + 1
    } else {
        r.get(3) as usize + 1
    }
}

fn decode_d_body(r: &mut R, k: &KStore, dict: &mut Dict) -> Option<Vec<u32>> {
    if !k.have {
        return None;
    }
    let nn = r.get(5) as u32;
    if !r.ok || nn == 0 {
        return None;
    }
    if r.get(1) == 0 {
        let mut out = k.l.clone();
        for j in 0..k.f.len() {
            out[k.f[j].0] = get_field_d(r, k, j, nn)?;
        }
        return if r.ok { Some(out) } else { None };
    }
    let mut out: Vec<u32> = Vec::with_capacity(k.l.len() + 16);
    let (mut i, mut top) = (0usize, 0u32);
    loop {
        let o = r.get(2);
        if !r.ok {
            return None;
        }
        if o == 3 {
            break;
        }
        if o == 0 || o == 1 {
            let run = get_run(r);
            if !r.ok || i + run > k.cmd_at.len() {
                return None;
            }
            if o == 1 {
                i += run;
                continue;
            }
            for _ in 0..run {
                let at = k.cmd_at[i];
                let s = sz(k.l[at]);
                if out.len() + s > MAX_DW {
                    return None;
                }
                let base = out.len();
                out.extend_from_slice(&k.l[at..at + s]);
                let fi = k.cmd_field[i];
                if fi >= 0 {
                    let off = field_off(&k.l[at..at + s]);
                    out[base + off] = get_field_d(r, k, fi as usize, nn)?;
                }
                top = top_after(&out[base..], top);
                i += 1;
            }
            continue;
        }
        decode_cmd(r, &mut out, &mut top, k.hoisted, false, dict)?;
    }
    // a list ends at its TERM, and only there
    let mut p = 0;
    while p < out.len() {
        let s = sz(out[p]);
        if s == 0 || p + s > out.len() {
            return None;
        }
        if op(out[p]) == OP_TERM {
            return if p + s == out.len() { Some(out) } else { None };
        }
        p += s;
    }
    None
}

/// Section head (anim2::Peek): kind, kid, sendMs low; for K / raw K also skelId, epoch and the full sendMs.
#[derive(Clone, Copy, Debug, Default)]
pub struct Head {
    pub kind: u8,
    pub kid: u8,
    pub ms_lo: u16,
    pub skel: u32,
    pub epoch: u8,
    pub ms: u32,
    pub is_k: bool,
}

pub fn peek(sec: &[u8]) -> Option<Head> {
    if sec.len() < SEC_HEAD_D {
        return None;
    }
    let mut h = Head { kind: sec[0] & 3, kid: (sec[0] >> 2) & 15, ms_lo: u16::from_le_bytes([sec[1], sec[2]]), ..Default::default() };
    if h.kind == KIND_D {
        return Some(h);
    }
    if (h.kind != KIND_K && h.kind != KIND_RAWK) || sec.len() < SEC_HEAD_K {
        return None;
    }
    h.skel = u32::from_le_bytes([sec[3], sec[4], sec[5], sec[6]]);
    h.epoch = sec[7];
    h.ms = (u16::from_le_bytes([sec[8], sec[9]]) as u32) << 16 | h.ms_lo as u32;
    h.is_k = true;
    Some(h)
}

/// Why a section was refused (anim2::Rx::Decode `why`).
#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Fail {
    Malformed,
    NoBase,
    KDecode,
}

/// One sender's receiver: its keyframe store and dictionary, exactly as the client keeps them.
#[derive(Clone, Default)]
pub struct Rx {
    pub k: KStore,
    pub dict: Dict,
    epoch: Option<u8>,
}

impl Rx {
    /// A K's dictionary epoch (NetSetRemoteAnimCmds: RxDictEpoch before the decode): a new one forgets every definition. -> true when it
    /// was new.
    pub fn epoch(&mut self, e: u8) -> bool {
        if self.epoch == Some(e) {
            return false;
        }
        self.epoch = Some(e);
        self.dict = Dict::default();
        true
    }

    pub fn epoch_now(&self) -> Option<u8> {
        self.epoch
    }

    /// Decode one section into its list (anim2::Rx::Decode).
    pub fn decode(&mut self, sec: &[u8]) -> Result<Vec<u32>, Fail> {
        if sec.len() < SEC_HEAD_D {
            return Err(Fail::Malformed);
        }
        let kind = sec[0] & 3;
        let kid = (sec[0] >> 2) & 15;
        let ms_lo = u16::from_le_bytes([sec[1], sec[2]]);
        if kind == KIND_D {
            if !self.k.have || self.k.kid != kid {
                return Err(Fail::NoBase);
            }
            if ms_lo.wrapping_sub(self.k.ms_lo) >= 1000 {
                return Err(Fail::NoBase);
            }
            let mut r = R::new(&sec[SEC_HEAD_D..]);
            return decode_d_body(&mut r, &self.k, &mut self.dict).ok_or(Fail::Malformed);
        }
        if kind != KIND_K && kind != KIND_RAWK {
            return Err(Fail::Malformed);
        }
        if sec.len() < SEC_HEAD_K {
            return Err(Fail::Malformed);
        }
        let mut r = R::new(&sec[SEC_HEAD_K..]);
        self.k.have = false;
        if kind == KIND_RAWK {
            let n = r.get(16) as usize;
            if !r.ok || n == 0 || n > MAX_DW {
                return Err(Fail::Malformed);
            }
            self.k.l = (0..n).map(|_| r.get(32) as u32).collect();
            if !r.ok || !index(&mut self.k) {
                return Err(Fail::Malformed);
            }
            self.k.step = vec![0; self.k.f.len()];
            self.k.hoisted = first_skel(&self.k.l);
        } else if !decode_k_body(&mut r, &mut self.k, &mut self.dict) {
            return Err(Fail::KDecode);
        }
        self.k.kid = kid;
        self.k.ms_lo = ms_lo;
        self.k.have = true;
        Ok(self.k.l.clone())
    }

    /// A D against a stored keyframe and dictionary (the frame index decodes a delta again when it is shown).
    pub fn decode_d(sec: &[u8], k: &KStore, dict: &Dict) -> Option<Vec<u32>> {
        if sec.len() < SEC_HEAD_D || sec[0] & 3 != KIND_D {
            return None;
        }
        let mut d = dict.clone();
        decode_d_body(&mut R::new(&sec[SEC_HEAD_D..]), k, &mut d)
    }
}

/// A raw keyframe section (kind 3, anim2::Tx::RawK): the list as it is, self-contained. None when it would pass the client's section
/// limit.
pub fn raw_k(list: &[u32], kid: u8, ms: u32, skel: u32, epoch: u8) -> Option<Vec<u8>> {
    if list.is_empty() || list.len() > MAX_DW {
        return None;
    }
    let len = SEC_HEAD_K + 2 + 4 * list.len();
    if len > MAX_SECTION {
        return None;
    }
    let mut s = Vec::with_capacity(len);
    s.push(KIND_RAWK | (kid & 15) << 2);
    s.extend_from_slice(&(ms as u16).to_le_bytes());
    s.extend_from_slice(&skel.to_le_bytes());
    s.push(epoch);
    s.extend_from_slice(&((ms >> 16) as u16).to_le_bytes());
    s.extend_from_slice(&(list.len() as u16).to_be_bytes()); // the bitstream is MSB first: [16] count, then [32] per dword
    for &d in list {
        s.extend_from_slice(&d.to_be_bytes());
    }
    Some(s)
}

// ---------------------------------------------------------------- packed keyframe (the encoder side, anim2::EncodeKBody)

/// MSB-first bit writer (anim2::W).
struct Wr {
    out: Vec<u8>,
    bit: usize,
}

impl Wr {
    fn put(&mut self, v: u64, n: usize) {
        for i in (0..n).rev() {
            if self.bit & 7 == 0 {
                self.out.push(0);
            }
            if (v >> i) & 1 != 0 {
                let l = self.out.len() - 1;
                self.out[l] |= 0x80 >> (self.bit & 7);
            }
            self.bit += 1;
        }
    }
}

fn weight_q(bits: u32) -> Option<u32> {
    let f = b2f(bits);
    if !(f >= 0.0 && f <= 1.0) {
        return None;
    }
    let k = (f * 65535.0f32 + 0.5f32) as u32;
    if k > 65535 || f2b(k as f32 * (1.0f32 / 65535.0f32)) != bits {
        return None;
    }
    Some(k)
}
fn put_code(w: &mut Wr, c: u32) {
    w.put(CODES[c as usize].0 as u64, CODES[c as usize].1 as usize);
}
fn put_slot(w: &mut Wr, slot: u32, top: u32) {
    let d = top as i32 - slot as i32;
    if (0..=2).contains(&d) {
        w.put(d as u64, 2);
    } else {
        w.put(3, 2);
        w.put(slot as u64, 6);
    }
}
fn put_phase_k(w: &mut Wr, bits: u32) {
    match phase_q(bits) {
        Some(q) => {
            w.put(1, 1);
            w.put(q as u64, 16);
        }
        None => {
            w.put(0, 1);
            w.put(bits as u64, 32);
        }
    }
}
fn put_weight_k(w: &mut Wr, bits: u32) {
    match weight_q(bits) {
        Some(q) => {
            w.put(1, 1);
            w.put(q as u64, 16);
        }
        None => {
            w.put(0, 1);
            w.put(bits as u64, 32);
        }
    }
}
fn put_mode(w: &mut Wr, d4: u32) {
    if d4 == 1 {
        w.put(1, 1);
        return;
    }
    w.put(0, 1);
    match d4 {
        2 => w.put(0, 2),
        6 => w.put(1, 2),
        _ => {
            w.put(2, 2);
            w.put(d4 as u64, 32);
        }
    }
}
/// a dictionary reference that touches no dictionary: always defined, index DICT_LITERAL (the receiver stores only below DICT_CAP)
fn put_ref(w: &mut Wr, key: u64) {
    w.put(1, 1);
    w.put(DICT_CAP as u64, 10);
    w.put(key, 64);
}

fn encode_cmd(w: &mut Wr, c: &[u32], top: &mut u32, hoisted: u32) -> bool {
    let s = c.len();
    if !packable(c) {
        if s > 255 {
            return false;
        }
        put_code(w, C_RAW);
        w.put(s as u64, 8);
        for &d in c {
            w.put(d as u64, 32);
        }
        return true;
    }
    match op(c[0]) {
        OP_CLIP => {
            put_code(w, C_CLIP);
            let same = c[1] == hoisted;
            w.put(same as u64, 1);
            if !same {
                w.put(c[1] as u64, 32);
            }
            put_ref(w, u64_at(c, 2));
            put_slot(w, c[4], *top);
            put_phase_k(w, c[5]);
            w.put(0, 1); // step 0 (no delta follows a frame-mode keyframe)
        }
        OP_BLEND => {
            let (w1, w0) = (c[5] == f2b(1.0), c[5] == f2b(0.0));
            put_code(w, if w1 { C_BLEND1 } else if w0 { C_BLEND0 } else { C_BLENDW });
            put_slot(w, c[1], *top);
            put_slot(w, c[2], *top);
            put_slot(w, c[3], *top);
            put_mode(w, c[4]);
            if !w1 && !w0 {
                put_weight_k(w, c[5]);
            }
        }
        OP_FEATHER => {
            put_code(w, C_FEATHER);
            w.put((c[1] == 0) as u64, 1);
            if c[1] != 0 {
                w.put(c[1] as u64, 32);
            }
            put_slot(w, c[2], *top);
            put_slot(w, c[3], *top);
            w.put(c[4] as u64, 4);
            let w1 = c[5] == f2b(1.0);
            w.put(w1 as u64, 1);
            if !w1 {
                put_weight_k(w, c[5]);
            }
            put_ref(w, u64_at(c, 10));
        }
        OP_HEADER => {
            put_code(w, C_HEADER);
            let sm = c[1] < 64;
            w.put(sm as u64, 1);
            w.put(c[1] as u64, if sm { 6 } else { 32 });
        }
        OP_TERM => {
            put_code(w, C_TERM);
            let sm = c[1] < 256;
            w.put(sm as u64, 1);
            w.put(c[1] as u64, if sm { 8 } else { 32 });
        }
        OP_FLIP | OP_MIRROR | OP_EMPTY => {
            put_code(w, match op(c[0]) {
                OP_FLIP => C_FLIP,
                OP_MIRROR => C_MIRROR,
                _ => C_EMPTY,
            });
            put_slot(w, c[1], *top);
        }
        OP_0F => {
            put_code(w, C_0F);
            put_slot(w, c[1], *top);
            put_slot(w, c[2], *top);
            if c[3] < 65536 {
                w.put(0, 1);
                w.put(c[3] as u64, 16);
            } else {
                w.put(1, 1);
                w.put(c[3] as u64, 32);
            }
        }
        OP_PLUGIN => {
            put_code(w, C_LEGFIX);
            put_slot(w, c[6], *top);
            put_slot(w, c[7], *top);
        }
        _ => return false,
    }
    *top = top_after(c, *top);
    true
}

/// A packed keyframe section (kind 1) of `list`, every clip / mask name inline (no dictionary state used or changed), checked by
/// decoding it back. None when the list does not pack or passes the client's section limit.
pub fn key_k(list: &[u32], kid: u8, ms: u32, skel: u32, epoch: u8) -> Option<Vec<u8>> {
    let mut w = Wr { out: Vec::with_capacity(list.len() * 2), bit: 0 };
    let hoisted = first_skel(list);
    w.put(hoisted as u64, 32);
    let (mut i, mut top) = (0usize, 0u32);
    loop {
        let s = sz(*list.get(i)?);
        if s == 0 || i + s > list.len() || !encode_cmd(&mut w, &list[i..i + s], &mut top, hoisted) {
            return None;
        }
        let end = op(list[i]) == OP_TERM;
        i += s;
        if end {
            break;
        }
    }
    if i != list.len() {
        return None;
    }
    let mut sec = Vec::with_capacity(SEC_HEAD_K + w.out.len());
    sec.push(KIND_K | (kid & 15) << 2);
    sec.extend_from_slice(&(ms as u16).to_le_bytes());
    sec.extend_from_slice(&skel.to_le_bytes());
    sec.push(epoch);
    sec.extend_from_slice(&((ms >> 16) as u16).to_le_bytes());
    sec.extend_from_slice(&w.out);
    if sec.len() > MAX_SECTION {
        return None;
    }
    let mut rx = Rx::default();
    rx.epoch(epoch);
    if rx.decode(&sec).ok()? != list {
        return None;
    }
    Some(sec)
}

/// The self-contained section frame mode sends for `list`: a raw keyframe when it fits, else a packed one.
pub fn standalone(list: &[u32], kid: u8, ms: u32, skel: u32, epoch: u8) -> Option<Vec<u8>> {
    raw_k(list, kid, ms, skel, epoch).or_else(|| key_k(list, kid, ms, skel, epoch))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn raw_k_roundtrip() {
        let list = vec![mk(OP_HEADER, 2), 2, mk(OP_CLIP, 6), 0x1234, 0xAABBCCDD, 0x11223344, 0, f2b(3.5), mk(OP_TERM, 2), 0];
        let sec = raw_k(&list, 5, 0x0102_0304, 77, 9).unwrap();
        let h = peek(&sec).unwrap();
        assert_eq!((h.kind, h.kid, h.skel, h.epoch, h.ms), (KIND_RAWK, 5, 77, 9, 0x0102_0304));
        let mut rx = Rx::default();
        assert_eq!(rx.decode(&sec).unwrap(), list);
        let k = key_k(&list, 6, 99, 77, 9).unwrap();
        assert_eq!(k[0] & 3, KIND_K);
        assert_eq!(Rx::default().decode(&k).unwrap(), list);
    }
}
