"""Builds src/i18n/game-<code>.json: the text of the game data the launcher shows (skill / weapon / class / mission / booster names and descriptions)
in one language, taken from the mod's own in-game table tools/loc/<code>/*.txt ("EN => XX" lines, {1} {2} placeholders) - the same strings the
in-game GEAR UP shows. Usage: gen-i18n.py [code ...] (default pl; "all" = every folder of tools/loc with a table).
Prints the strings of src/gamedata.js that have no line yet (Polish: add them to src/i18n/pl.json by hand; other languages: translate.py
--surface lgame fills them).  Run from release/launcher."""
import glob, json, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
LOC_ROOT = os.path.join(os.environ.get("T2R_SRC_ROOT") or os.path.join(HERE, "..", "..", ".."), "tools", "loc")   # T2R_SRC_ROOT: as gen-gamedata.py
CODES = sys.argv[1:] or ["pl"]
HAND = ("es",)
if CODES == ["all"]:
    CODES = sorted(d for d in os.listdir(LOC_ROOT) if glob.glob(os.path.join(LOC_ROOT, d, "*.txt")) and d not in ("srv", "en", "en-GB"))


def build(code):
  LOC = os.path.join(LOC_ROOT, code)
  loc = {}
  for f in sorted(glob.glob(os.path.join(LOC, "*.txt"))):
      for line in open(f, encoding="utf-8"):
          line = line.rstrip("\n")
          if not line or line.startswith("##") or " => " not in line:
              continue
          en, pl = line.split(" => ", 1)
          loc.setdefault(en, pl)
  def norm(s):
      return s.replace("|gen:flashlight|", "the mark button").replace("|gen:jump|", "jump").replace("  ", " ").strip()
  nloc = {norm(k): v for k, v in loc.items()}
  g = open(os.path.join(HERE, "..", "src", "gamedata.js"), encoding="utf-8").read()
  G = json.loads(g[g.index("= ") + 2: g.rindex(";")])
  need = []
  for s in G["skills"]:
      need += [s["name"]] + s["desc"]
  for slot in G["weapons"].values():
      for w in slot:
          need += [w["name"], w["desc"]]
  for c in G["classes"]:
      need += [c["name"], c["desc"]]
  need += [m["name"] for m in G["missions"].values()] + list(G["boosters"].values())
  out, missing = {}, []
  for s in need:
      k = norm(s)
      if k in nloc:
          out[s] = re.sub(r"\{(\d)\}", r"{\1}", nloc[k])
      elif s.upper() in nloc:
          out[s] = nloc[s.upper()]
      else:
          missing.append(s)
  # a few terms of the clan screens / GEAR UP the launcher reuses verbatim
  for k in ("GEAR UP", "NOTHING", "Nothing", "No Small Firearm", "No Large Firearm", "No Purchasable", "RATE OF FIRE:", "RELOAD SPEED:", "DAMAGE:", "ACCURACY:", "EQUIPPED", "SELECT", "BACK", "CONFIRM",
            "WLF", "SERAPHITES", "HEALTHY: %d", "HUNGRY: %d", "SICK: %d", "NEEDED PER DAY:", "%d SURVIVORS", "WEEK %d: DAY %d", "RESET LOADOUT", "CUSTOM LOADOUT %d", "NOT ENOUGH POINTS",
            "Spend your loadout points elsewhere.", "QUIT", "OPTIONS", "LOADING"):
      if k in loc:
          out[k] = re.sub(r"\{(\d)\}", r"{\1}", loc[k])
  ROMAN = ["", "I", "II", "III"]
  for s in G["skills"]:                                   # "JACK OF ALL TRADES II" rows
      if s["name"] in out:
          for k in range(1, s["levels"] + 1):
              out["%s %s" % (s["name"], ROMAN[k])] = "%s %s" % (out[s["name"]], ROMAN[k])
  for slot in G["weapons"].values():                      # "SUPPRESSED HUNTING RIFLE": the game's own line when it has one
      for w in slot:
          if w["supIcon"]:
              k = "SUPPRESSED " + w["name"]
              if k in loc: out[k] = loc[k]
  # a string the table no longer has keeps the line the launcher shipped before (the game shows English for it then)
  _prev = os.path.join(HERE, "..", "src", "i18n", "game-" + code + ".json")
  if os.path.exists(_prev):
      _old = json.load(open(_prev, encoding="utf-8"))
      for m in list(missing):
          if m in _old: out[m] = _old[m]; missing.remove(m)
      if code in HAND:            # game-es.json is the community translation: its lines win, the in-game table only fills what it lacks
          out = dict(_old, **{k: v for k, v in out.items() if k not in _old})
      elif code != "pl":          # the rows translate.py --surface lgame wrote (names the in-game table lacks) stay
          for k, v in _old.items():
              out.setdefault(k, v)
  os.makedirs(os.path.join(HERE, "..", "src", "i18n"), exist_ok=True)
  json.dump(out, open(os.path.join(HERE, "..", "src", "i18n", "game-" + code + ".json"), "w", encoding="utf-8", newline="\n"), ensure_ascii=False, indent=2 if code in HAND else 1)
  print(code, len(out), "game strings;", len(missing), "missing" + (":" if code == "pl" else ""))
  for m in (missing if code == "pl" else []):
      print("  -", m)


for c in CODES:
    build(c)
