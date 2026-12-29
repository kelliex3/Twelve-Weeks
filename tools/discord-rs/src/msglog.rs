//! Deleted-message log for moderators. Every member message is remembered for a few days; attached files are saved within a
//! disk limit. When a message is deleted, a note with its files goes to a staff-only channel and the saved copy is removed.
//! Discord keeps nothing for bots, so only messages sent while the bot was running can be shown.
use crate::bot::Bot;
use crate::config::MsgLogCfg;
use crate::log;
use crate::model::{id, opt_id, User};
use crate::bot::AVATAR_UA;
use hyper::Method;
use crate::net::{Body, File};
use crate::util::{civil, now_secs, parse_id, truncate_chars};
use serde::{Deserialize, Serialize};
use serde_json::{json, Value};
use std::collections::{HashMap, HashSet};
use std::io::Write;
use std::path::{Path, PathBuf};
use std::sync::{Arc, MutexGuard, PoisonError};
use std::time::Duration;
use tokio::sync::Semaphore;

const VIEW: u64 = 1 << 10;
const SEND: u64 = 1 << 11;
const HISTORY: u64 = 1 << 16;
/// Discord's upload limit for a bot on a server without boosts
const MAX_UPLOAD: u64 = 10 * 1024 * 1024;
static DOWNLOADS: Semaphore = Semaphore::const_new(2);
const MAX_RECORDS: usize = 300_000;
const NOTE_MAX: usize = 1990;

#[derive(Serialize, Deserialize, Clone, Debug, PartialEq)]
pub struct Rec {
    pub id: u64,
    pub ch: u64,
    pub author: u64,
    pub name: String,
    pub at: i64,
    pub text: String,
    #[serde(default)]
    pub files: Vec<String>,
    /// texts this message had before it was edited, oldest first
    #[serde(default)]
    pub before: Vec<String>,
}

#[derive(Deserialize)]
pub struct Msg {
    #[serde(deserialize_with = "id")]
    pub id: u64,
    #[serde(deserialize_with = "id")]
    pub channel_id: u64,
    #[serde(default, deserialize_with = "opt_id")]
    pub guild_id: Option<u64>,
    #[serde(default)]
    pub author: Option<User>,
    #[serde(default)]
    pub content: Option<String>,
    #[serde(default)]
    pub attachments: Vec<Value>,
    #[serde(default)]
    pub sticker_items: Vec<Value>,
    #[serde(default)]
    pub webhook_id: Option<String>,
    /// a forwarded message carries its text and files here
    #[serde(default)]
    pub message_snapshots: Vec<Value>,
}

#[derive(Deserialize)]
pub struct Deleted {
    #[serde(default, deserialize_with = "opt_id")]
    pub id: Option<u64>,
    #[serde(default)]
    pub ids: Vec<String>,
    #[serde(deserialize_with = "id")]
    pub channel_id: u64,
    #[serde(default, deserialize_with = "opt_id")]
    pub guild_id: Option<u64>,
}

fn day(secs: i64) -> String {
    let (y, mo, d, ..) = civil(secs);
    format!("{y:04}-{mo:02}-{d:02}")
}

#[derive(Default)]
pub struct Store {
    dir: PathBuf,
    days: i64,
    map: HashMap<u64, Rec>,
    pruned: String,
    /// audit-log "message delete" entry id -> how many deletions it had when last seen
    audit: HashMap<u64, u64>,
    /// messages whose attachments are still downloading
    saving: HashSet<u64>,
}

impl Store {
    pub fn open(dir: &Path, days: i64, now: i64) -> Store {
        let mut s = Store { dir: dir.to_path_buf(), days: days.max(1), ..Store::default() };
        if let Err(e) = std::fs::create_dir_all(dir) {
            log!("message log: {}: {e}", dir.display());
        }
        #[cfg(unix)]
        {
            use std::os::unix::fs::PermissionsExt;
            let _ = std::fs::set_permissions(dir, std::fs::Permissions::from_mode(0o700));
        }
        s.prune(now);
        let mut files: Vec<PathBuf> = std::fs::read_dir(dir).map(|r| r.flatten().map(|e| e.path()).collect()).unwrap_or_default();
        files.sort();
        for f in files.into_iter().filter(|f| f.extension().is_some_and(|x| x == "jsonl")) {
            let Ok(data) = std::fs::read_to_string(&f) else { continue };
            for rec in data.lines().filter_map(|l| serde_json::from_str::<Rec>(l).ok()) {
                s.map.insert(rec.id, rec);
            }
        }
        s
    }

