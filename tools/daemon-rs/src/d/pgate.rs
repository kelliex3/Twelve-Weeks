//! 12-06 one party gate for every placement path (user: the 204 daemon must fully control matchmaking).
//!
//! A new match (simple lobby launch, the old formation path, requeue lobbies, dedicated or player-hosted), a join in progress, a party
//! member following its party into a running match and a RECONNECT into the own seat all call `MMState::party_gate` while MM.lock is held,
//! right before the seat is booked. Either the whole party goes in, every member with its own search running and a live session link for
//! the match start, or nobody of that party does.
//!
//! What players hit before (12-05 / 12-06): the leader loaded and the mates sat in the menu (their games had left the search page, or had no
//! session link for the start), a mate was seated alone by a second join pass while the first was still seating its party, a mate that
//! was not searching on its own end was counted as searching.
//!
//! T2R_PARTY_GATE=0 turns the gate off (old rules). T2R_GATE_OWN_S (default 20) = how recent a member's own search poll must be.
use super::*;
use crate::clock;
use parking_lot::Mutex;
use std::collections::{HashMap, HashSet};
use std::sync::LazyLock;

pub static PARTY_GATE: LazyLock<bool> = LazyLock::new(|| crate::env_is1("T2R_PARTY_GATE", true));
pub static GATE_OWN_S: LazyLock<f64> = LazyLock::new(|| crate::env_parse("T2R_GATE_OWN_S", 20.0));
/// seconds a party the gate refused stays out of the lobby it was refused from (strangers in that lobby can start meanwhile)
pub const GATE_APART_S: f64 = 20.0;
/// seconds a lobby waits for a party member off its search page before that party leaves the lobby (the strangers may start then)
pub const GATE_AWAY_S: f64 = 10.0;

/// the placement path asking
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Place {
    /// a new match (lobby launch, old formation path)
    Form,
    /// join in progress of a searcher (or a whole party)
    Jip,
    /// a party member into the running match its party plays
    Follow,
    /// RECONNECT into its own seat
    Rejoin,
}

impl Place {
    pub fn name(self) -> &'static str {
        match self {
            Place::Form => "new match",
            Place::Jip => "join in progress",
            Place::Follow => "party follow",
            Place::Rejoin => "reconnect",
        }
    }
}

/// (selftest) the in-process selftests have no game sockets: Some(set) = every token has a live link but the ones in the set. None = the
/// real SESSIONS table.
pub static TEST_LINKS_DOWN: LazyLock<Mutex<Option<HashSet<String>>>> = LazyLock::new(|| Mutex::new(None));

/// a live session link: the conn the match start (0x04) goes out on
pub fn link_up(t: &str) -> bool {
    if let Some(s) = TEST_LINKS_DOWN.lock().as_ref() {
        return !s.contains(t);
    }
    SESSIONS.conn(t).is_some()
}

/// gate refusals: (token, text) -> last log time (one line per 30 s and reason)
static GATE_LOG: LazyLock<Mutex<HashMap<(String, String), f64>>> = LazyLock::new(|| Mutex::new(HashMap::new()));
/// counters for the status page / tests: refusals per path
pub static GATE_REFUSED: LazyLock<Mutex<HashMap<&'static str, u64>>> = LazyLock::new(|| Mutex::new(HashMap::new()));

pub fn gate_log(how: Place, unit: &[String], why: &str) {
    *GATE_REFUSED.lock().entry(how.name()).or_insert(0) += 1;
    let now = clock::now();
    let key: String = why.chars().filter(|c| !c.is_ascii_digit()).collect();
    let k = (unit.first().cloned().unwrap_or_default(), format!("{:?} {}", how, key));
    let mut g = GATE_LOG.lock();
    if g.len() > 2000 {
        g.clear();
    }
    if now - g.get(&k).copied().unwrap_or(0.0) >= 30.0 {
        g.insert(k, now);
        drop(g);
        dlog!("PARTY-GATE:", how.name(), "refused for party", tags(unit), "-", why);
    }
}

impl MMState {
    /// how long (s) the longest-waiting member of `unit` has been unable to start (off its search page or no live link), counted from the
    /// first pass that saw it so; a member that can start again loses its mark (its own FIND MATCH clears it too, enqueue)
    pub fn gate_away_for(&mut self, unit: &[String], now: f64) -> f64 {
        let mut most: f64 = 0.0;
        for m in unit {
            let k = format!("~awayat {}", m);
            let own = self.own_seen.get(m).copied().unwrap_or(0.0);
            if link_up(m) && self.on_page.contains(m) && now - own <= *GATE_OWN_S {
                self.carry_log.remove(&k);
            } else {
                most = most.max(now - *self.carry_log.entry(k).or_insert(now));
            }
        }
        most
    }

    /// The one party gate. `placed`: the players this step seats (a new match: all of its players; a join: the joiner and the mates joining
    /// with it). `mid`: the running match they go into (join / follow / reconnect), None for a new match. `online`: PRES_TOKENS.
    /// Ok = book it. Err((unit, why)) = do not seat anybody of `unit` (the party that failed) now.
    ///
    /// Rules, for every party with a member in `placed`:
    /// - every member being seated has a live session link and (but for a reconnect) searched in its OWN game within GATE_OWN_S and has not
    ///   left the search page since (a mate the leader's search carries is not enough);
    /// - a new match or a join: every other member is seated in the same step, or already plays `mid`. A mate offline, in another match or
    ///   not searching keeps the whole party out. (A follow or a reconnect seats one member into the match its party is in: the rest follow
    ///   on their own.)
    pub fn party_gate(&self, placed: &[String], mid: Option<&str>, how: Place, online: &HashSet<String>, now: f64) -> Result<(), (Vec<String>, String)> {
        if !*PARTY_GATE {
            return Ok(());
        }
        let in_mid = |m: &str| {
            mid.is_some_and(|mid| self.matches.get(mid).is_some_and(|pl| pl.iter().any(|x| x == m)) && !self.departed.get(mid).is_some_and(|d| d.contains(m)) && !self.ended.contains(mid))
        };
        let mut done: HashSet<String> = HashSet::new();
        for t in placed {
            if done.contains(t) {
                continue;
            }
            let mem = PARTIES.members(t);
            if mem.len() < 2 {
                continue;
            }
            for m in &mem {
                done.insert(m.clone());
            }
            for m in &mem {
                if placed.contains(m) {
                    if !link_up(m) {
                        return Err((mem.clone(), format!("{} has no live session link (its game would never get the match start)", tag(m))));
                    }
                    if how != Place::Rejoin {
                        let own = self.own_seen.get(m).copied().unwrap_or(0.0);
                        if !self.on_page.contains(m) || now - own > *GATE_OWN_S {
                            return Err((mem.clone(), format!("{} is not searching in its own game", tag(m))));
                        }
                    }
                    continue;
                }
                if in_mid(m) || matches!(how, Place::Follow | Place::Rejoin) {
                    continue;
                }
                let why = if !online.contains(m) {
                    "is offline (the party waits for it, or until it drops out of the party)"
                } else if self.in_match_locked(m) {
                    "is still in another match"
                } else if self.queue.contains_key(m) {
                    "searches but is not seated in this step"
                } else {
                    "is not searching"
                };
                return Err((mem.clone(), format!("party mate {} {}", tag(m), why)));
            }
        }
        Ok(())
    }
}
