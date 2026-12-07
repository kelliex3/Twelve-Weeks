//! SERVERS tab: health and restarts of the game host's services.
//!
//! All the work is done by tools/admin_site/t2r_svc.py (systemd, /proc, the logs). This side only runs it with fixed
//! arguments: actions and service names are checked here and again by the script.

use serde_json::{json, Value};
use std::path::{Path, PathBuf};
use std::process::Command;

pub const ACTIONS: [&str; 5] = ["fix", "restart", "restart-all", "snapshot", "checkpoint"];

/// The script: T2R_SVC_SCRIPT, else t2r_svc.py next to the static folder (tools/admin_site/t2r_svc.py).
pub fn script(static_dir: &Path) -> PathBuf {
    match std::env::var("T2R_SVC_SCRIPT") {
        Ok(p) if !p.is_empty() => PathBuf::from(p),
        _ => static_dir.parent().unwrap_or(Path::new(".")).join("t2r_svc.py"),
    }
}

fn name_ok(s: &str, max: usize) -> bool {
    s.len() <= max && s.bytes().all(|c| c.is_ascii_lowercase() || c.is_ascii_digit() || c == b'-' || c == b'@')
}

/// Who asked, as the script logs it: letters, digits and a few separators only.
fn who_clean(s: &str) -> String {
    let w: String = s.chars().filter(|c| c.is_alphanumeric() || " .:@()-_".contains(*c)).take(60).collect();
    if w.trim().is_empty() {
        "?".into()
    } else {
        w
    }
}

fn run(script: &Path, args: &[&str]) -> Value {
    // (timeout: a hung systemctl or /proc read must not hold a request thread forever; the jobs themselves run detached)
    let out = Command::new("timeout").arg("25").arg("python3").arg(script).args(args).output();
    match out {
        Ok(o) => match serde_json::from_slice::<Value>(&o.stdout) {
            Ok(v) => v,
            Err(_) => {
                let err = String::from_utf8_lossy(&o.stderr);
                let tail: String = err.chars().rev().take(300).collect::<Vec<_>>().into_iter().rev().collect();
                json!({"ok": false, "error": if tail.trim().is_empty() { format!("server tool gave no answer (exit {:?})", o.status.code()) } else { tail }})
            }
        },
        Err(e) => json!({"ok": false, "error": format!("cannot run the server tool: {}", e)}),
    }
}

pub fn status(script: &Path, test: bool) -> Value {
    run(script, &["status", "--env", if test { "test" } else { "live" }])
}

pub fn job(script: &Path, id: &str) -> Value {
    if id.is_empty() || !name_ok(id, 40) {
        return json!({"ok": false, "error": "bad job id"});
    }
    run(script, &["job", id])
}

pub fn actions(script: &Path) -> Value {
    run(script, &["actions"])
}

pub fn start(script: &Path, test: bool, action: &str, svc: &str, who: &str) -> Value {
    if !ACTIONS.contains(&action) {
        return json!({"ok": false, "error": "unknown action"});
    }
    if !name_ok(svc, 24) || (action == "restart" && svc.is_empty()) {
        return json!({"ok": false, "error": "unknown service"});
    }
    let who = who_clean(who);
    let env = if test { "test" } else { "live" };
    let mut args = vec!["start", action];
    if action == "restart" {
        args.push(svc);
    }
    args.extend_from_slice(&["--env", env, "--who", &who]);
    run(script, &args)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn names() {
        assert!(name_ok("mdtun@nyc", 24));
        assert!(name_ok("1206-013844-restart", 40));
        assert!(!name_ok("daemon;rm", 24));
        assert!(!name_ok("../x", 24));
        assert!(!name_ok("Daemon", 24));
    }

    #[test]
    fn refuses() {
        let s = Path::new("/nonexistent/t2r_svc.py");
        assert_eq!(start(s, false, "rm", "", "x")["error"], "unknown action");
        assert_eq!(start(s, false, "restart", "", "x")["error"], "unknown service");
        assert_eq!(start(s, false, "restart", "a b", "x")["error"], "unknown service");
        assert_eq!(job(s, "../../etc")["error"], "bad job id");
        assert_eq!(who_clean("<b>x</b>; ls"), "bxb ls");
    }
}
