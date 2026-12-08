//! py: clan_lore.py - the clan journal v2: the camp's people are bound to each other and their story is told through those bonds.
//! Ported 1:1: every text and constant comes from the exported tables (clan_lore, clan_lore_text_*, clan_lore_maps); the registry (REG / POOLS) is rebuilt from
//! them in the same order as the Python module. State = `serde_json::Value` (insertion order kept: it is stored with `json.dumps`). Deterministic: crc32 only.
use crate::clan::clan::{self as cl, int_of, pystr, truthy};
use crate::clan::clan_story as cs;
use crate::clan::data;
use rusqlite::Connection;
use serde_json::{json, Map, Value};
use std::collections::{HashMap, HashSet};
use std::sync::LazyLock;

fn tb(name: &str) -> &'static Value {
    data::t("clan_lore", name)
}

/// An integer constant of the clan_lore table.
fn cn(name: &str) -> i64 {
    tb(name).as_i64().unwrap_or(0)
}

macro_rules! hh {
    ($($x:expr),+ $(,)?) => {{
        let v: Vec<String> = vec![$(format!("{}", $x)),+];
        t2r_clanstory::crc::crc32(v.join("|").as_bytes()) as u64
    }};
}

// py: clan_lore.py:56 enabled
/// env T2R_CLAN_LORE wins; else the first word of clan_lore.txt (0 / off / false / no turns it off); no file = on.
pub fn enabled() -> bool {
    if let Ok(v) = std::env::var("T2R_CLAN_LORE") {
        return !matches!(v.trim().to_lowercase().as_str(), "0" | "off" | "false" | "no");
    }
    match std::fs::read(data::here("@HERE@/clan_lore.txt")) {
        Ok(b) => {
            let s = String::from_utf8_lossy(&b).into_owned();
            let w = s.split_whitespace().next().unwrap_or("1").to_lowercase();
            !matches!(w.as_str(), "0" | "off" | "false" | "no")
        }
        Err(_) => true,
    }
}

// ------------------------------------------------------------------ the template registry
pub struct Tpl {
    pub pool: String,
    pub sc: &'static str,
    pub req: Vec<&'static str>,
    pub head: &'static str,
    pub body: &'static str,
    pub vars: Vec<&'static str>,
}

#[derive(Default)]
pub struct Reg {
    pub tpl: HashMap<String, Tpl>,
    pub pools: HashMap<String, Vec<String>>,
}

/// `re.findall(r"\{([A-Za-z0-9_]+)\}", s)` as (start of the brace, end after the closing brace, name).
fn scan_vars(s: &str) -> Vec<(usize, usize, &str)> {
    let b = s.as_bytes();
    let mut out = Vec::new();
    let mut i = 0;
    while i < b.len() {
        if b[i] == b'{' {
            let mut j = i + 1;
            while j < b.len() && (b[j].is_ascii_alphanumeric() || b[j] == b'_') {
                j += 1;
            }
            if j > i + 1 && j < b.len() && b[j] == b'}' {
                out.push((i, j + 1, &s[i + 1..j]));
                i = j + 1;
                continue;
            }
        }
        i += 1;
    }
    out
}

fn reg_add(r: &mut Reg, pool: &str, rows: &'static Value) {
    let Some(rows) = rows.as_array() else { return };
    for row in rows {
        let Some(a) = row.as_array() else { continue };
        let g = |k: usize| a.get(k).and_then(|v| v.as_str()).unwrap_or("");
        let (sc, req, head, body) = (g(0), g(1), g(2), g(3));
        let id = format!("{}~{:08x}", pool, t2r_clanstory::crc::crc32(body.as_bytes()));
        if r.tpl.contains_key(&id) {
            continue; // (an exact duplicate row is kept once)
        }
        let vars = scan_vars(body).into_iter().map(|(_, _, n)| n).collect();
        r.tpl.insert(id.clone(), Tpl { pool: pool.to_string(), sc, req: req.split_whitespace().collect(), head, body, vars });
        r.pools.entry(pool.to_string()).or_default().push(id);
    }
}

pub static REG: LazyLock<Reg> = LazyLock::new(|| {
    let mut r = Reg::default();
    let base: Vec<&'static Value> = ["clan_lore_text_death", "clan_lore_text_grief", "clan_lore_text_life", "clan_lore_maps"].iter().filter_map(|n| data::module(n)).collect();
    let w2: Vec<&'static Value> = data::strs(tb("W2")).into_iter().filter_map(data::module).collect();
    for m in base.iter().chain(w2.iter()) {
        if let Some(p) = m.get("POOLS").and_then(|p| p.as_object()) {
            for (pool, rows) in p {
                reg_add(&mut r, pool, rows);
            }
        }
        if let Some(p) = m.get("PAST").and_then(|p| p.as_object()) {
            for (o, rows) in p {
                reg_add(&mut r, &format!("past.{}", o), rows);
            }
        }
    }
    if let Some(maps) = data::t("clan_lore_maps", "MAPS").as_object() {
        for (name, md) in maps {
            if let Some(rows) = md.get("raid") {
                reg_add(&mut r, &format!("map.{}.raid", name), rows);
            }
            for m in &w2 {
                if let Some(rows) = m.get("MAPRAID").and_then(|x| x.get(name.as_str())) {
                    reg_add(&mut r, &format!("map.{}.raid", name), rows);
                }
            }
            if let Some(f) = md.get("found").and_then(|f| f.as_object()) {
                for (cond, rows) in f {
                    reg_add(&mut r, &format!("map.{}.found.{}", name, cond), rows);
                }
            }
        }
    }
    r
});

fn origins() -> &'static [Value] {
    data::t("clan_lore_text_life", "ORIGINS").as_array().map(|a| a.as_slice()).unwrap_or(&[])
}

fn items() -> &'static [Value] {
    data::t("clan_lore_text_life", "ITEMS").as_array().map(|a| a.as_slice()).unwrap_or(&[])
}

fn strv(v: &Value, i: usize) -> &str {
    v.get(i).and_then(|x| x.as_str()).unwrap_or("")
}

// ------------------------------------------------------------------ small helpers
fn stage_r(r: &str) -> &'static str {
    match r {
        "kid" => "kid",
        "elder" => "elder",
        _ => "adult",
    }
}

fn stage_v(p: &Value) -> &'static str {
    stage_r(p.get("r").and_then(|r| r.as_str()).unwrap_or(""))
}

fn vi(v: &Value, k: &str) -> i64 {
    v.get(k).map(int_of).unwrap_or(0)
}

fn vs(v: &Value, k: &str) -> String {
    v.get(k).map(pystr).unwrap_or_default()
}

fn pct(h: u64) -> u64 {
    h % 100
}

fn wpick(weights: &Value, h: u64) -> String {
    let ws: Vec<(&str, i64)> = weights.as_array().map(|a| a.iter().map(|x| (strv(x, 0), x.get(1).map(int_of).unwrap_or(0))).collect()).unwrap_or_default();
    wpick_w(&ws, h)
}

fn wpick_w(ws: &[(&str, i64)], h: u64) -> String {
    let tot: i64 = ws.iter().map(|w| w.1).sum();
    let mut x = (h % tot.max(1) as u64) as i64;
    for (k, w) in ws {
        if x < *w {
            return k.to_string();
        }
        x -= *w;
    }
    ws.last().map(|w| w.0.to_string()).unwrap_or_default()
}

fn bkey(a: i64, b: i64) -> String {
    format!("{}-{}", a.min(b), a.max(b))
}

/// (rel of a to b, rel of b to a) as req tokens, or None.
fn bond(lo: &Value, a: i64, b: i64) -> Option<(String, String)> {
    let x = lo.get("b")?.get(bkey(a, b))?;
    let (t, hi) = (strv(x, 0), x.get(1).map(int_of).unwrap_or(0));
    if matches!(t, "par" | "gpa" | "men") {
        let rev = match t {
            "par" => "chi",
            "gpa" => "gch",
            _ => "stu",
        };
        return Some(if a == hi { (t.to_string(), rev.to_string()) } else { (rev.to_string(), t.to_string()) });
    }
    Some((t.to_string(), t.to_string()))
}

fn bonds_of(lo: &Value, i: i64) -> Vec<i64> {
    let mut out = Vec::new();
    if let Some(o) = lo.get("b").and_then(|b| b.as_object()) {
        for k in o.keys() {
            let mut it = k.splitn(2, '-');
            let a: i64 = it.next().and_then(|x| x.parse().ok()).unwrap_or(0);
            let b: i64 = it.next().and_then(|x| x.parse().ok()).unwrap_or(0);
            if i == a || i == b {
                out.push(if a == i { b } else { a });
            }
        }
    }
    out
}

fn rel_word(rel: &str, g: &str) -> String {
    let w = tb("REL_WORD").get(rel);
    let idx = if g == "m" { 0 } else if g == "f" { 1 } else { 2 };
    match w {
        Some(w) => strv(w, idx).to_string(),
        None => "friend".to_string(),
    }
}

fn pron_has(g: &str, key: &str) -> Option<&'static str> {
    tb("PRON").get(g)?.get(key)?.as_str()
}

fn is_gender(g: &str) -> bool {
    tb("PRON").get(g).is_some()
}

fn req_ok(req: &[&str], ra: Option<&str>, a: Option<&Pp>, b: Option<&Pp>, c: Option<&Pp>, d: Option<&Pp>) -> bool {
    for t in req {
        match *t {
            "sib" | "par" | "chi" | "spo" | "lov" | "fri" | "men" => {
                if ra != Some(*t) {
                    return false;
                }
            }
            "kin" => {
                if !matches!(ra, Some("sib" | "par" | "chi" | "gpa" | "gch")) {
                    return false;
                }
            }
            "love" => {
                if !matches!(ra, Some("spo" | "lov")) {
                    return false;
                }
            }
            "C" => {
                if c.is_none() {
                    return false;
                }
            }
            "D" => {
                if d.is_none() {
                    return false;
                }
            }
            "win" | "loss" | "W" | "S" => {}
            t => {
                let mut ch = t.chars();
                let f = ch.next().unwrap_or(' ');
                if "ABCD".contains(f) && t.len() > 1 {
                    let who = match f {
                        'A' => a,
                        'B' => b,
                        'C' => c,
                        _ => d,
                    };
                    let Some(who) = who else { return false };
                    let s = &t[1..];
                    match s {
                        "nokid" => {
                            if stage_r(&who.r) == "kid" {
                                return false;
                            }
                        }
                        "kid" | "adult" | "elder" => {
                            if stage_r(&who.r) != s {
                                return false;
                            }
                        }
                        _ => return false,
                    }
                } else {
                    return false;
                }
            }
        }
    }
    true
}

