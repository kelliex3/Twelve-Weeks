"""Print duration / channels of game music streams (names from argv, music1/<name>.xvag). Private tools, local only."""
import os, subprocess, sys, tempfile, wave
TOOLS = os.environ.get("T2R_TOOLS", os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")))
sys.path.insert(0, TOOLS); sys.path.insert(0, os.path.join(TOOLS, "features"))
import dsar_list, speech_dur
PSARC = os.environ.get("T2R_COMMON_PSARC", "")  # <game>/build/pc/main/common.psarc
d, ent, bs, bsz = dsar_list.open_files(PSARC)
vgm = speech_dur.vgm()
with tempfile.TemporaryDirectory() as tmp:
    for n in sys.argv[1:]:
        s = os.path.join(tmp, "a.xvag")
        open(s, "wb").write(dsar_list.extract(d, ent, bs, bsz, "music1/%s.xvag" % n))
        subprocess.run([vgm, "-o", s + ".wav", s], capture_output=True, check=True)
        w = wave.open(s + ".wav")
        print("%-60s %5.1f s  %d ch" % (n, w.getnframes() / w.getframerate(), w.getnchannels()))
        w.close()