    /// drop day files and records older than the retention (checked once a day)
    fn prune(&mut self, now: i64) {
        let today = day(now);
        if self.pruned == today {
            return;
        }
        self.pruned = today;
        let cut = now - self.days * 86400;
        let oldest = day(cut);
        if let Ok(rd) = std::fs::read_dir(&self.dir) {
            for p in rd.flatten().map(|e| e.path()) {
                if p.extension().is_some_and(|x| x == "jsonl") && p.file_stem().and_then(|n| n.to_str()).is_some_and(|n| n < oldest.as_str()) {
                    let _ = std::fs::remove_file(p);
                }
            }
        }
        self.map.retain(|_, r| r.at >= cut);
    }

    pub fn put(&mut self, rec: Rec, now: i64) {
        self.prune(now);
        let file = self.dir.join(format!("{}.jsonl", day(now)));
        let line = serde_json::to_string(&rec).unwrap_or_default();
        let written = std::fs::OpenOptions::new().create(true).append(true).open(&file).and_then(|mut f| writeln!(f, "{line}"));
        if let Err(e) = written {
            log!("message log: {}: {e}", file.display());
        }
        if self.map.len() >= MAX_RECORDS {
            let cut = now - self.days * 43200;
            self.map.retain(|_, r| r.at >= cut);
        }
        self.map.insert(rec.id, rec);
    }

    pub fn get(&self, id: u64) -> Option<Rec> {
        self.map.get(&id).cloned()
    }

    pub fn len(&self) -> usize {
        self.map.len()
    }
}

/// a file name that is safe on disk and in the upload
fn safe_name(name: &str) -> String {
    let clean: String = name.chars().map(|c| if c.is_ascii_alphanumeric() || matches!(c, '.' | '_' | '-') { c } else { '_' }).collect();
    let skip = clean.chars().count().saturating_sub(60);
    clean.chars().skip(skip).collect::<String>().trim_start_matches('.').to_string()
}

const AUDIO: [&str; 5] = ["mp3", "ogg", "wav", "m4a", "flac"];
const KNOWN: [&str; 15] = ["png", "jpg", "jpeg", "gif", "webp", "mp4", "mov", "webm", "heic", "avif", "bmp", "pdf", "txt", "zip", "json"];

/// the file type, told by the first bytes
fn sniff(d: &[u8]) -> Option<&'static str> {
    let at = |i: usize, sig: &[u8]| d.get(i..i + sig.len()) == Some(sig);
    Some(match () {
        () if at(0, &[0x89, b'P', b'N', b'G']) => "png",
        () if at(0, &[0xFF, 0xD8, 0xFF]) => "jpg",
        () if at(0, b"GIF8") => "gif",
        () if at(0, b"RIFF") && at(8, b"WEBP") => "webp",
        () if at(0, b"RIFF") && at(8, b"WAVE") => "wav",
        () if at(4, b"ftypqt") => "mov",
        () if at(4, b"ftypM4A") => "m4a",
        () if at(4, b"ftypavif") => "avif",
        () if at(4, b"ftyphei") || at(4, b"ftypmif1") => "heic",
        () if at(4, b"ftyp") => "mp4",
        () if at(0, &[0x1A, 0x45, 0xDF, 0xA3]) => "webm",
        () if at(0, b"OggS") => "ogg",
        () if at(0, b"ID3") || at(0, &[0xFF, 0xFB]) || at(0, &[0xFF, 0xF3]) => "mp3",
        () if at(0, b"fLaC") => "flac",
        () if at(0, b"%PDF") => "pdf",
        () => return None,
    })
}

fn extension(name: &str) -> String {
    name.rsplit_once('.').map(|(_, e)| e.to_ascii_lowercase()).unwrap_or_default()
}