/// The template only uses people the caller has (A..D, Q) and symbols the caller can fill.
fn fits(vars: &[&str], have: [bool; 4], extra: &[&str]) -> bool {
    for v in vars {
        let who = v.split('_').next().unwrap_or("");
        match who {
            "A" => {
                if !have[0] {
                    return false;
                }
                continue;
            }
            "B" => {
                if !have[1] {
                    return false;
                }
                continue;
            }
            "C" => {
                if !have[2] {
                    return false;
                }
                continue;
            }
            "D" => {
                if !have[3] {
                    return false;
                }
                continue;
            }
            "Q" => {
                if !extra.contains(&"Q") {
                    return false;
                }
                continue;
            }
            _ => {}
        }
        if matches!(*v, "map" | "Map" | "site" | "site2") && !extra.contains(&"map") {
            return false;
        }
        if matches!(*v, "map0" | "Map0" | "site0") && !extra.contains(&"map0") {
            return false;
        }
        if matches!(*v, "k" | "dn") && !extra.contains(v) {
            return false;
        }
        if *v == "nd" && !extra.contains(&"nd") {
            return false;
        }
    }
    true
}

// ------------------------------------------------------------------ people dicts for rendering
#[derive(Clone, Default)]
pub struct Pp {
    pub n: String,
    pub g: String,
    pub r: String,
    pub from: String,
    pub item: String,
    pub itema: String,
    pub role: String,
    pub dead: bool,
}

pub type Rel = Vec<(&'static str, Option<String>)>;
type Ppl<'a> = [(&'static str, Option<&'a Pp>)];

fn render(t: &str, ppl: &Ppl, sym: &Map<String, Value>, rel: Option<&Rel>) -> String {
    let vars = scan_vars(t);
    let mut out = String::new();
    let mut last = 0;
    for (s, e, v) in vars {
        out.push_str(&t[last..s]);
        last = e;
        if let Some(x) = sym.get(v) {
            out.push_str(&pystr(x));
            continue;
        }
        let (who, key) = match v.split_once('_') {
            Some((a, b)) => (a, b),
            None => (v, ""),
        };
        let p = ppl.iter().find(|(k, _)| *k == who).and_then(|(_, p)| *p);
        let Some(p) = p else {
            out.push_str(&t[s..e]);
            continue;
        };
        if key.is_empty() {
            out.push_str(&p.n);
            continue;
        }
        let g = if is_gender(&p.g) { p.g.as_str() } else { "n" };
        if let Some(w) = pron_has(g, key) {
            out.push_str(w);
        } else if matches!(key, "He" | "His" | "Him") {
            let w = pron_has(g, &key.to_lowercase()).unwrap_or("");
            let mut c = w.chars();
            if let Some(f) = c.next() {
                out.extend(f.to_uppercase());
                out.push_str(c.as_str());
            }
        } else if key == "rel" {
            let r = rel.and_then(|r| r.iter().find(|(k, _)| *k == who)).and_then(|(_, r)| r.as_ref());
            match r {
                Some(r) if !r.is_empty() => out.push_str(&rel_word(r, g)),
                _ => out.push_str("friend"),
            }
        } else if matches!(key, "item" | "itema" | "from" | "role") {
            out.push_str(match key {
                "item" => &p.item,
                "itema" => &p.itema,
                "from" => &p.from,
                _ => &p.role,
            });
        } else {
            out.push_str(&t[s..e]);
        }
    }
    out.push_str(&t[last..]);
    cap_first(&out)
}

fn cap_first(s: &str) -> String {
    let mut c = s.chars();
    match c.next() {
        Some(f) => {
            let mut o: String = f.to_uppercase().collect();
            o.push_str(c.as_str());
            o
        }
        None => String::new(),
    }
}

pub fn map_key(name: &str) -> String {
    let mut n = name.trim_end().to_string();
    if n.ends_with("(Part I)") {
        n.truncate(n.len() - "(Part I)".len());
    }
    let n = n.trim().to_string();
    if n == "Plaza" {
        "Financial Plaza".into()
    } else {
        n
    }
}

fn map_data(name: &str) -> Option<&'static Value> {
    data::t("clan_lore_maps", "MAPS").get(name).filter(|m| truthy(m))
}

fn map_text(name: &str) -> String {
    let md = map_data(name);
    let art = match md.and_then(|m| m.get("art")) {
        Some(a) => pystr(a),
        None => (if matches!(name, "Hillside" | "Downtown" | "Houses" | "Suburbs" | "Jackson Suburbs" | "Capitol Hill Shops" | "Financial Plaza") { "" } else { "the" }).to_string(),
    };
    format!("{} {}", art, name).trim().to_string()
}

fn map_sites(name: &str) -> Vec<String> {
    let s: Vec<String> = map_data(name).and_then(|m| m.get("sites")).and_then(|s| s.as_array()).map(|a| a.iter().map(pystr).collect()).unwrap_or_default();
    if s.is_empty() {
        ["the main hall", "the back stairs", "the loading door", "the roof", "the yard", "the cellar"].iter().map(|x| x.to_string()).collect()
    } else {
        s
    }
}

fn nd_text(n: i64) -> String {
    let n = n.max(1);
    let numw = data::strs(tb("NUMW"));
    if n > 1 && (n as usize) < numw.len() {
        format!("{} days", numw[n as usize])
    } else if n == 1 {
        "a day".into()
    } else {
        format!("{} days", n)
    }
}

// ------------------------------------------------------------------ the day
struct Day<'a> {
    st: &'a mut Value,
    lo: Value,
    seed: String,
    day: i64,
    f: &'static str,
    used: HashSet<String>,
    m: Option<Value>,
    map: Option<String>,
    rows: Vec<Value>,
    today: Vec<Value>,
}

fn lo_new() -> Value {
    json!({"v": cn("STATE_V"), "c": {}, "b": {}, "t": [], "u": [], "tn": 0, "ns": 0, "mlog": [], "dm": {}, "q": {}, "mem": []})
}

