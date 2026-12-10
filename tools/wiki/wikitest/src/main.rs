// wikitest <wiki.json> admin | apply admin <body.json>: runs the real tools/web-rs/src/wiki.rs on a local file
mod news;
mod util;
#[path = "../../../web-rs/src/wiki.rs"]
mod wiki;
use serde_json::{json, Value};
fn main() {
    let a: Vec<String> = std::env::args().collect();
    let w = wiki::Wiki::new(std::path::PathBuf::from(&a[1]));
    let out = match a[2].as_str() {
        "admin" => w.admin().unwrap_or_else(|e| json!({"status": 500, "error": format!("{:?}", e)})),
        "apply" => {
            let b: Value = serde_json::from_slice(&std::fs::read(&a[4]).unwrap()).unwrap();
            match w.apply(b.as_object().unwrap(), &wiki::Role::Admin) {
                Ok(line) => json!({"status": 200, "line": line}),
                Err(e) => json!({"status": 400, "error": format!("{:?}", e)}),
            }
        }
        _ => json!({"error": "usage"}),
    };
    println!("{}", out);
}
