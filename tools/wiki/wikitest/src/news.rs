// test shim for tools/web-rs/src/news.rs: Fail and pretty only
use serde_json::ser::{PrettyFormatter, Serializer};
use std::io;
#[derive(Debug)]
pub enum Fail { Invalid(String), Io(&'static str), Corrupt }
pub fn pretty(v: &impl serde::Serialize) -> io::Result<Vec<u8>> {
    let mut buf = Vec::new();
    let mut ser = Serializer::with_formatter(&mut buf, PrettyFormatter::with_indent(b"  "));
    v.serialize(&mut ser).map_err(io::Error::other)?;
    buf.push(b'\n');
    Ok(buf)
}
