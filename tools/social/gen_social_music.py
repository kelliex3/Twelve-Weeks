"""Music beds for the social video editor (/social): the game's own music1 streams, decoded locally.

Each bed is a run of the game's bar-aligned combat / stealth chunks (played back to back, the way the game sequences them) or a
cross-faded chain of mood stems. Every bed gets its tempo and beat grid (for beat-synced montage cuts) and is written as Opus
plus one tracks.json manifest. The files are game data: they go to the web server's data dir (social-music/), never into git.

  python tools/social/gen_social_music.py OUT_DIR            # all beds
  python tools/social/gen_social_music.py OUT_DIR --only combat

Needs (local, private): vgmstream-cli (speech_dur.vgm()), ffmpeg on PATH, numpy, dsar_list.py ($T2R_TOOLS), the game's
common.psarc ($T2R_COMMON_PSARC). Runs at idle priority (psutil) so it never competes with a running game.
"""
import argparse, json, os, re, subprocess, sys, tempfile, wave
import numpy as np

TOOLS = os.environ.get("T2R_TOOLS", os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")))
sys.path.insert(0, TOOLS); sys.path.insert(0, os.path.join(TOOLS, "features"))
import dsar_list, speech_dur  # noqa: E402

PSARC = os.environ.get("T2R_COMMON_PSARC", "")  # <game>/build/pc/main/common.psarc
LAUNCHER_MUSIC = os.environ.get("T2R_LAUNCHER_MUSIC", os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "release", "launcher", "assets", "music")))
SR, LUFS, XF = 48000, -16.0, 2.5
M = "music1/%s.xvag"


def ch(prefix, letters):
    return ["%s%s" % (prefix, c) for c in letters]


# id: (title, mood, mode, sources).  mode "seq" = bar-aligned chunks back to back, "xf" = mood stems with cross-fades,
# "sting" = one short end tag (end cards), "file" = an already-made launcher track (ogg path relative to LAUNCHER_MUSIC).
BEDS = {
    "combat-watchtower": ("Watchtower", "combat", "seq", ch("219_watchtower_combat_chunk_", "abcd")),
    "combat-island": ("Seraphite Island", "combat", "seq", ch("240_elliescarisland_full_combat_chunk_", "abcdefgh")),
    "combat-desolation": ("Desolation", "combat", "seq", ch("267_desolation_full_combat_chunk_", "abcdef")),
    "combat-flooded": ("Flooded City", "combat", "seq", ["270_floodedcity_combat_chunk_b", "270_floodedcity_combat_chunk_d", "270_floodedcity_combat_chunk_e",
                                                         "270_floodedcity_combat_chunk_f", "270_floodedcity_combat_chunk_h", "270_floodedcity_combat_chunk_i"]),
    "combat-escape": ("Escape", "combat", "seq", ["277_jordanescape_combat_full_loop"]),
    "tense-flooded": ("Hunted", "tense", "seq", ch("270_floodedcity_intensestealth_chunk_", "abcdef")),
    "tense-stealth": ("Stalk", "tense", "seq", ["399_rescue_jesse_b_stealthloop"]),
    "tense-ferris": ("Ferris Wheel", "tense", "seq", ["515_a_theme169_ferris_wheel_tensionloop_alt"] * 3),
    "theme-abby": ("Abby's Theme", "emotional", "xf", ch("582_theme169_mood_", "abcd")),
    "calm-guitar": ("Guitar", "calm", "file", ["03-guitar.ogg"]),
    "calm-slide": ("Slide Guitar", "calm", "file", ["02-slide-guitar.ogg"]),
    "calm-ambient": ("Ambient", "calm", "file", ["01-ambient.ogg"]),
}


def idle():
    try:
        import psutil
        p = psutil.Process()
        p.nice(psutil.IDLE_PRIORITY_CLASS if os.name == "nt" else 19)
    except Exception:
        pass


def read_wav(path):
    w = wave.open(path)
    c, sr, n = w.getnchannels(), w.getframerate(), w.getnframes()
    x = np.frombuffer(w.readframes(n), "<i2").reshape(-1, c).astype(np.float64) / 32768
    w.close()
    return x, sr