impl<'a> Day<'a> {
    fn new(st: &'a mut Value, newc: &Value, r: &Value) -> Day<'a> {
        let ok = st.get("lo").map_or(false, |lo| lo.is_object() && lo.get("v").map(int_of) == Some(cn("STATE_V")) && lo.get("v").map_or(false, |v| v.is_i64() || v.is_u64()));
        let lo = if ok {
            std::mem::take(&mut st["lo"])
        } else {
            st["lo"] = Value::Null; // (the key takes its place now, the value is written back at the end)
            lo_new()
        };
        let day = if truthy(newc) { newc.get("day").or_else(|| st.get("day")).map(int_of).unwrap_or(0) } else { st.get("day").map(int_of).unwrap_or(0) };
        let f = fk(st);
        let seed = format!("{}:{}", st.get("seed").map(pystr).unwrap_or_default(), st.get("run").map(pystr).unwrap_or_else(|| "1".into()));
        let used = lo.get("u").and_then(|u| u.as_array()).map(|a| a.iter().map(pystr).collect()).unwrap_or_default();
        let m = r.get("match").filter(|m| m.is_object() && m.get("map").map_or(false, truthy)).cloned();
        let map = m.as_ref().map(|m| map_key(&pystr(&m["map"])));
        Day { st, lo, seed, day, f, used, m, map, rows: Vec::new(), today: Vec::new() }
    }

    fn finish(self) {
        self.st["lo"] = self.lo;
    }

    fn by_id(&self, i: i64) -> Option<Value> {
        self.st.get("people")?.as_array()?.iter().find(|p| p.get("i").map(int_of) == Some(i) && p.get("i").is_some()).cloned()
    }

    fn people(&self) -> Vec<Value> {
        self.st.get("people").and_then(|p| p.as_array()).cloned().unwrap_or_default()
    }

    fn th(&self, idx: usize) -> &Value {
        &self.lo["t"][idx]
    }

    fn thm(&mut self, idx: usize) -> &mut Value {
        &mut self.lo["t"][idx]
    }

    // -- persona
    fn persona(&mut self, p: &Value) -> Value {
        let key = p.get("i").map(pystr).unwrap_or_else(|| "None".into());
        if let Some(c) = self.lo["c"].get(&key) {
            return c.clone();
        }
        let f = self.f;
        let taken_o: HashSet<i64> = self.lo["c"].as_object().map(|o| o.values().map(|v| vi(v, "o")).collect()).unwrap_or_default();
        let org = origins();
        let mut oi: Vec<usize> = (0..org.len()).filter(|i| matches!(strv(&org[*i], 1), s if s == "*" || s == f) && !taken_o.contains(&(*i as i64))).collect();
        if oi.is_empty() {
            oi = (0..org.len()).filter(|i| matches!(strv(&org[*i], 1), s if s == "*" || s == f)).collect();
        }
        let taken: HashSet<i64> = self.lo["c"].as_object().map(|o| o.values().map(|v| vi(v, "it")).collect()).unwrap_or_default();
        let its = items();
        let mut ii: Vec<usize> = (0..its.len()).filter(|i| matches!(strv(&its[*i], 0), s if s == "*" || s == f) && !taken.contains(&(*i as i64))).collect();
        if ii.is_empty() {
            ii = (0..its.len()).filter(|i| matches!(strv(&its[*i], 0), s if s == "*" || s == f)).collect();
        }
        let pi = p.get("i").map(pystr).unwrap_or_else(|| "None".into());
        let pn = vs(p, "n");
        let o = if oi.is_empty() { 0 } else { oi[(hh!(self.seed, "origin", pi, pn) % oi.len() as u64) as usize] };
        let it = if ii.is_empty() { 0 } else { ii[(hh!(self.seed, "item", pi, pn) % ii.len() as u64) as usize] };
        let c = json!({"o": o, "it": it});
        self.lo["c"][&key] = c.clone();
        c
    }

    /// A render dict of a living person p (or a dead record).
    fn pp(&mut self, p: &Value, dead: bool) -> Pp {
        let key = p.get("i").map(pystr).unwrap_or_else(|| "None".into());
        let mut c = self.lo["c"].get(&key).cloned();
        if c.is_none() && !dead {
            c = Some(self.persona(p));
        }
        let g = p.get("g").and_then(|g| g.as_str()).filter(|g| is_gender(g)).unwrap_or("n").to_string();
        let r = p.get("r").map(pystr).unwrap_or_default();
        let mut out = Pp { n: vs(p, "n"), g, r: r.clone(), ..Default::default() };
        if let Some(c) = c.filter(|c| truthy(c)) {
            let (org, its) = (origins(), items());
            let o = &org[(vi(&c, "o").rem_euclid(org.len().max(1) as i64)) as usize];
            let it = &its[(vi(&c, "it").rem_euclid(its.len().max(1) as i64)) as usize];
            out.from = strv(o, 2).to_string();
            out.item = strv(it, 2).to_string();
            out.itema = strv(it, 1).to_string();
        } else {
            out.from = "somewhere down the coast".into();
            out.item = "the knife".into();
            out.itema = "a folding knife".into();
        }
        let roles = data::t("clan_story_data", "ROLES");
        let rr = if p.get("r").is_some() { r.clone() } else { "scavenger".to_string() };
        let role = match roles.get(&r).and_then(|x| x.get(if self.f == "S" { 1 } else { 0 })) {
            Some(x) => pystr(x),
            None => rr,
        };
        let vowel = role.chars().next().map_or(true, |c| "aeiou".contains(c));
        out.role = if r != "medic" && r != "cook" { format!("{}{}", if !vowel { "a " } else { "an " }, role) } else { format!("the {}", role) };
        out.dead = dead;
        out
    }

    fn dead_pp(&mut self, x: &Value) -> Pp {
        let p = json!({"i": x.get("i").cloned().unwrap_or(Value::Null), "n": x["n"].clone(), "g": x.get("g").cloned().unwrap_or_else(|| json!("n")), "r": x.get("r").cloned().unwrap_or_else(|| json!(""))});
        self.pp(&p, true)
    }

    // -- symbols
    fn sym_base(&self) -> Map<String, Value> {
        let w = self.f == "W";
        let mut s = Map::new();
        s.insert("enemy".into(), json!(if w { "Scars" } else { "Wolves" }));
        s.insert("enemy1".into(), json!(if w { "a Scar" } else { "a Wolf" }));
        s.insert("camp".into(), json!(if w { "the FOB" } else { "the village" }));
        s.insert("leader".into(), json!(if w { "Isaac" } else { "the Elders" }));
        s.insert("n".into(), json!(self.people().len() as i64 + 1)); // the crew counting the writer ("we are {n}")
        s.insert("day".into(), json!(self.day));
        s.insert("week".into(), json!(cl::week_day(self.day).0));
        // the crew's own transport (Seraphites never use trucks)
        s.insert("trucks".into(), json!(if w { "trucks" } else { "boats" }));
        s.insert("truck".into(), json!(if w { "truck" } else { "boat" }));
        s.insert("Trucks".into(), json!(if w { "Trucks" } else { "Boats" }));
        s.insert("Truck".into(), json!(if w { "Truck" } else { "Boat" }));
        s
    }

    fn sym_map(&self, s: &mut Map<String, Value>, name: &str, zero: bool, salt: &str) {
        let sites = map_sites(name);
        let n = sites.len() as u64;
        let a = hh!(self.seed, "site", name, self.day, salt) % n;
        let b = (a + 1 + hh!(self.seed, "site2", name, self.day, salt) % (n.saturating_sub(1)).max(1)) % n;
        let mt = map_text(name);
        if zero {
            s.insert("map0".into(), json!(mt));
            s.insert("Map0".into(), json!(cap_first(&mt)));
            s.insert("site0".into(), json!(sites[a as usize]));
        } else {
            s.insert("map".into(), json!(mt));
            s.insert("Map".into(), json!(cap_first(&mt)));
            s.insert("site".into(), json!(sites[a as usize]));
            s.insert("site2".into(), json!(sites[b as usize]));
        }
    }

    // -- template choice (once per run)
    #[allow(clippy::too_many_arguments)]
    fn pick(&mut self, pool: &str, a: Option<&Pp>, b: Option<&Pp>, c: Option<&Pp>, d: Option<&Pp>, ra: Option<&str>, extra: &[&str], salt: &str) -> Option<String> {
        let ids = REG.pools.get(pool)?;
        let win = self.m.as_ref().map_or(false, |m| m.get("win").map_or(false, truthy));
        let mut cand: Vec<&String> = Vec::new();
        for i in ids {
            let t = &REG.tpl[i];
            if self.used.contains(i) || !(t.sc == "*" || t.sc == self.f) {
                continue;
            }
            if t.req.iter().any(|x| *x == "win" || *x == "loss") && ((t.req.contains(&"win") && !win) || (t.req.contains(&"loss") && win)) {
                continue;
            }
            if !req_ok(&t.req, ra, a, b, c, d) {
                continue;
            }
            if !fits(&t.vars, [a.is_some(), b.is_some(), c.is_some(), d.is_some()], extra) {
                continue;
            }
            cand.push(i);
        }
        if cand.is_empty() {
            return None;
        }
        let i = cand[(hh!(self.seed, "pick", pool, self.day, salt, self.rows.len()) % cand.len() as u64) as usize].clone();
        self.used.insert(i.clone());
        self.lo["u"].as_array_mut()?.push(Value::String(i.clone()));
        Some(i)
    }

    /// pick(pool, A, B, ...) with the usual two people.
    fn pick2(&mut self, pool: &str, a: &Pp, b: &Pp, ra: Option<&str>, extra: &[&str], salt: &str) -> Option<String> {
        self.pick(pool, Some(a), Some(b), None, None, ra, extra, salt)
    }

    // py: clan_lore.py _Day.job
    /// The name of a living adult with this job who is not one of the row's people; the fallback words when the camp has none.
    fn job(&self, role: &str, ppl: &Ppl) -> String {
        let names: HashSet<&str> = ppl.iter().filter_map(|(_, p)| p.map(|p| p.n.as_str())).collect();
        let mut people = self.people();
        people.sort_by_key(|q| q.get("i").map(pystr).unwrap_or_else(|| "None".into()));
        for p in &people {
            if p.get("r").and_then(|r| r.as_str()) == Some(role) && stage_v(p) != "kid" && !names.contains(vs(p, "n").as_str()) {
                return vs(p, "n");
            }
        }
        strv(&tb("JOB_FALLBACK")[role], if self.f == "S" { 1 } else { 0 }).to_string()
    }

    fn emit(&mut self, i: &str, ppl: &Ppl, sym: &Map<String, Value>, mood: &str, thread: Option<(&str, i64)>, rel: Option<&Rel>) -> bool {
        let t = &REG.tpl[i];
        let mut symj: Option<Map<String, Value>> = None;
        for role in ["medic", "cook"] {
            let cap = cap_first(role);
            if t.head.contains(&format!("{{{}}}", role)) || t.body.contains(&format!("{{{}}}", role)) || t.head.contains(&format!("{{{}}}", cap)) || t.body.contains(&format!("{{{}}}", cap)) {
                let w = self.job(role, ppl);
                let m = symj.get_or_insert_with(|| sym.clone());
                m.insert(role.to_string(), json!(w));
                m.insert(cap, json!(cap_first(&w)));
            }
        }
        let sym = symj.as_ref().unwrap_or(sym);
        let hd = render(t.head, ppl, sym, rel).to_uppercase();
        let bd = render(t.body, ppl, sym, rel);
        let text = format!("DAY {}: {}. {}", self.day, hd, bd);
        self.today.push(json!({"lid": format!("lo/{}", i), "head": hd, "body": bd, "pool": t.pool}));
        let mut p = Map::new();
        for (k, v) in ppl {
            if let Some(v) = v {
                p.insert(k.to_string(), json!([v.n, if v.g.is_empty() { "n" } else { &v.g }, v.r]));
            }
        }
        let mut params = Map::new();
        params.insert("p".into(), Value::Object(p));
        params.insert("s".into(), Value::Object(sym.clone()));
        if let Some(rel) = rel.filter(|r| !r.is_empty()) {
            params.insert("rel".into(), Value::Array(rel.iter().map(|(k, _)| json!(k)).collect()));
        }
        if let Some((th, step)) = thread {
            params.insert("a".into(), json!(th));
            params.insert("n".into(), json!(step));
        }
        let names: Vec<Value> = "ABCD".chars().filter_map(|k| ppl.iter().find(|(kk, _)| kk.starts_with(k) && kk.len() == 1).and_then(|(_, p)| *p)).filter(|p| !p.dead).map(|p| json!(p.n)).collect();
        let style = format!("lore_{}", t.pool.split('.').next().unwrap_or(""));
        self.rows.push(json!({"kind": "lore", "mood": mood, "text": text, "names": names, "lid": format!("lo/{}", i), "params": Value::Object(params), "style": style}));
        true
    }

    // -- bonds
    fn ensure_bonds(&mut self, day: i64) {
        for p in self.people() {
            self.persona(&p);
        }
        let n = self.people().len();
        for pi in 0..n {
            let p = self.people()[pi].clone();
            let kid = p.get("k").filter(|k| truthy(k)).map(int_of).unwrap_or(0);
            let Some(q) = self.by_id(kid) else { continue };
            let (pid, qid) = (vi(&p, "i"), vi(&q, "i"));
            if self.lo["b"].get(bkey(pid, qid)).is_some() {
                continue;
            }
            let (sp, sq) = (stage_v(&p), stage_v(&q));
            let rank = |s: &str| match s {
                "kid" => 0i64,
                "adult" => 1,
                _ => 2,
            };
            if sp == sq {
                self.lo["b"][bkey(pid, qid)] = json!(["sib", 0]);
            } else if (rank(sp) - rank(sq)).abs() == 2 {
                self.lo["b"][bkey(pid, qid)] = json!(["gpa", if rank(sp) > rank(sq) { pid } else { qid }]);
            } else {
                self.lo["b"][bkey(pid, qid)] = json!(["par", if rank(sp) > rank(sq) { pid } else { qid }]);
            }
            if sp != "kid" || sq != "kid" {
                // q["l"] = p.get("l", q.get("l"))
                let l = self.st["people"][pi].get("l").cloned().or_else(|| q.get("l").cloned()).unwrap_or(Value::Null);
                if let Some(qi) = self.people().iter().position(|x| vi(x, "i") == qid) {
                    self.st["people"][qi]["l"] = l;
                }
            }
        }
        let mut free: Vec<Value> = self.people().into_iter().filter(|p| bonds_of(&self.lo, vi(p, "i")).is_empty()).collect();
        free.sort_by_key(|p| hh!(self.seed, "free", day, vi(p, "i")));
        let mut used: HashSet<i64> = HashSet::new();
        for p in &free {
            let pid = vi(p, "i");
            if used.contains(&pid) {
                continue;
            }
            if stage_v(p) == "kid" {
                let mut tutors: Vec<Value> = self.people().into_iter().filter(|q| stage_v(q) != "kid" && vi(q, "i") != pid && bonds_of(&self.lo, vi(q, "i")).len() < 2).collect();
                tutors.sort_by_key(|q| hh!(self.seed, "tutor", pid, vi(q, "i")));
                if let Some(t) = tutors.first() {
                    self.lo["b"][bkey(pid, vi(t, "i"))] = json!(["men", vi(t, "i")]);
                    used.insert(pid);
                }
                continue;
            }
            let mates: Vec<&Value> = free.iter().filter(|q| vi(q, "i") != pid && !used.contains(&vi(q, "i")) && stage_v(q) != "kid").collect();
            if mates.is_empty() {
                let mut room: Vec<Value> = self.people().into_iter().filter(|q| vi(q, "i") != pid && stage_v(q) != "kid" && bonds_of(&self.lo, vi(q, "i")).len() < 2).collect();
                room.sort_by_key(|q| hh!(self.seed, "fr", pid, vi(q, "i")));
                if let Some(q) = room.first() {
                    self.lo["b"][bkey(pid, vi(q, "i"))] = json!(["fri", 0]);
                    used.insert(pid);
                }
                continue;
            }
            let qid = vi(mates[0], "i");
            let x = pct(hh!(self.seed, "bt", pid, qid));
            let t = if x < 30 { "spo" } else if x < 45 { "lov" } else { "fri" };
            self.lo["b"][bkey(pid, qid)] = json!([t, 0]);
            if t == "spo" {
                // q["l"] = p.get("l", q.get("l"))
                let pl = self.people().iter().find(|x| vi(x, "i") == pid).and_then(|x| x.get("l").cloned());
                let ql = self.people().iter().find(|x| vi(x, "i") == qid).and_then(|x| x.get("l").cloned());
                if let Some(qi) = self.people().iter().position(|x| vi(x, "i") == qid) {
                    self.st["people"][qi]["l"] = pl.or(ql).unwrap_or(Value::Null);
                }
            }
            used.insert(pid);
            used.insert(qid);
        }
    }

    /// The living person most bound to id i, and (rel of i to them, rel of them to i).
    fn bound(&self, i: i64) -> Option<(Value, (String, String))> {
        let order = data::strs(tb("REL_ORDER"));
        let mut best: Option<(usize, Value, (String, String))> = None;
        for q in bonds_of(&self.lo, i) {
            let Some(p) = self.by_id(q) else { continue };
            let Some(rel) = bond(&self.lo, i, q) else { continue };
            let rank = order.iter().position(|o| *o == rel.0).unwrap_or(99);
            if best.as_ref().map_or(true, |b| rank < b.0) {
                best = Some((rank, p, rel));
            }
        }
        best.map(|b| (b.1, b.2))
    }

    fn witness(&self) -> Option<Value> {
        let mut ppl: Vec<Value> = self.people().into_iter().filter(|p| stage_v(p) != "kid").collect();
        ppl.sort_by_key(|p| hh!(self.seed, "wit", self.day, vi(p, "i")));
        ppl.into_iter().next()
    }

    fn new_thread(&mut self, kind: &str, a: &Value, b: Option<&Value>, rel: Option<&(String, String)>, v: Option<Value>) -> usize {
        let tn = vi(&self.lo, "tn") + 1;
        self.lo["tn"] = json!(tn);
        let t = json!({"id": format!("L{}", tn), "k": kind, "s": 0, "due": self.day, "A": a.get("i").cloned().unwrap_or(Value::Null), "An": a["n"].clone(),
                       "Ag": a.get("g").cloned().unwrap_or_else(|| json!("n")), "Ar": a.get("r").cloned().unwrap_or_else(|| json!("")),
                       "B": b.map_or(json!(0), |b| b["i"].clone()), "rel": rel.map_or(Value::Null, |r| json!([r.0, r.1])), "v": v.filter(|v| truthy(v)).unwrap_or_else(|| json!({})), "d0": self.day});
        let arr = self.lo["t"].as_array_mut().unwrap();
        arr.push(t);
        arr.len() - 1
    }

    fn remember(&mut self, x: &Value, cause: &str, mname: Option<&str>) {
        let key = x.get("i").map(pystr).unwrap_or_else(|| "None".into());
        self.lo["dm"][&key] = json!({"i": x.get("i").cloned().unwrap_or(Value::Null), "n": x["n"].clone(), "g": x.get("g").cloned().unwrap_or_else(|| json!("n")),
                                     "r": x.get("r").cloned().unwrap_or_else(|| json!("")), "c": cause, "d": self.day, "m": mname});
    }

    fn start_grief(&mut self, x: &Value, b: Option<&Value>, rel: Option<&(String, String)>, mname: Option<&str>) {
        let Some(b) = b else { return };
        let open = self.lo["t"].as_array().map_or(0, |a| a.iter().filter(|t| t.get("k").and_then(|k| k.as_str()) == Some("grief") && !t.get("done").map_or(false, truthy)).count());
        if open as i64 >= cn("GRIEF_MAX") {
            return;
        }
        let a = json!({"i": x.get("i").cloned().unwrap_or(Value::Null), "n": x["n"].clone(), "g": x.get("g").cloned().unwrap_or_else(|| json!("n")), "r": x.get("r").cloned().unwrap_or_else(|| json!(""))});
        let idx = self.new_thread("grief", &a, Some(b), rel, Some(json!({"map0": mname, "mapdone": 0})));
        let steps = tb("GRIEF_STEPS");
        let d0 = steps.get(0).and_then(|s| s.get(1)).map(int_of).unwrap_or(0);
        let day = self.day;
        self.thm(idx)["due"] = json!(day + d0);
    }

    // -- deaths
    /// The story this death is told as (see STORY_P); the death's own cause when none.
    fn story_cause(&mut self, x: &Value, b: Option<&Value>) -> String {
        let cause = x.get("c").and_then(|c| c.as_str()).unwrap_or("").to_string();
        let open = self.lo["t"].as_array().map_or(0, |a| a.iter().filter(|t| t.get("k").and_then(|k| k.as_str()) == Some("gone") && !t.get("done").map_or(false, truthy)).count());
        let sd_today = self.lo.get("sd").map(int_of) == Some(self.day) && self.lo.get("sd").is_some();
        let Some(b) = b else { return cause };
        if stage_v(b) == "kid" || stage_v(x) != "adult" || sd_today || open as i64 >= cn("STORY_GONE_MAX") {
            return cause;
        }
        let roll = pct(hh!(self.seed, "story", vs(x, "n"), self.day));
        let mut acc = 0u64;
        if let Some(rows) = tb("STORY_P").get(cause.as_str()).and_then(|r| r.as_array()) {
            for r in rows {
                acc += r.get(1).map(int_of).unwrap_or(0) as u64;
                if roll < acc {
                    let sc = strv(r, 0).to_string();
                    if sc == "bite" {
                        let il = x.get("il").filter(|v| truthy(v)).map(pystr).unwrap_or_default();
                        let cover = tb("BITE_COVER").as_array().map_or(false, |a| a.iter().any(|v| pystr(v) == il));
                        if self.lo.get("hs").map(int_of).unwrap_or(0) >= 2 || !cover {
                            return cause; // (starving camp, or the diary named a sickness a bite cannot pass for)
                        }
                    }
                    self.lo["sd"] = json!(self.day);
                    return sc;
                }
            }
        }
        cause
    }

    fn tell_death(&mut self, x: &Value) -> bool {
        if x.get("c").and_then(|c| c.as_str()) == Some("suicide") {
            return false;
        }
        let xi = vi(x, "i");
        let xn = vs(x, "n");
        let a = self.dead_pp(x);
        let (mut b, mut rel) = match self.bound(xi) {
            Some((b, r)) => (Some(b), Some(r)),
            None => (None, None),
        };
        let mut cause_s = self.story_cause(x, b.as_ref());
        let xc = x.get("c").and_then(|c| c.as_str()).unwrap_or("").to_string();
        if cause_s == xc && matches!(xc.as_str(), "illness" | "starved") && self.m.as_ref().map_or(false, |m| !m.get("win").map_or(false, truthy)) && self.lo.get("hs").map(int_of).unwrap_or(0) >= 1 && stage_v(x) == "adult"
            && (pct(hh!(self.seed, "wound", xn, self.day)) as i64) < cn("WOUND_P")
        {
            cause_s = "wound".into(); // today's raid came home short: hurt out there, and nothing here to treat it
        }
        let cause = cause_s.as_str();
        let mut s = self.sym_base();
        let lone_pool = match cause {
            "lost" => Some("lone.lost"),
            "walkout" => Some("lone.walkout"),
            "attack" => Some("lone.attack"),
            "bite" | "bite_kin" | "turned" => Some("lone.bite"),
            "mercy" | "illness" => Some("lone.ill"),
            "starved" => Some("lone.starve"),
            "wound" => Some("lone.wound"),
            _ => None,
        };
        let kid = stage_r(&a.r) == "kid";
        let lone_pool = if kid && matches!(cause, "illness" | "starved" | "mercy") { Some("lone.kid") } else { lone_pool }; // an orphan: the camp tells it
        if let Some(bb) = &b {
            if matches!(cause, "bite" | "bite_kin" | "turned" | "mercy" | "lost" | "walkout") && stage_v(bb) == "kid" {
                let alt: Vec<Value> = bonds_of(&self.lo, xi).into_iter().filter_map(|j| self.by_id(j)).filter(|q| stage_v(q) != "kid").collect();
                if let Some(q0) = alt.first() {
                    rel = bond(&self.lo, xi, vi(q0, "i"));
                    b = Some(q0.clone());
                } else {
                    b = None;
                    rel = None;
                }
            }
        }
        if let Some(map) = self.map.clone() {
            self.sym_map(&mut s, &map, false, "");
        }
        let Some(b) = b else {
            let Some(cw) = self.witness() else { return false };
            let Some(lone_pool) = lone_pool else { return false };
            let cpp = self.pp(&cw, false);
            let extra: &[&str] = if self.m.is_some() { &["map"] } else { &[] };
            let mut cause = cause;
            let mut i = self.pick(lone_pool, Some(&a), None, Some(&cpp), None, None, extra, &xn);
            if i.is_none() && cause == "wound" {
                // (no wound row left: told as the sickness / hunger it was)
                cause = xc.as_str();
                i = self.pick(if cause == "illness" { "lone.ill" } else { "lone.starve" }, Some(&a), None, Some(&cpp), None, None, extra, &xn);
            }
            let Some(i) = i else { return false };
            let mw = if cause == "wound" { self.map.clone() } else { None };
            self.remember(x, cause, mw.as_deref());
            self.emit(&i, &[("A", Some(&a)), ("C", Some(&cpp))], &s, "grieving", None, None);
            return true;
        };
        let rel = rel.unwrap();
        let bp = self.pp(&b, false);
        let relmap: Rel = vec![("A", Some(rel.0.clone())), ("B", Some(rel.1.clone()))];
        let ppl = [("A", Some(&a)), ("B", Some(&bp))];
        let aval = json!({"i": x.get("i").cloned().unwrap_or(Value::Null), "n": x["n"].clone(), "g": x.get("g").cloned().unwrap_or_else(|| json!("n")), "r": x.get("r").cloned().unwrap_or_else(|| json!(""))});
        if (cause == "lost" || cause == "walkout" || cause == "atk") && !kid {
            let last_map = self.lo["mlog"].as_array().and_then(|m| m.last()).map(|m| strv(m, 1).to_string());
            if self.m.is_none() {
                if let Some(lm) = &last_map {
                    self.sym_map(&mut s, lm, false, "");
                }
            }
            let mname = self.map.clone().or(last_map).unwrap_or_else(|| "Hillside".into());
            let pool = match cause {
                "walkout" => "gone.walkout",
                "atk" => "gone.missing.atk",
                _ => "gone.missing",
            };
            let Some(i) = self.pick2(pool, &a, &bp, Some(rel.0.as_str()), &["map"], &xn) else {
                if cause == "atk" {
                    // (no row left for this pair: told as a death at the wall)
                    return self.tell_plain(x, &a, &b, &bp, &rel, &relmap, &ppl, &s, "attack", kid);
                }
                return false;
            };
            let cond = wpick(tb("CAUSE_FOUND").get(cause).unwrap_or(&Value::Null), hh!(self.seed, "cond", xn, self.day));
            let idx = self.new_thread("gone", &aval, Some(&b), Some(&rel), Some(json!({"map0": mname, "cause": cause, "cond": cond})));
            let due = self.day + 1 + (hh!(self.seed, "srch", xn) % 2) as i64;
            let th = self.thm(idx);
            th["s"] = json!(1);
            th["due"] = json!(due);
            let id = vs(th, "id");
            self.remember(x, cause, Some(&mname));
            return self.emit(&i, &ppl, &s, "afraid", Some((&id, 0)), Some(&relmap));
        }
        if cause == "bite" || cause == "bite_kin" {
            let mlog: Vec<Value> = self.lo["mlog"].as_array().cloned().unwrap_or_default();
            let mut prev: Vec<Value> = mlog.iter().filter(|m| vi_at(m, 0) < self.day).cloned().collect();
            if prev.len() > 3 {
                prev = prev[prev.len() - 3..].to_vec();
            }
            if prev.is_empty() {
                prev = mlog.last().cloned().into_iter().collect();
            }
            let mut pm_map: Option<String> = None;
            if !prev.is_empty() {
                let pm = &prev[(hh!(self.seed, "bitemap", xn) % prev.len() as u64) as usize];
                let name = strv(pm, 1).to_string();
                self.sym_map(&mut s, &name, true, "");
                s.insert("nd".into(), json!(nd_text(self.day - vi_at(pm, 0))));
                pm_map = Some(name);
            }
            let m0 = pm_map.clone().filter(|m| !m.is_empty());
            let idx = self.new_thread("bite", &aval, Some(&b), Some(&rel), Some(json!({"map0": pm_map.clone().unwrap_or_default()})));
            let ex: &[&str] = if !prev.is_empty() { &["map0", "nd"] } else { &[] };
            let i1 = self.pick2("bite.hidden", &a, &bp, Some(rel.0.as_str()), ex, &xn);
            let i2 = self.pick2("bite.end", &a, &bp, Some(rel.0.as_str()), ex, &xn);
            if i1.is_none() && i2.is_none() {
                return false;
            }
            let id = vs(self.th(idx), "id");
            if let Some(i1) = i1 {
                self.emit(&i1, &ppl, &s, "afraid", Some((&id, 0)), Some(&relmap));
            }
            if let Some(i2) = i2 {
                self.emit(&i2, &ppl, &s, "grieving", Some((&id, 1)), Some(&relmap));
            }
            self.remember(x, cause, m0.as_deref());
            self.start_grief(x, Some(&b), Some(&rel), m0.as_deref());
            return true;
        }
        self.tell_plain(x, &a, &b, &bp, &rel, &relmap, &ppl, &s, cause, kid)
    }

    #[allow(clippy::too_many_arguments)]
    fn tell_plain(&mut self, x: &Value, a: &Pp, b: &Value, bp: &Pp, rel: &(String, String), relmap: &Rel, ppl: &Ppl, s: &Map<String, Value>, cause: &str, kid: bool) -> bool {
        let xn = vs(x, "n");
        let aval = json!({"i": x.get("i").cloned().unwrap_or(Value::Null), "n": x["n"].clone(), "g": x.get("g").cloned().unwrap_or_else(|| json!("n")), "r": x.get("r").cloned().unwrap_or_else(|| json!(""))});
        let stg = stage_r(&a.r);
        let pool = match cause {
            "turned" => Some("turned.end"),
            "mercy" => Some("mercy.end"),
            "attack" => Some("atk.fall"),
            "wound" => Some("fade.wound"),
            "illness" => Some(if kid { "fade.ill.kid" } else if stg == "elder" { "fade.elder" } else if self.lo.get("hs").map(int_of).unwrap_or(0) >= 2 { "fade.hungry" } else { "fade.ill" }),
            "starved" => Some(if kid { "fade.starve.kid" } else if stg == "elder" { "fade.elder" } else { "fade.starve" }),
            _ => None,
        };
        let Some(pool) = pool else { return false };
        let extra: &[&str] = if self.m.is_some() { &["map"] } else { &[] };
        let mut i = self.pick2(pool, &a, &bp, Some(rel.0.as_str()), extra, &xn);
        let mut as_camp = false;
        if i.is_none() && kid {
            // (bound to the child but not kin: told from the camp's side)
            i = self.pick("lone.kid", Some(&a), None, Some(&bp), None, None, &[], &xn);
            as_camp = true;
        } else if i.is_none() && matches!(pool, "fade.ill.kid" | "fade.starve.kid" | "fade.elder" | "fade.hungry" | "fade.wound") {
            let xc = x.get("c").and_then(|c| c.as_str()).unwrap_or("");
            i = self.pick2(if xc == "illness" { "fade.ill" } else { "fade.starve" }, &a, &bp, Some(rel.0.as_str()), &[], &xn);
        }
        let Some(i) = i else { return false };
        let idx = self.new_thread(cause, &aval, Some(&b), Some(&rel), None);
        let id = vs(self.th(idx), "id");
        if as_camp {
            self.emit(&i, &[("A", Some(a)), ("C", Some(bp))], &s, "grieving", Some((&id, 0)), None);
        } else {
            self.emit(&i, &ppl, &s, "grieving", Some((&id, 0)), Some(&relmap));
        }
        let mw = if cause == "wound" { self.map.clone() } else { None };
        self.remember(x, cause, mw.as_deref());
        self.start_grief(x, Some(&b), Some(&rel), mw.as_deref());
        true
    }

    // -- running threads
    fn advance_threads(&mut self) -> i64 {
        let mut n = 0i64;
        let total = self.lo["t"].as_array().map_or(0, |a| a.len());
        for idx in 0..total {
            let th = self.th(idx).clone();
            if th.get("done").map_or(false, truthy) {
                continue;
            }
            let bid = th.get("B").filter(|b| truthy(b)).map(int_of);
            let b = bid.and_then(|i| self.by_id(i));
            let a0 = json!({"i": th["A"].clone(), "n": th["An"].clone(), "g": th["Ag"].clone(), "r": th["Ar"].clone()});
            let k = vs(&th, "k");
            if k == "seek" {
                if self.seek_step(idx) {
                    n += 1;
                }
                continue;
            }
            if k == "love" {
                if self.love_step(idx) {
                    n += 1;
                }
                continue;
            }
            let Some(b) = b else {
                self.thm(idx)["done"] = json!(1); // the one carrying the thread is gone
                continue;
            };
            if k == "gone" && vi(&th, "due") <= self.day && n < cn("MAX_THREAD_ROWS") {
                if self.gone_step(idx, &a0, &b) {
                    n += 1;
                }
            } else if k == "grief" {
                if self.grief_step(idx, &a0, &b, n) {
                    n += 1;
                }
            } else if matches!(k.as_str(), "bite" | "turned" | "mercy" | "attack" | "illness" | "starved" | "wound") {
                self.thm(idx)["done"] = json!(1);
            }
        }
        let kept: Vec<Value> = self.lo["t"].as_array().unwrap().iter().filter(|t| !t.get("done").map_or(false, truthy)).cloned().collect();
        let from = kept.len().saturating_sub(24);
        self.lo["t"] = Value::Array(kept[from..].to_vec());
        n
    }

    fn th_rel(&self, idx: usize) -> (Option<String>, Option<String>) {
        match self.th(idx).get("rel").and_then(|r| r.as_array()) {
            Some(r) => (r.get(0).and_then(|x| x.as_str()).map(String::from), r.get(1).and_then(|x| x.as_str()).map(String::from)),
            None => (None, None),
        }
    }

    fn gone_step(&mut self, idx: usize, a0: &Value, b: &Value) -> bool {
        let mut s = self.sym_base();
        let th = self.th(idx).clone();
        let id = vs(&th, "id");
        let m0 = th["v"].get("map0").filter(|m| truthy(m)).map(pystr).unwrap_or_else(|| "Hillside".into());
        self.sym_map(&mut s, &m0, true, &id);
        let a = self.pp(a0, true);
        let bp = self.pp(b, false);
        let (r0, r1) = self.th_rel(idx);
        let relmap: Rel = vec![("A", r0.clone()), ("B", r1)];
        let ppl = [("A", Some(&a)), ("B", Some(&bp))];
        let ra = r0.as_deref();
        let mut stp = vi(&th, "s");
        let day = self.day;
        if stp == 1 {
            self.thm(idx)["s"] = json!(2);
            if pct(hh!(self.seed, "skip", id)) < 45 {
                if let Some(i) = self.pick2("gone.search", &a, &bp, ra, &["map0"], &id) {
                    self.thm(idx)["due"] = json!(day + 1);
                    return self.emit(&i, &ppl, &s, "afraid", Some((&id, 1)), Some(&relmap));
                }
            }
            stp = 2;
        }
        if stp == 2 {
            let cond = th["v"].get("cond").map(pystr).unwrap_or_else(|| "inf".into());
            let mp = format!("map.{}.found.{}", m0, cond);
            let mut i: Option<String> = None;
            if pct(hh!(self.seed, "mapfound", id)) < 70 {
                if REG.pools.get(&mp).map_or(false, |p| !p.is_empty()) {
                    i = self.pick2(&mp, &a, &bp, ra, &["map0", "map"], &id);
                }
                if i.is_some() {
                    self.sym_map(&mut s, &m0, false, &id);
                }
            }
            if i.is_none() {
                i = self.pick2(&format!("gone.found.{}", cond), &a, &bp, ra, &["map0"], &id);
            }
            if i.is_none() && cond != "inf" {
                i = self.pick2("gone.found.inf", &a, &bp, ra, &["map0"], &id);
            }
            let t = self.thm(idx);
            t["s"] = json!(3);
            t["due"] = json!(day + 1);
            if let Some(i) = i {
                self.emit(&i, &ppl, &s, "grieving", Some((&id, 2)), Some(&relmap));
                if cond != "none" {
                    self.thm(idx)["v"]["site0"] = s.get("site0").cloned().unwrap_or(Value::Null);
                }
                return true;
            }
            return false;
        }
        if stp == 3 {
            self.thm(idx)["done"] = json!(1);
            let i = if th["v"].get("cond").and_then(|c| c.as_str()) != Some("none") { self.pick2("gone.home", &a, &bp, ra, &["map0"], &id) } else { None };
            let x = json!({"i": a0["i"].clone(), "n": a0["n"].clone(), "g": a0["g"].clone(), "r": a0["r"].clone()});
            self.start_grief_rel(&x, b, idx, &m0);
            if let Some(i) = i {
                return self.emit(&i, &ppl, &s, "grieving", Some((&id, 3)), Some(&relmap));
            }
        }
        false
    }

    /// _start_grief with the rel list of thread idx (which may be [None, None] / null).
    fn start_grief_rel(&mut self, x: &Value, b: &Value, idx: usize, mname: &str) {
        let open = self.lo["t"].as_array().map_or(0, |a| a.iter().filter(|t| t.get("k").and_then(|k| k.as_str()) == Some("grief") && !t.get("done").map_or(false, truthy)).count());
        if open as i64 >= cn("GRIEF_MAX") {
            return;
        }
        let relv = self.th(idx).get("rel").cloned().unwrap_or(Value::Null);
        let rel = relv.as_array().map(|r| (strv_opt(r.get(0)), strv_opt(r.get(1))));
        let ti = self.new_thread_raw_rel("grief", x, Some(b), rel, json!({"map0": mname, "mapdone": 0}));
        let steps = tb("GRIEF_STEPS");
        let d0 = steps.get(0).and_then(|s| s.get(1)).map(int_of).unwrap_or(0);
        let day = self.day;
        self.thm(ti)["due"] = json!(day + d0);
    }

    fn new_thread_raw_rel(&mut self, kind: &str, a: &Value, b: Option<&Value>, rel: Option<(Value, Value)>, v: Value) -> usize {
        let tn = vi(&self.lo, "tn") + 1;
        self.lo["tn"] = json!(tn);
        let t = json!({"id": format!("L{}", tn), "k": kind, "s": 0, "due": self.day, "A": a.get("i").cloned().unwrap_or(Value::Null), "An": a["n"].clone(),
                       "Ag": a.get("g").cloned().unwrap_or_else(|| json!("n")), "Ar": a.get("r").cloned().unwrap_or_else(|| json!("")),
                       "B": b.map_or(json!(0), |b| b["i"].clone()), "rel": rel.map_or(Value::Null, |r| json!([r.0, r.1])), "v": v, "d0": self.day});
        let arr = self.lo["t"].as_array_mut().unwrap();
        arr.push(t);
        arr.len() - 1
    }

    fn grief_step(&mut self, idx: usize, a0: &Value, b: &Value, n: i64) -> bool {
        let mut s = self.sym_base();
        let th = self.th(idx).clone();
        let id = vs(&th, "id");
        let a = self.pp(a0, true);
        let bp = self.pp(b, false);
        let (r0, r1) = self.th_rel(idx);
        let relmap: Rel = vec![("A", r0.clone()), ("B", r1)];
        let ppl = [("A", Some(&a)), ("B", Some(&bp))];
        let ra = r0.as_deref();
        let m0 = th["v"].get("map0").filter(|m| truthy(m)).map(pystr);
        if let Some(m0) = &m0 {
            if self.m.is_some() && self.map.as_deref() == Some(m0.as_str()) && !th["v"].get("mapdone").map_or(false, truthy) {
                // back on the map where A died: always told
                self.sym_map(&mut s, m0, true, &id);
                if let Some(site0) = th["v"].get("site0").filter(|x| truthy(x)) {
                    s.insert("site0".into(), site0.clone());
                }
                self.sym_map(&mut s, m0, false, &id);
                let i = self.pick2("grief.map", &a, &bp, ra, &["map0", "map"], &id);
                self.thm(idx)["v"]["mapdone"] = json!(1);
                if let Some(i) = i {
                    return self.emit(&i, &ppl, &s, "grieving", Some((&id, 10)), Some(&relmap));
                }
            }
        }
        if n >= cn("MAX_THREAD_ROWS") || vi(&th, "due") > self.day {
            return false;
        }
        let steps = tb("GRIEF_STEPS").as_array().cloned().unwrap_or_default();
        let step = vi(&th, "s");
        if step as usize >= steps.len() {
            self.thm(idx)["done"] = json!(1);
            return false;
        }
        let mut pool = strv(&steps[step as usize], 0).to_string();
        if pool == "grief.numb" && stage_v(b) == "kid" {
            pool = "grief.kid".into();
        }
        if pool == "grief.end" {
            pool = if pct(hh!(self.seed, "gend", id)) < 22 { "grief.end.bad".into() } else { "grief.end.ok".into() };
        }
        let ns = step + 1;
        self.thm(idx)["s"] = json!(ns);
        if (ns as usize) < steps.len() {
            let due = vi(&th, "d0") + steps[ns as usize].get(1).map(int_of).unwrap_or(0) + (hh!(self.seed, "gdue", id, ns) % 3) as i64;
            self.thm(idx)["due"] = json!(due);
        } else {
            self.thm(idx)["done"] = json!(1);
        }
        let mut i = self.pick2(&pool, &a, &bp, ra, &[], &id);
        if i.is_none() && pool == "grief.kid" {
            i = self.pick2("grief.numb", &a, &bp, ra, &[], &id);
        }
        if let Some(i) = i {
            return self.emit(&i, &ppl, &s, "grieving", Some((&id, ns)), Some(&relmap));
        }
        false
    }

    // -- seekers
    fn joins(&mut self) {
        let joined: Vec<Value> = self.people().into_iter().filter(|p| p.get("jd").map(int_of) == Some(self.day) && p.get("jd").is_some() && self.day > 0).collect();
        for p in joined {
            let pi = vi(&p, "i");
            if stage_v(&p) != "adult" || pct(hh!(self.seed, "seek", pi)) as i64 >= cn("SEEK_P") {
                continue;
            }
            let open = self.lo["t"].as_array().map_or(false, |a| a.iter().any(|t| t.get("k").and_then(|k| k.as_str()) == Some("seek") && !t.get("done").map_or(false, truthy)));
            if vi(&self.lo, "ns") >= cn("SEEK_MAX") || open {
                continue;
            }
            self.lo["ns"] = json!(vi(&self.lo, "ns") + 1);
            let rels = ["sib", "chi", "spo", "par", "lov"];
            let rel = rels[(hh!(self.seed, "qrel", pi) % rels.len() as u64) as usize];
            let taken: HashSet<String> = self.people().iter().map(|q| vs(q, "n")).chain(self.st["dead"].as_array().map(|d| d.iter().map(|x| vs(x, "n")).collect::<Vec<_>>()).unwrap_or_default()).collect();
            let names: Vec<(&'static str, &'static str)> = cs::pool_names(self.f).iter().copied().filter(|x| !taken.contains(x.0)).collect();
            if names.is_empty() {
                continue;
            }
            let (qn, qg) = names[(hh!(self.seed, "qname", pi) % names.len() as u64) as usize];
            let out = wpick_w(&[("dead", 40), ("turned", 30), ("enemy", 15), ("none", 15)], hh!(self.seed, "qout", pi));
            let idx = self.new_thread("seek", &p, None, None, Some(json!({"qn": qn, "qg": qg, "qrel": rel, "out": out})));
            let day = self.day;
            self.thm(idx)["B"] = json!(0);
            self.thm(idx)["due"] = json!(day);
            self.seek_step(idx);
        }
    }

    fn seek_step(&mut self, idx: usize) -> bool {
        let th = self.th(idx).clone();
        let Some(p) = self.by_id(vi(&th, "A")) else {
            self.thm(idx)["done"] = json!(1);
            return false;
        };
        if vi(&th, "due") > self.day {
            return false;
        }
        let a = self.pp(&p, false);
        let qg = vs(&th["v"], "qg");
        let q = Pp { n: vs(&th["v"], "qn"), g: if is_gender(&qg) { qg } else { "n".into() }, ..Default::default() };
        let mut s = self.sym_base();
        let relmap: Rel = vec![("Q", Some(vs(&th["v"], "qrel")))];
        let ppl = [("A", Some(&a)), ("Q", Some(&q))];
        let id = vs(&th, "id");
        let stp = vi(&th, "s");
        let day = self.day;
        if stp == 0 {
            let due = day + 3 + (hh!(self.seed, "sk1", id) % 3) as i64;
            let t = self.thm(idx);
            t["s"] = json!(1);
            t["due"] = json!(due);
            return match self.pick("seek.arrive", Some(&a), None, None, None, None, &["Q"], &id) {
                Some(i) => self.emit(&i, &ppl, &s, "hopeful", Some((&id, 0)), Some(&relmap)),
                None => false,
            };
        }
        if stp == 1 {
            let due = day + 3 + (hh!(self.seed, "sk2", id) % 6) as i64;
            let t = self.thm(idx);
            t["s"] = json!(2);
            t["due"] = json!(due);
            return match self.pick("seek.ask", Some(&a), None, None, None, None, &["Q"], &id) {
                Some(i) => self.emit(&i, &ppl, &s, "hopeful", Some((&id, 1)), Some(&relmap)),
                None => false,
            };
        }
        let out = vs(&th["v"], "out");
        if out == "none" {
            if day - vi(&th, "d0") < 18 {
                return false;
            }
            self.thm(idx)["done"] = json!(1);
            return match self.pick("seek.find.none", Some(&a), None, None, None, None, &["Q"], &id) {
                Some(i) => self.emit(&i, &ppl, &s, "grieving", Some((&id, 2)), Some(&relmap)),
                None => false,
            };
        }
        if self.m.is_none() {
            return false;
        }
        self.thm(idx)["done"] = json!(1);
        let map = self.map.clone().unwrap_or_default();
        self.sym_map(&mut s, &map, false, &id);
        match self.pick(&format!("seek.find.{}", out), Some(&a), None, None, None, None, &["Q", "map"], &id) {
            Some(i) => self.emit(&i, &ppl, &s, if out != "enemy" { "grieving" } else { "afraid" }, Some((&id, 2)), Some(&relmap)),
            None => false,
        }
    }

    // -- love
    fn love_step(&mut self, idx: usize) -> bool {
        let th = self.th(idx).clone();
        let (Some(a), Some(b)) = (self.by_id(vi(&th, "A")), self.by_id(vi(&th, "B"))) else {
            self.thm(idx)["done"] = json!(1);
            return false;
        };
        if vi(&th, "due") > self.day {
            return false;
        }
        let s = self.sym_base();
        let ap = self.pp(&a, false);
        let bp = self.pp(&b, false);
        let id = vs(&th, "id");
        let step = vi(&th, "s");
        let day = self.day;
        let (ai, bi) = (vi(&a, "i"), vi(&b, "i"));
        let mut pool = ["love.spark", "love.grow", "love.end"][step.min(2) as usize].to_string();
        if pool == "love.end" {
            pool = if pct(hh!(self.seed, "rift", id)) < 25 { "love.rift".into() } else { "love.wed".into() };
            self.thm(idx)["done"] = json!(1);
            if pool == "love.wed" {
                self.lo["b"][bkey(ai, bi)] = json!(["spo", 0]);
            }
        } else {
            if step == 1 {
                self.lo["b"][bkey(ai, bi)] = json!(["lov", 0]);
            }
            let due = day + 5 + (hh!(self.seed, "lv", id, step) % 5) as i64;
            let t = self.thm(idx);
            t["s"] = json!(step + 1);
            t["due"] = json!(due);
        }
        let rel = bond(&self.lo, ai, bi).unwrap_or(("lov".into(), "lov".into()));
        let ra = if pool != "love.spark" { Some(rel.0.as_str()) } else { None };
        let relmap: Rel = vec![("A", Some(rel.0.clone())), ("B", Some(rel.1.clone()))];
        match self.pick2(&pool, &ap, &bp, ra, &[], &id) {
            Some(i) => self.emit(&i, &[("A", Some(&ap)), ("B", Some(&bp))], &s, "hopeful", Some((&id, step)), Some(&relmap)),
            None => false,
        }
    }

    // -- week beats, raid rows, living scenes
    fn week_beat(&mut self) {
        let (w, dw) = cl::week_day(self.day);
        if dw != 1 || w < 2 {
            return;
        }
        if let Some(i) = self.pick(&format!("week.{}", w), None, None, None, None, None, &[], "wk") {
            let s = self.sym_base();
            self.emit(&i, &[], &s, "calm", None, None);
        }
    }

    // py: clan_lore.py _short_row
    /// Days the clan brought home less than it needs, and the first full meal after two or more of them.
    fn short_row(&mut self, hs_prev: i64) -> bool {
        let hs = self.lo.get("hs").map(int_of).unwrap_or(0);
        let day = self.day;
        let pool: &str = if hs == 0 {
            if hs_prev < 2 {
                return false;
            }
            "short.end"
        } else {
            if self.lo.get("nh").map(int_of).unwrap_or(0) >= cn("SHORT_MAX") {
                return false;
            }
            let k = if hs == 1 { 0 } else if hs <= 3 { 1 } else { 2 };
            if pct(hh!(self.seed, "short", day)) as i64 >= tb("SHORT_P")[k].as_i64().unwrap_or(0) {
                return false;
            }
            if hs == 1 { "short.first" } else if hs <= 3 { "short.mid" } else { "short.long" }
        };
        let mut pairs: Vec<(Value, Value)> = Vec::new();
        let keys: Vec<String> = self.lo["b"].as_object().map(|o| o.keys().cloned().collect()).unwrap_or_default();
        for k in keys {
            let mut it = k.splitn(2, '-');
            let ai: i64 = it.next().and_then(|v| v.parse().ok()).unwrap_or(0);
            let bi: i64 = it.next().and_then(|v| v.parse().ok()).unwrap_or(0);
            let (Some(mut a), Some(mut b)) = (self.by_id(ai), self.by_id(bi)) else { continue };
            if stage_v(&a) == "kid" && stage_v(&b) == "kid" {
                continue;
            }
            if stage_v(&a) == "kid" {
                std::mem::swap(&mut a, &mut b);
            }
            pairs.push((a, b));
        }
        pairs.sort_by_key(|z| hh!(self.seed, "shpair", day, vi(&z.0, "i"), vi(&z.1, "i")));
        let kids: Vec<(Value, Value)> = pairs.iter().filter(|z| stage_v(&z.1) == "kid").cloned().collect();
        let adults: Vec<(Value, Value)> = pairs.iter().filter(|z| stage_v(&z.1) != "kid").cloned().collect();
        let mut tries: Vec<((Value, Value), &str)> = Vec::new();
        if hs > 0 && !kids.is_empty() && (pct(hh!(self.seed, "shkid", day)) as i64) < cn("SHORT_KID_P") {
            tries.extend(kids.iter().take(2).map(|z| (z.clone(), "short.kid")));
            tries.extend(adults.iter().take(2).map(|z| (z.clone(), pool)));
        } else {
            tries.extend(adults.iter().take(4).map(|z| (z.clone(), pool)));
        }
        if tries.is_empty() {
            let mut grown: Vec<Value> = self.people().into_iter().filter(|p| stage_v(p) != "kid").collect();
            grown.sort_by_key(|p| hh!(self.seed, "shlone", day, vi(p, "i")));
            if grown.len() >= 2 {
                tries.push(((grown[0].clone(), grown[1].clone()), pool));
            }
        }
        let mut s = self.sym_base();
        if self.m.is_some() {
            let map = self.map.clone().unwrap_or_default();
            self.sym_map(&mut s, &map, false, "");
        }
        let ex: &[&str] = if self.m.is_some() { &["map"] } else { &[] };
        for ((a, b), pl) in tries {
            let rel = bond(&self.lo, vi(&a, "i"), vi(&b, "i"));
            let ap = self.pp(&a, false);
            let bp = self.pp(&b, false);
            if let Some(i) = self.pick(pl, Some(&ap), Some(&bp), None, None, rel.as_ref().map(|r| r.0.as_str()), ex, "short") {
                if hs > 0 {
                    self.lo["nh"] = json!(self.lo.get("nh").map(int_of).unwrap_or(0) + 1);
                }
                let relmap: Option<Rel> = rel.as_ref().map(|r| vec![("A", Some(r.0.clone())), ("B", Some(r.1.clone()))]);
                return self.emit(&i, &[("A", Some(&ap)), ("B", Some(&bp))], &s, if hs == 0 { "cheerful" } else { "worried" }, None, relmap.as_ref());
            }
        }
        false
    }

    fn raid_party(&self, salt: &str) -> Vec<Value> {
        let mut ppl: Vec<Value> = self.people().into_iter().filter(|p| stage_v(p) != "kid").collect();
        ppl.sort_by_key(|p| hh!(self.seed, "party", self.day, salt, vi(p, "i")));
        ppl.truncate(3);
        ppl
    }

    fn raid_row(&mut self) {
        let Some(m) = self.m.clone() else { return };
        let party = self.raid_party("raid");
        if party.len() < 2 {
            return;
        }
        let (a, b) = (party[0].clone(), party[1].clone());
        let c = party.get(2).cloned();
        let map = self.map.clone().unwrap_or_default();
        let mut s = self.sym_base();
        self.sym_map(&mut s, &map, false, "");
        let k = m.get("kills").filter(|x| truthy(x)).map(int_of).unwrap_or(0);
        let dn = m.get("downs").filter(|x| truthy(x)).map(int_of).unwrap_or(0);
        s.insert("k".into(), json!(k));
        s.insert("dn".into(), json!(dn));
        let mlog: Vec<Value> = self.lo["mlog"].as_array().cloned().unwrap_or_default();
        let seen_maps: Vec<String> = mlog[..mlog.len().saturating_sub(1)].iter().map(|x| strv(x, 1).to_string()).collect();
        let ap = self.pp(&a, false);
        let bp = self.pp(&b, false);
        let cp = c.as_ref().map(|c| self.pp(c, false));
        let rel = bond(&self.lo, vi(&a, "i"), vi(&b, "i"));
        let relmap: Option<Rel> = rel.as_ref().map(|r| vec![("A", Some(r.0.clone())), ("B", Some(r.1.clone()))]);
        let mut order: Vec<String> = Vec::new();
        let nfirst = self.lo["u"].as_array().map_or(0, |u| u.iter().filter(|i| REG.tpl.get(i.as_str().unwrap_or("")).map_or(false, |t| t.pool == "raid.first")).count());
        let uniq: HashSet<&String> = seen_maps.iter().collect();
        if !seen_maps.contains(&map) && (nfirst as i64) < cn("FIRST_MAX") && (uniq.len() < 3 || pct(hh!(self.seed, "first", self.day)) < 15) {
            order.push("raid.first".into());
        }
        let keys: Vec<String> = self.lo["dm"].as_object().map(|o| o.keys().cloned().collect()).unwrap_or_default();
        for key in keys {
            let x = self.lo["dm"][&key].clone();
            let xn = vs(&x, "n");
            let grieving = self.lo["t"].as_array().map_or(false, |t| t.iter().any(|t| matches!(t.get("k").and_then(|k| k.as_str()), Some("grief") | Some("gone")) && vs(t, "An") == xn));
            if x.get("m").and_then(|m| m.as_str()) == Some(map.as_str()) && !x.get("mm").map_or(false, truthy) && x.get("d").map(int_of) != Some(self.day) && !grieving {
                self.lo["dm"][&key]["mm"] = json!(1);
                let dp = self.pp(&json!({"i": x.get("i").cloned().unwrap_or(Value::Null), "n": x["n"].clone(), "g": x.get("g").cloned().unwrap_or_else(|| json!("n")), "r": x.get("r").cloned().unwrap_or_else(|| json!(""))}), true);
                let mut s0 = s.clone();
                self.sym_map(&mut s0, &map, true, "");
                let cb = cp.as_ref().unwrap_or(&bp);
                if let Some(i) = self.pick("mem.map", Some(&dp), None, Some(cb), None, None, &["map0", "map"], &xn) {
                    self.emit(&i, &[("A", Some(&dp)), ("C", Some(cb))], &s0, "grieving", None, None);
                    return;
                }
            }
        }
        if dn >= 3 {
            if (pct(hh!(self.seed, "owe", self.day)) as i64) < cn("OWE_P") {
                order.push("owe".into());
            }
            if pct(hh!(self.seed, "downs", self.day)) < 50 {
                order.push("raid.downs".into());
            }
        }
        if k >= 14 && pct(hh!(self.seed, "big", self.day)) < 50 {
            order.push("raid.big".into());
        }
        let win = m.get("win").map_or(false, truthy);
        let wl = if win { "win" } else { "loss" };
        if m.get("mode").map(pystr).as_deref() == Some("interrogation") {
            // an Interrogation raid is always told: the first one explains the safes, later ones do not
            let mut o: Vec<String> = Vec::new();
            if !self.lo.get("int1").map_or(false, truthy) {
                o.push(format!("raid.int.first.{}", wl));
            }
            o.push(format!("raid.int.{}", wl));
            o.extend(order.into_iter().filter(|p| p != "raid.first"));
            order = o;
        } else {
            if order.is_empty() && pct(hh!(self.seed, "raidp", self.day)) as i64 >= cn("RAID_P") {
                return;
            }
            order.push(format!("map.{}.raid", map));
            order.push(format!("raid.{}", wl));
        }
        for pool in order {
            let mut ex: Vec<&str> = vec!["map"];
            if k >= 3 {
                ex.push("k");
            }
            if dn >= 2 {
                ex.push("dn");
            }
            let ra = rel.as_ref().map(|r| r.0.as_str());
            if let Some(i) = self.pick(&pool, Some(&ap), Some(&bp), cp.as_ref(), None, ra, &ex, "raid") {
                if pool == "owe" && rel.is_none() {
                    self.lo["b"][bkey(vi(&a, "i"), vi(&b, "i"))] = json!(["fri", 0]);
                }
                if pool.starts_with("raid.int.") {
                    self.lo["int1"] = json!(1);
                }
                self.emit(&i, &[("A", Some(&ap)), ("B", Some(&bp)), ("C", cp.as_ref())], &s, if win { "cheerful" } else { "worried" }, None, relmap.as_ref());
                return;
            }
        }
    }

    fn life_row(&mut self) {
        if pct(hh!(self.seed, "life", self.day)) as i64 >= cn("LIFE_P") {
            return;
        }
        let alive = self.people();
        if alive.len() < 2 {
            return;
        }
        let day = self.day;
        // a love story starts now and then between two adults with no partner
        let has_love = self.lo["t"].as_array().map_or(false, |t| t.iter().any(|t| t.get("k").and_then(|k| k.as_str()) == Some("love")));
        if !has_love && pct(hh!(self.seed, "lovestart", day)) < 30 {
            let mut single: Vec<Value> = alive
                .iter()
                .filter(|p| {
                    stage_v(p) == "adult"
                        && !bonds_of(&self.lo, vi(p, "i")).iter().any(|q| matches!(bond(&self.lo, vi(p, "i"), *q), Some((t, _)) if t == "spo" || t == "lov"))
                })
                .cloned()
                .collect();
            single.sort_by_key(|p| hh!(self.seed, "single", day, vi(p, "i")));
            if let Some(a) = single.first() {
                for b in &single {
                    if vi(b, "i") != vi(a, "i") && bond(&self.lo, vi(a, "i"), vi(b, "i")).is_none() {
                        let idx = self.new_thread("love", a, Some(b), None, None);
                        if self.love_step(idx) {
                            return;
                        }
                        break;
                    }
                }
            }
        }
        let mut pairs: Vec<(Value, Value, String)> = Vec::new();
        let bs: Vec<(String, Value)> = self.lo["b"].as_object().map(|o| o.iter().map(|(k, v)| (k.clone(), v.clone())).collect()).unwrap_or_default();
        for (k, x) in bs {
            let mut it = k.splitn(2, '-');
            let ai: i64 = it.next().and_then(|v| v.parse().ok()).unwrap_or(0);
            let bi: i64 = it.next().and_then(|v| v.parse().ok()).unwrap_or(0);
            let (Some(mut a), Some(mut b)) = (self.by_id(ai), self.by_id(bi)) else { continue };
            let t = strv(&x, 0).to_string();
            if matches!(t.as_str(), "par" | "gpa" | "men") && x.get(1).map(int_of).unwrap_or(0) != ai {
                std::mem::swap(&mut a, &mut b);
            }
            pairs.push((a, b, t));
        }
        pairs.sort_by_key(|z| hh!(self.seed, "lifepair", day, vi(&z.0, "i"), vi(&z.1, "i")));
        for (a, b, t) in pairs.into_iter().take(4) {
            let base: Vec<&str> = match t.as_str() {
                "par" => vec!["kin.par"],
                "gpa" => vec!["kin.elder"],
                "sib" => vec!["kin.sib"],
                "fri" => vec!["fri.old"],
                "men" => vec!["kin.elder", "fri.old"],
                "spo" | "lov" => vec!["love.grow"],
                _ => vec![],
            };
            let mut pools: Vec<String> = base.iter().map(|s| s.to_string()).collect();
            let po = self.persona(&a);
            let org = origins();
            let oid = strv(&org[(vi(&po, "o").rem_euclid(org.len().max(1) as i64)) as usize], 0).to_string();
            pools.push(format!("past.{}", oid));
            if pct(hh!(self.seed, "rival", day)) < 15 {
                pools.insert(0, "rival".into());
            }
            let rel = bond(&self.lo, vi(&a, "i"), vi(&b, "i"));
            let ap = self.pp(&a, false);
            let bp = self.pp(&b, false);
            pools.sort_by_key(|p| hh!(self.seed, "lp", day, p));
            for pool in pools {
                let ra = if pool == "rival" { None } else { rel.as_ref().map(|r| r.0.as_str()) };
                if let Some(i) = self.pick2(&pool, &ap, &bp, ra, &[], &pool) {
                    let s = self.sym_base();
                    let relmap: Option<Rel> = rel.as_ref().map(|r| vec![("A", Some(r.0.clone())), ("B", Some(r.1.clone()))]);
                    self.emit(&i, &[("A", Some(&ap)), ("B", Some(&bp))], &s, "calm", None, relmap.as_ref());
                    return;
                }
            }
        }
    }

    fn mark_doom(&mut self) {
        if self.st.get("ch").map_or(true, |c| !c.is_object()) {
            self.st["ch"] = json!({});
        }
        if self.st["ch"].get("doom").map_or(true, |d| !d.is_object()) {
            self.st["ch"]["doom"] = json!({});
        }
        {
            let doom = self.st["ch"]["doom"].as_object_mut().unwrap();
            let ks: Vec<String> = doom.iter().filter(|(_, v)| matches!(v.as_str(), Some("lost" | "walkout"))).map(|(k, _)| k.clone()).collect();
            for k in ks {
                doom.shift_remove(&k);
            }
        }
        if (pct(hh!(self.seed, "doom", self.day)) as i64) >= cn("DOOM_P") {
            return;
        }
        let cand: Vec<Value> = self.people().into_iter().filter(|p| stage_v(p) == "adult" && p.get("s").and_then(|s| s.as_str()) == Some("h") && !bonds_of(&self.lo, vi(p, "i")).is_empty()).collect();
        let Some(p) = cand.iter().min_by_key(|q| hh!(self.seed, "doomp", self.day, vi(q, "i"))) else { return };
        let morale = self.st.get("morale").and_then(|m| m.as_f64()).unwrap_or(50.0);
        let v = if morale <= 30.0 && pct(hh!(self.seed, "walk", self.day)) < 40 { "walkout" } else { "lost" };
        let key = vi(p, "i").to_string();
        self.st["ch"]["doom"][&key] = json!(v);
    }
}

fn vi_at(v: &Value, i: usize) -> i64 {
    v.get(i).map(int_of).unwrap_or(0)
}

fn strv_opt(v: Option<&Value>) -> Value {
    v.cloned().unwrap_or(Value::Null)
}

fn fk(st: &Value) -> &'static str {
    if st.get("fac").map(int_of) == Some(cl::SERAPHITES) {
        "S"
    } else {
        "W"
    }
}