/// the name to upload a saved file under; audio is never blurred (there is nothing to see)
fn upload_name(name: &str, data: &[u8], spoiler: bool) -> String {
    let have = extension(name);
    let name = match sniff(data) {
        Some(e) if !KNOWN.contains(&have.as_str()) && !AUDIO.contains(&have.as_str()) => format!("{name}.{e}"),
        _ => name.to_string(),
    };
    if spoiler && !AUDIO.contains(&extension(&name).as_str()) {
        format!("SPOILER_{name}")
    } else {
        name
    }
}

/// drop saved files older than `cutoff` (unix seconds), then the oldest until the folder fits in `cap` bytes
fn trim_media(root: &Path, cutoff: i64, cap: u64) {
    let Ok(rd) = std::fs::read_dir(root) else { return };
    let mut dirs: Vec<(u64, PathBuf, u64)> = rd
        .flatten()
        .filter_map(|e| {
            let msg: u64 = e.file_name().to_str()?.parse().ok()?;
            let size = std::fs::read_dir(e.path()).ok()?.flatten().filter_map(|f| f.metadata().ok()).map(|m| m.len()).sum();
            Some((msg, e.path(), size))
        })
        .collect();
    dirs.sort_by_key(|d| d.0);
    let mut total: u64 = dirs.iter().map(|d| d.2).sum();
    for (msg, path, size) in dirs {
        let sent = (((msg >> 22) + 1_420_070_400_000) / 1000) as i64;
        if sent < cutoff || total > cap {
            let _ = std::fs::remove_dir_all(path);
            total -= size;
        }
    }
}

/// the files saved for a message, in the order they were attached
fn saved(root: &Path, msg: u64) -> Vec<(String, PathBuf, u64)> {
    let mut out: Vec<(String, PathBuf, u64)> = std::fs::read_dir(root.join(msg.to_string()))
        .map(|rd| rd.flatten().filter_map(|f| Some((f.file_name().into_string().ok()?, f.path(), f.metadata().ok()?.len()))).collect())
        .unwrap_or_default();
    out.retain(|f| !f.0.ends_with(".part"));
    out.sort();
    out
}

/// split files into uploads that each fit Discord's limits (10 files, MAX_UPLOAD bytes)
fn batches(sizes: &[u64]) -> Vec<Vec<usize>> {
    let mut out: Vec<Vec<usize>> = Vec::new();
    let mut used = 0;
    for (i, &n) in sizes.iter().enumerate() {
        match out.last_mut() {
            Some(last) if last.len() < 10 && used + n <= MAX_UPLOAD => last.push(i),
            _ => {
                out.push(vec![i]);
                used = 0;
            }
        }
        used += n;
    }
    out
}

/// wrap links in spoiler bars so their preview stays blurred until clicked
fn spoil_links(text: &str) -> String {
    text.split_inclusive(char::is_whitespace)
        .map(|word| {
            let bare = word.trim_end_matches(char::is_whitespace);
            if bare.starts_with("http://") || bare.starts_with("https://") {
                format!("||{bare}||{}", &word[bare.len()..])
            } else {
                word.to_string()
            }
        })
        .collect()
}

/// the attachments of a message, including the ones inside a forward
fn attachments(m: &Msg) -> Vec<&Value> {
    let forwarded = m.message_snapshots.iter().filter_map(|s| s.get("message")?.get("attachments")?.as_array()).flatten();
    m.attachments.iter().chain(forwarded).collect()
}

async fn save_files(bot: Arc<Bot>, msg: u64, list: Vec<(String, String, u64)>) {
    let Some(cfg) = bot.cfg.msg_log.as_ref() else { return };
    let root = bot.dir.join("msglog").join("media");
    let dir = root.join(msg.to_string());
    for (i, (name, url, size)) in list.into_iter().enumerate().take(10) {
        if size > MAX_UPLOAD {
            continue; // too big to post again
        }
        let Ok(_slot) = DOWNLOADS.acquire().await else { break };
        match bot.rest.fetch(Method::GET, &url, AVATAR_UA, MAX_UPLOAD as usize).await {
            Ok((200, data)) => {
                let file = dir.join(format!("{i}_{}", safe_name(&name)));
                let part = dir.join(format!("{i}.part"));
                let written = std::fs::create_dir_all(&dir).and_then(|()| std::fs::write(&part, data)).and_then(|()| std::fs::rename(&part, &file));
                if let Err(e) = written {
                    log!("message log: could not save a file: {e}");
                }
            }
            Ok((status, _)) => log!("message log: file download: HTTP {status}"),
            Err(_) => log!("message log: file download failed"),
        }
    }
    let cutoff = now_secs() as i64 - cfg.days * 86400;
    trim_media(&root, cutoff, cfg.media_mb * 1024 * 1024);
    store(&bot).saving.remove(&msg);
}