def stereo(x):
    """4 ch = two stereo stems (front + rear): front + 0.7 x rear, as the launcher sets do."""
    if x.shape[1] >= 4:
        return x[:, 0:2] + 0.7 * x[:, 2:4]
    if x.shape[1] == 2:
        return x
    return np.repeat(x[:, :1], 2, 1)


def decode(src, tmp, vgm, pk):
    s = os.path.join(tmp, "a.xvag")
    open(s, "wb").write(dsar_list.extract(*pk, M % src))
    subprocess.run([vgm, "-o", s + ".wav", s], capture_output=True, check=True)
    x, sr = read_wav(s + ".wav")
    if sr != SR:
        raise SystemExit("unexpected rate %d for %s" % (sr, src))
    return stereo(x)


def decode_file(path, tmp):
    o = os.path.join(tmp, "f.wav")
    subprocess.run(["ffmpeg", "-y", "-hide_banner", "-loglevel", "error", "-i", path, "-ar", str(SR), "-ac", "2", o], check=True)
    return read_wav(o)[0]


def trim(y):
    w = SR // 4
    m = y.mean(1)
    e = np.array([np.sqrt((m[i:i + w] ** 2).mean()) for i in range(0, len(m) - w + 1, w)]) + 1e-12
    on = np.nonzero(20 * np.log10(e / e.max()) > -36)[0]
    return y if not len(on) else y[on[0] * w:min(len(y), (on[-1] + 2) * w)]