// ------------------------------------------------------------------ the entry points
// py: clan_lore.py:485 on_new_run
/// Day 0: personas, bonds and the first page. Returns the feed rows (they replace clan_story's founding row).
pub fn on_new_run(_c: &Connection, _tid: &str, st: &mut Value) -> Vec<Value> {
    let mut d = Day::new(st, &json!({"day": 0}), &json!({}));
    d.ensure_bonds(0);
    let ppl = d.people();
    let mut pair: Option<(Value, Value)> = None;
    'outer: for p in &ppl {
        for q in bonds_of(&d.lo, vi(p, "i")) {
            if let Some(qq) = d.by_id(q) {
                if stage_v(p) != "kid" {
                    pair = Some((p.clone(), qq));
                    break 'outer;
                }
            }
        }
    }
    let (a, b) = match pair {
        Some((a, b)) => (Some(a), Some(b)),
        None => (ppl.get(0).cloned(), ppl.get(1).cloned()),
    };
    if let Some(a) = a {
        let c = ppl.iter().find(|p| vi(p, "i") != vi(&a, "i") && b.as_ref().map_or(true, |b| vi(b, "i") != vi(p, "i"))).cloned();
        let br = b.as_ref().and_then(|b| bond(&d.lo, vi(&a, "i"), vi(b, "i")));
        let ra = br.as_ref().map(|r| r.0.clone());
        let ap = d.pp(&a, false);
        let bp = b.as_ref().map(|b| d.pp(b, false));
        let cp = c.as_ref().map(|c| d.pp(c, false));
        if let Some(i) = d.pick("pro.open", Some(&ap), bp.as_ref(), cp.as_ref(), None, ra.as_deref(), &[], "") {
            let rel: Option<Rel> = if b.is_some() { Some(vec![("A", ra.clone()), ("B", br.as_ref().map(|r| r.1.clone()))]) } else { None };
            let s = d.sym_base();
            d.emit(&i, &[("A", Some(&ap)), ("B", bp.as_ref()), ("C", cp.as_ref())], &s, "hopeful", None, rel.as_ref());
        }
    }
    let today = json!({"d": 0, "told": [], "rows": d.today.clone()});
    d.lo["today"] = today;
    let rows = std::mem::take(&mut d.rows);
    d.finish();
    rows
}