fn describe(a: &Value) -> String {
    let name = a.get("filename").and_then(Value::as_str).unwrap_or("file");
    let kind = a.get("content_type").and_then(Value::as_str).map(|k| format!("{k}, ")).unwrap_or_default();
    let kb = a.get("size").and_then(Value::as_u64).unwrap_or(0).div_ceil(1024);
    format!("{name} ({kind}{kb} KB)")
}

fn quote(text: &str, max: usize) -> String {
    if text.is_empty() {
        return "> *(no text)*".into();
    }
    let mut short = truncate_chars(text, max);
    if short.chars().count() < text.chars().count() {
        short.push('…');
    }
    short.lines().map(|l| format!("> {l}")).collect::<Vec<_>>().join("\n")
}

/// the note for one deleted message
pub fn note(r: &Rec, by: Option<u64>, spoiler: bool) -> String {
    let who = match by {
        Some(m) => format!("<@{m}>"),
        None => "the author (Discord does not record self-deletes)".into(),
    };
    let show = |t: &str| if spoiler { spoil_links(t) } else { t.to_string() };
    let mut out = format!("🗑️ **Deleted** in <#{}> · <@{}> `{}` · sent <t:{}:f>\nDeleted by {who}\n{}", r.ch, r.author, r.name, r.at, quote(&show(&r.text), 1200));
    if let Some(first) = r.before.first() {
        out.push_str(&format!("\nBefore editing:\n{}", quote(&show(first), 400)));
    }
    if !r.files.is_empty() {
        out.push_str(&format!("\nAttachments: {}", truncate_chars(&r.files.join(", "), 200)));
    }
    truncate_chars(&out, NOTE_MAX)
}

/// notes for a bulk delete (a ban or kick with history removal), split to fit Discord's message size
pub fn bulk_notes(ch: u64, total: usize, recs: &[Rec]) -> Vec<String> {
    let mut out = vec![format!("🗑️ **{total} messages deleted at once** in <#{ch}> ({} on record)", recs.len())];
    for r in recs.iter().take(60) {
        let mut line = format!("<@{}> `{}` <t:{}:t>: {}", r.author, r.name, r.at, truncate_chars(&r.text.replace('\n', " "), 150));
        if !r.files.is_empty() {
            line.push_str(&format!(" [{} file(s)]", r.files.len()));
        }
        match out.last_mut() {
            Some(last) if last.chars().count() + line.chars().count() < NOTE_MAX => {
                last.push('\n');
                last.push_str(&line);
            }
            _ => out.push(line),
        }
    }
    out
}

fn store(bot: &Bot) -> MutexGuard<'_, Store> {
    bot.msglog.lock().unwrap_or_else(PoisonError::into_inner)
}

/// the log channel, only if @everyone cannot see it
fn log_channel(bot: &Bot, cfg: &MsgLogCfg) -> Option<u64> {
    let c = bot.cache();
    let ch = c.text_named(&cfg.channel)?;
    ch.overwrites.iter().any(|o| o.id == c.guild && o.deny & VIEW != 0).then_some(ch.id)
}

fn skipped(bot: &Bot, cfg: &MsgLogCfg, channel: u64) -> bool {
    bot.cache().chans.get(&channel).is_some_and(|c| c.name == cfg.channel || cfg.skip.iter().any(|s| s == &c.name))
}

async fn send(bot: &Bot, cfg: &MsgLogCfg, text: &str) -> bool {
    send_files(bot, cfg, text, &[]).await
}