def xchain(parts):
    out, x = parts[0], int(XF * SR)
    for p in parts[1:]:
        k = min(x, len(out) // 2, len(p) // 2)
        r = np.linspace(0, 1, k)[:, None]
        out = np.concatenate([out[:-k], out[-k:] * np.sqrt(1 - r) + p[:k] * np.sqrt(r), p[k:]])
    return out


def seqjoin(parts):
    """Chunks back to back without the gaps: each chunk ends in several seconds of ring-out / silence after its music (the game
    starts the next chunk on top of it). Find where the music stops (last 50 ms over -30 dB of the chunk peak), move that to the
    nearest beat of the chunk's own grid, start the next chunk there and let the old tail ring on under it."""
    out = np.zeros((0, 2), np.float32)
    at = 0
    for i, p in enumerate(parts):
        end = len(p)
        if i < len(parts) - 1:
            w = SR // 20
            e = np.array([np.sqrt((p[j:j + w].mean(1) ** 2).mean()) for j in range(0, len(p) - w, w)]) + 1e-12
            db = 20 * np.log10(e / e.max())
            t30 = (np.nonzero(db > -30)[0][-1] + 1) * w / SR
            _, grid = beats(p)
            cut = min(grid, key=lambda g: abs(g - t30)) if grid else t30
            end = int(min(len(p), max(cut, t30 - 0.6)) * SR)
        need = at + len(p)
        if len(out) < need:
            out = np.concatenate([out, np.zeros((need - len(out), 2), np.float32)])
        out[at:at + len(p)] += p
        at += end
    return out


def beats(y):
    """Tempo + beat grid from an onset envelope: spectral flux per 512-sample hop, autocorrelation for the period (70-180 BPM,
    folded into 80-160), then the phase that lines the grid up with the strongest onsets. Good enough to cut on."""
    hop, n = 512, 2048
    m = y.mean(1)
    frames = 1 + (len(m) - n) // hop
    if frames < 64:
        return 0.0, []
    win = np.hanning(n)
    prev, flux = None, np.zeros(frames)
    for i in range(frames):
        mag = np.abs(np.fft.rfft(m[i * hop:i * hop + n] * win))
        mag = np.log1p(mag)
        if prev is not None:
            flux[i] = np.maximum(mag - prev, 0).sum()
        prev = mag
    flux -= np.convolve(flux, np.ones(16) / 16, "same")
    flux = np.maximum(flux, 0)
    fps = SR / hop
    ac = np.correlate(flux, flux, "full")[frames - 1:]
    lo, hi = int(fps * 60 / 180), int(fps * 60 / 70)
    lag = lo + int(np.argmax(ac[lo:hi]))
    bpm = 60 * fps / lag
    while bpm < 80:
        bpm *= 2
    while bpm > 160:
        bpm /= 2
    # the autocorrelation lag is a whole number of hops (about 1 % steps near 100 BPM): search the tempo finely around it, so the
    # grid still sits on the beat two minutes in. Score = onset strength under a narrow window at each grid point, best phase.
    sm = np.convolve(flux, np.array([0.25, 0.5, 1.0, 0.5, 0.25]), "same")

    def score(b):
        per = fps * 60 / b
        top, at = -1.0, 0.0
        for ph in np.linspace(0, per, 32, endpoint=False):
            v = sm[np.round(np.arange(ph, frames - 1, per)).astype(int)].mean()
            if v > top:
                top, at = v, ph
        return top, at

    best, phase, bpm0 = -1.0, 0.0, bpm
    for b in np.arange(bpm0 * 0.96, bpm0 * 1.04, 0.02):
        sc, ph = score(b)
        if sc > best:
            best, phase, bpm = sc, ph, b
    period = fps * 60 / bpm
    grid = np.arange(phase, frames, period) / fps
    return round(float(bpm), 2), [round(float(t), 3) for t in grid]


def lufs(path):
    r = subprocess.run(["ffmpeg", "-hide_banner", "-nostats", "-i", path, "-af", "ebur128", "-f", "null", "-"], capture_output=True, text=True)
    return float(re.findall(r"I:\s+(-?[\d.]+) LUFS", r.stderr)[-1])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out")
    ap.add_argument("--only")
    a = ap.parse_args()
    if not os.path.isfile(PSARC):
        raise SystemExit("set T2R_COMMON_PSARC to the game's build/pc/main/common.psarc")
    idle()
    os.makedirs(a.out, exist_ok=True)
    vgm = speech_dur.vgm()
    pk = dsar_list.open_files(PSARC)
    man_path = os.path.join(a.out, "tracks.json")
    manifest = {t["id"]: t for t in json.load(open(man_path))["tracks"]} if os.path.exists(man_path) else {}
    with tempfile.TemporaryDirectory(dir=os.environ.get("T2R_TMP")) as tmp:
        for bid, (title, mood, mode, srcs) in BEDS.items():
            if a.only and a.only not in bid:
                continue
            if mode == "file":
                y = decode_file(os.path.join(LAUNCHER_MUSIC, srcs[0]), tmp)
            else:
                parts = [decode(s, tmp, vgm, pk) for s in srcs]
                if mode == "xf":
                    y = xchain([trim(p) for p in parts])
                elif mode == "sting":
                    y = trim(parts[0])
                else:
                    y = seqjoin(parts)
            if mode != "sting":
                fo = int(3.0 * SR)
                y[-fo:] *= np.linspace(1, 0, fo)[:, None]
            pk_ = np.abs(y).max()
            if pk_ > 0.99:
                y *= 0.99 / pk_
            wavp = os.path.join(tmp, bid + ".wav")
            o = wave.open(wavp, "wb"); o.setnchannels(2); o.setsampwidth(2); o.setframerate(SR)
            o.writeframes((np.clip(y, -1, 1) * 32767).astype("<i2").tobytes()); o.close()
            g = LUFS - lufs(wavp)
            dst = os.path.join(a.out, bid + ".ogg")
            subprocess.run(["ffmpeg", "-y", "-hide_banner", "-loglevel", "error", "-i", wavp, "-af", "volume=%.2fdB,alimiter=limit=0.95:level=false" % g,
                            "-c:a", "libopus", "-b:a", "128k", "-ac", "2", dst], check=True)
            bpm, grid = (0.0, []) if mood in ("sting", "calm", "emotional") else beats(y)
            manifest[bid] = {"id": bid, "title": title, "mood": mood, "file": bid + ".ogg", "dur": round(len(y) / SR, 2), "bpm": bpm, "beats": grid}
            print("%-18s %-6s %6.1f s  bpm %6.1f  %4d KB" % (bid, mood, len(y) / SR, bpm, os.path.getsize(dst) // 1024))
    order = list(BEDS)
    tracks = sorted(manifest.values(), key=lambda t: order.index(t["id"]) if t["id"] in order else 999)
    json.dump({"tracks": tracks}, open(man_path, "w"), indent=1)
    print("manifest:", man_path, len(tracks), "tracks")


if __name__ == "__main__":
    main()