// py: clan_lore.py:510 on_day
/// The lore rows of the clan day, and the diary rows they replace. Returns (kept diary rows, lore rows).
pub fn on_day(_c: &Connection, _tid: &str, st: &mut Value, newc: &Value, r: &Value, msgs: &[Value]) -> (Vec<Value>, Vec<Value>) {
    let mut d = Day::new(st, newc, r);
    let day = d.day;
    d.ensure_bonds(day);
    if let Some(map) = d.map.clone() {
        let mut ml: Vec<Value> = d.lo["mlog"].as_array().cloned().unwrap_or_default();
        ml.push(json!([day, map]));
        let from = ml.len().saturating_sub(12);
        d.lo["mlog"] = Value::Array(ml[from..].to_vec());
    }
    let hs_prev = d.lo.get("hs").map(int_of).unwrap_or(0);
    let short = match (r.get("supplies").and_then(|v| v.as_i64()), r.get("needed").and_then(|v| v.as_i64())) {
        (Some(sup), Some(need)) => sup < need,
        _ => false,
    };
    d.lo["hs"] = json!(if short { hs_prev + 1 } else { 0 });
    let mut told: Vec<String> = Vec::new();
    let mut died: Vec<Value> = d.st["dead"].as_array().map(|a| a.iter().filter(|x| x.get("d").map(int_of) == Some(day) && x.get("d").is_some()).cloned().collect()).unwrap_or_default();
    died.sort_by_key(|x| (if d.bound(vi(x, "i")).is_some() { 0 } else { 1 }, hh!(d.seed, "dorder", vs(x, "n"))));
    for x in died.iter().take(cn("MAX_DEATH_ROWS") as usize) {
        if d.tell_death(x) {
            told.push(vs(x, "n"));
        }
    }
    let nth = d.advance_threads();
    d.week_beat();
    d.short_row(hs_prev);
    d.joins();
    d.raid_row();
    if nth < cn("MAX_THREAD_ROWS") && told.is_empty() {
        d.life_row();
    }
    d.mark_doom();
    let mut told_sorted = told.clone();
    told_sorted.sort();
    told_sorted.dedup();
    let today = json!({"d": day, "told": told_sorted, "rows": d.today.clone()});
    d.lo["today"] = today;
    let toldset: HashSet<String> = told.into_iter().collect();
    let untold: HashSet<String> = died.iter().map(|x| vs(x, "n")).filter(|n| !toldset.contains(n)).collect();
    let mut keep = Vec::new();
    for m in msgs {
        let k = m.get("kind").filter(|k| truthy(k)).map(pystr).unwrap_or_default();
        if k == "death_attack_many" && !untold.is_empty() {
            keep.push(m.clone()); // a massacre: the diary's count of the dead stays, the lore told the first of them
            continue;
        }
        let names: Vec<String> = m.get("names").and_then(|n| n.as_array()).map(|a| a.iter().map(pystr).collect()).unwrap_or_default();
        if k.starts_with("death_") && names.iter().any(|n| toldset.contains(n)) {
            continue; // the lore tells this death
        }
        if matches!(k.as_str(), "grief" | "grief_mercy" | "guilt" | "hope_after") {
            continue; // the lore's grief threads replace the generic mourning lines
        }
        if k == "founding" {
            continue;
        }
        keep.push(m.clone());
    }
    let rows = std::mem::take(&mut d.rows);
    d.finish();
    (keep, rows)
}

// py: clan_lore.py:1021 render_msg
/// English only for now: the stored text is the English render; None = keep it.
pub fn render_msg(_lid: &str, _params: &Value, _lang: &str) -> Option<String> {
    None
}

// py: clan_lore.py:1026 reset
pub fn reset(_c: &Connection, _tid: &str) {}