async fn send_files(bot: &Bot, cfg: &MsgLogCfg, text: &str, files: &[File]) -> bool {
    let Some(ch) = log_channel(bot, cfg) else {
        log!("message log: no private #{} channel, note dropped", cfg.channel);
        return false;
    };
    let mut body = json!({"content": text, "allowed_mentions": {"parse": []}});
    if !files.is_empty() {
        body["attachments"] = files.iter().enumerate().map(|(i, f)| json!({"id": i, "filename": f.name})).collect();
    }
    let payload = if files.is_empty() { Body::Json(&body) } else { Body::Multipart(&body, files) };
    let sent = bot.rest.call(Method::POST, &format!("/channels/{ch}/messages"), payload, None, true).await;
    if let Err(e) = &sent {
        log!("message log: {e}");
    }
    sent.is_ok()
}

/// post `text` with the saved files of `msgs`; the saved copies are removed once they are in the channel
async fn post_with_files(bot: &Bot, cfg: &MsgLogCfg, text: &str, msgs: &[u64]) {
    for _ in 0..30 {
        if !msgs.iter().any(|m| store(bot).saving.contains(m)) {
            break;
        }
        tokio::time::sleep(Duration::from_secs(1)).await;
    }
    let root = bot.dir.join("msglog").join("media");
    let mut found: Vec<(String, PathBuf, u64)> = msgs.iter().flat_map(|&m| saved(&root, m)).collect();
    found.truncate(20);
    if found.is_empty() {
        send(bot, cfg, text).await;
        return;
    }
    let sizes: Vec<u64> = found.iter().map(|f| f.2).collect();
    let mut all_sent = true;
    for (n, batch) in batches(&sizes).into_iter().enumerate() {
        let files: Vec<File> = batch
            .iter()
            .filter_map(|&i| {
                let (name, path, _) = &found[i];
                let name = name.split_once('_').map_or(name.as_str(), |(_, rest)| rest);
                let data = std::fs::read(path).ok()?;
                Some(File { name: upload_name(name, &data, cfg.spoiler), data })
            })
            .collect();
        let text = if n == 0 { text } else { "(more files from the message above)" };
        if !send_files(bot, cfg, text, &files).await {
            all_sent = false;
            if n == 0 {
                send(bot, cfg, &truncate_chars(&format!("{text}\n*(the files could not be uploaded)*"), NOTE_MAX)).await;
            }
        }
    }
    if all_sent {
        for m in msgs {
            let _ = std::fs::remove_dir_all(root.join(m.to_string()));
        }
    }
}

/// create the staff-only channel if it is missing, and remember the audit log's current delete counts
pub async fn setup(bot: Arc<Bot>) {
    let Some(cfg) = bot.cfg.msg_log.as_ref() else { return };
    let guild = bot.cfg.guild_id;
    let (exists, me, staff, parent) = {
        let c = bot.cache();
        (
            c.text_named(&cfg.channel).is_some(),
            c.me,
            c.role_named("Moderator").map(|r| r.id),
            c.any_named("admin-chat").and_then(|ch| ch.parent),
        )
    };
    if !exists {
        let mut ows = vec![
            json!({"id": guild.to_string(), "type": 0, "deny": VIEW.to_string()}),
            json!({"id": me.to_string(), "type": 1, "allow": (VIEW | SEND | HISTORY).to_string()}),
        ];
        if let Some(role) = staff {
            ows.push(json!({"id": role.to_string(), "type": 0, "allow": (VIEW | HISTORY).to_string(), "deny": SEND.to_string()}));
        }
        let mut body = json!({"name": cfg.channel, "type": 0, "permission_overwrites": ows,
                              "topic": format!("Messages members deleted, kept for {} days. Staff only.", cfg.days)});
        if let Some(p) = parent {
            body["parent_id"] = json!(p.to_string());
        }
        match bot.rest.post(&format!("/guilds/{guild}/channels"), &body, Some("moderator message log")).await {
            Ok(_) => log!("message log: created #{}", cfg.channel),
            Err(e) => log!("message log: could not create #{}: {e}", cfg.channel),
        }
    }
    let _ = deleter(&bot, 0, 0).await;
    log!("message log: on, {} messages on record, kept {} days", store(&bot).len(), cfg.days);
}

/// who removed someone else's message, from the audit log; None = the author did (or nothing is recorded)
async fn deleter(bot: &Bot, author: u64, channel: u64) -> Option<u64> {
    let guild = bot.cfg.guild_id;
    let log = match bot.rest.get(&format!("/guilds/{guild}/audit-logs?action_type=72&limit=25")).await {
        Ok(v) => v,
        Err(e) => {
            log!("message log: audit log: {e}");
            return None;
        }
    };
    let mut found = None;
    let now = now_secs();
    let mut s = store(bot);
    for e in log.get("audit_log_entries").and_then(Value::as_array).into_iter().flatten() {
        let Some(entry) = e.get("id").and_then(parse_id) else { continue };
        let opt = e.get("options");
        let count = opt.and_then(|o| o.get("count")).and_then(parse_id).unwrap_or(1);
        let made = ((entry >> 22) + 1_420_070_400_000) as f64 / 1000.0;
        // Discord adds to an existing entry for repeat deletions, so a grown count is a new deletion
        let new = match s.audit.get(&entry) {
            Some(&seen) => count > seen,
            None => now - made < 30.0,
        };
        let same = e.get("target_id").and_then(parse_id) == Some(author) && opt.and_then(|o| o.get("channel_id")).and_then(parse_id) == Some(channel);
        if same {
            if new && found.is_none() {
                found = e.get("user_id").and_then(parse_id);
            }
            s.audit.insert(entry, count);
        } else if author == 0 || !s.audit.contains_key(&entry) {
            s.audit.insert(entry, count);
        }
    }
    found
}

fn record(m: &Msg) -> Option<Rec> {
    let author = m.author.as_ref().filter(|a| !a.bot)?;
    if m.webhook_id.is_some() {
        return None;
    }
    let mut files: Vec<String> = attachments(m).into_iter().map(describe).collect();
    files.extend(m.sticker_items.iter().filter_map(|s| s.get("name").and_then(Value::as_str)).map(|n| format!("sticker {n}")));
    let mut text = m.content.clone().unwrap_or_default();
    for s in m.message_snapshots.iter().filter_map(|s| s.get("message")?.get("content")?.as_str()) {
        text = format!("{text}\n[forwarded] {s}").trim_start().to_string();
    }
    for s in m.sticker_items.iter().filter_map(|s| s.get("id").and_then(Value::as_str)) {
        text = format!("{text}\nhttps://media.discordapp.net/stickers/{s}.png").trim_start().to_string();
    }
    let at = (((m.id >> 22) + 1_420_070_400_000) / 1000) as i64;
    Some(Rec { id: m.id, ch: m.channel_id, author: author.id, name: author.username.clone(), at, text, files, before: Vec::new() })
}

/// MESSAGE_CREATE and MESSAGE_UPDATE
pub fn on_message(bot: &Arc<Bot>, m: Msg, edit: bool) {
    let Some(cfg) = bot.cfg.msg_log.as_ref() else { return };
    if m.guild_id != Some(bot.cfg.guild_id) || skipped(bot, cfg, m.channel_id) {
        return;
    }
    let Some(mut rec) = record(&m) else { return };
    let now = now_secs() as i64;
    let old = {
        let mut s = store(bot);
        let old = s.get(rec.id);
        match &old {
            // embed or pin updates repeat the same text
            Some(o) if edit && o.text == rec.text && o.files == rec.files => return,
            Some(o) => {
                rec.before = o.before.clone();
                if o.text != rec.text && rec.before.len() < 5 {
                    rec.before.push(o.text.clone());
                }
            }
            None if edit => return,
            None => {}
        }
        s.put(rec.clone(), now);
        old
    };
    if !edit && cfg.media_mb > 0 {
        let list: Vec<(String, String, u64)> = attachments(&m)
            .into_iter()
            .filter_map(|a| {
                let name = a.get("filename").and_then(Value::as_str).unwrap_or("file").to_string();
                Some((name, a.get("url")?.as_str()?.to_string(), a.get("size").and_then(Value::as_u64).unwrap_or(0)))
            })
            .collect();
        if !list.is_empty() {
            store(bot).saving.insert(rec.id);
            tokio::spawn(save_files(bot.clone(), rec.id, list));
        }
    }
    if let Some(o) = old.filter(|o| cfg.edits && edit && o.text != rec.text) {
        let text = format!(
            "✏️ **Edited** in <#{}> · <@{}> `{}` · [jump](https://discord.com/channels/{}/{}/{})\nBefore:\n{}\nAfter:\n{}",
            rec.ch, rec.author, rec.name, bot.cfg.guild_id, rec.ch, rec.id, quote(&o.text, 700), quote(&rec.text, 700)
        );
        let bot = bot.clone();
        tokio::spawn(async move {
            if let Some(cfg) = bot.cfg.msg_log.as_ref() {
                let text = if cfg.spoiler { spoil_links(&text) } else { text };
                send(&bot, cfg, &truncate_chars(&text, NOTE_MAX)).await;
            }
        });
    }
}

/// MESSAGE_DELETE and MESSAGE_DELETE_BULK
pub async fn on_delete(bot: Arc<Bot>, d: Deleted) {
    let Some(cfg) = bot.cfg.msg_log.as_ref() else { return };
    if d.guild_id != Some(bot.cfg.guild_id) || skipped(&bot, cfg, d.channel_id) {
        return;
    }
    if let Some(one) = d.id {
        let Some(rec) = store(&bot).get(one) else { return };
        tokio::time::sleep(Duration::from_secs(3)).await; // the audit log entry lands after the event
        let by = deleter(&bot, rec.author, rec.ch).await;
        post_with_files(&bot, cfg, &note(&rec, by, cfg.spoiler), &[rec.id]).await;
    } else if !d.ids.is_empty() {
        let mut recs: Vec<Rec> = {
            let s = store(&bot);
            d.ids.iter().filter_map(|i| i.parse().ok()).filter_map(|i| s.get(i)).collect()
        };
        recs.sort_by_key(|r| r.id);
        for part in bulk_notes(d.channel_id, d.ids.len(), &recs) {
            let part = if cfg.spoiler { spoil_links(&part) } else { part };
            send(&bot, cfg, &truncate_chars(&part, NOTE_MAX)).await;
        }
        let with_files: Vec<u64> = recs.iter().filter(|r| !r.files.is_empty()).map(|r| r.id).collect();
        if !with_files.is_empty() {
            post_with_files(&bot, cfg, "Files from the deleted messages:", &with_files).await;
        }
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn rec(id: u64, text: &str, at: i64) -> Rec {
        Rec { id, ch: 7, author: 9, name: "seq".into(), at, text: text.into(), files: vec![], before: vec![] }
    }

    #[test]
    fn note_shows_text_files_and_who() {
        let mut r = rec(1, "line one\nline two @everyone", 1_800_000_000);
        r.files = vec!["a.png (image/png, 12 KB)".into()];
        r.before = vec!["first version".into()];
        let n = note(&r, None, true);
        for want in ["<#7>", "<@9>", "> line one\n> line two", "the author", "Before editing:\n> first version", "a.png"] {
            assert!(n.contains(want), "{want} missing in {n}");
        }
        assert!(note(&r, Some(5), true).contains("Deleted by <@5>"));
        assert!(note(&rec(2, &"x".repeat(5000), 0), None, true).chars().count() <= NOTE_MAX);
        assert!(note(&rec(3, "", 0), None, true).contains("(no text)"));
    }

    #[test]
    fn links_are_blurred_and_names_cleaned() {
        assert_eq!(spoil_links("see https://a.b/c.gif now\nhttp://d"), "see ||https://a.b/c.gif|| now\n||http://d||");
        assert_eq!(spoil_links("no links ||https://x|| here"), "no links ||https://x|| here");
        assert_eq!(safe_name("../../my photo (1).png"), "_.._my_photo__1_.png");
        assert!(safe_name(&"a".repeat(200)).len() <= 60);
    }

    #[test]
    fn missing_extensions_come_from_the_bytes() {
        let mp3 = b"ID3\x04\0\0\0\0\0#";
        let png = [0x89, b'P', b'N', b'G', 13, 10, 26, 10];
        assert_eq!(upload_name("OPTION_1", mp3, true), "OPTION_1.mp3");
        assert_eq!(upload_name("shot", &png, true), "SPOILER_shot.png");
        assert_eq!(upload_name("a.PNG", &png, false), "a.PNG");
        assert_eq!(upload_name("clip", b"\0\0\0 ftypisom....", false), "clip.mp4");
        assert_eq!(upload_name("take", b"\0\0\0 ftypqt  ....", true), "SPOILER_take.mov");
        assert_eq!(upload_name("notes.v2", b"plain words", true), "SPOILER_notes.v2");
        assert_eq!(upload_name("song.ogg", b"OggS", true), "song.ogg");
        assert_eq!(sniff(b""), None);
    }

    #[test]
    fn uploads_split_by_count_and_size() {
        assert_eq!(batches(&[1; 12]).iter().map(Vec::len).collect::<Vec<_>>(), vec![10, 2]);
        assert_eq!(batches(&[MAX_UPLOAD, 5, MAX_UPLOAD - 1]), vec![vec![0], vec![1], vec![2]]);
        assert!(batches(&[]).is_empty());
    }

    #[test]
    fn saved_files_expire_and_respect_the_cap() {
        let root = std::env::temp_dir().join(format!("tw_media_{}", std::process::id()));
        let _ = std::fs::remove_dir_all(&root);
        let id = |secs: u64| (secs * 1000 - 1_420_070_400_000) << 22;
        let (old, mid, new) = (id(1_800_000_000), id(1_800_500_000), id(1_801_000_000));
        for m in [old, mid, new] {
            std::fs::create_dir_all(root.join(m.to_string())).unwrap();
            std::fs::write(root.join(m.to_string()).join("0_a.png"), [0u8; 100]).unwrap();
        }
        trim_media(&root, 1_800_100_000, 1000);
        assert!(saved(&root, old).is_empty() && saved(&root, mid).len() == 1);
        trim_media(&root, 0, 150);
        assert!(saved(&root, mid).is_empty() && saved(&root, new).len() == 1);
        let _ = std::fs::remove_dir_all(&root);
    }

    #[test]
    fn bulk_splits_under_the_limit() {
        let recs: Vec<Rec> = (0..80).map(|i| rec(i, &"y".repeat(150), 0)).collect();
        let parts = bulk_notes(7, 100, &recs);
        assert!(parts.len() > 1 && parts.iter().all(|p| p.chars().count() <= NOTE_MAX));
        assert!(parts[0].contains("100 messages") && parts[0].contains("(80 on record)"));
    }

    #[test]
    fn store_survives_restart_and_expires() {
        let dir = std::env::temp_dir().join(format!("tw_msglog_{}", std::process::id()));
        let _ = std::fs::remove_dir_all(&dir);
        let now = 1_800_000_000;
        let mut s = Store::open(&dir, 7, now);
        s.put(rec(1, "old", now), now);
        s.put(rec(1, "edited", now), now);
        let s = Store::open(&dir, 7, now + 3600);
        assert_eq!(s.get(1).map(|r| r.text), Some("edited".into()));
        let s = Store::open(&dir, 7, now + 9 * 86400);
        assert_eq!(s.len(), 0);
        assert_eq!(std::fs::read_dir(&dir).unwrap().count(), 0);
        let _ = std::fs::remove_dir_all(&dir);
    }

    #[test]
    fn forwards_keep_text_and_files() {
        let m: Msg = serde_json::from_str(r#"{"id":"1500000000000000000","channel_id":"7","content":"","author":{"id":"9","username":"a"},"message_snapshots":[{"message":{"content":"fw","attachments":[{"filename":"y.png","size":10,"url":"https://c/y.png"}]}}]}"#).unwrap();
        let r = record(&m).unwrap();
        assert_eq!(r.text, "[forwarded] fw");
        assert_eq!(r.files.len(), 1);
        assert_eq!(attachments(&m).len(), 1);
    }

    #[test]
    fn bots_and_webhooks_are_not_recorded() {
        let human: Msg = serde_json::from_str(r#"{"id":"1500000000000000000","channel_id":"7","guild_id":"1","content":"hi","author":{"id":"9","username":"a"},"attachments":[{"filename":"x.mp4","content_type":"video/mp4","size":2048}]}"#).unwrap();
        assert_eq!(record(&human).unwrap().files, vec!["x.mp4 (video/mp4, 2 KB)".to_string()]);
        let bot: Msg = serde_json::from_str(r#"{"id":"1","channel_id":"7","content":"hi","author":{"id":"9","username":"b","bot":true}}"#).unwrap();
        assert!(record(&bot).is_none());
    }
}
