"""Tactical Shotgun (TPS look) right hand: a PISTOL-GRIP hand instead of the pump shotgun's stock-wrist hand (the pump's animations assume a standard stock; the TPS look has a pistol grip: a pump secondary hand with a
pistol-grip primary hand).  The reverse of m14_hand.py (which put a stock hand on the M14).

Reference.  The Tac plays the pump shotgun's set (dc_data_patches TAC: every anim / overlay field is the pump's): Ellie's
shotgun-pump-grip-* / shotgun-remington-pump-grip-* clips (anim-player-gun-ellie, ellie-skel).  The same pak holds Ellie's MPX5 set
rifle-mpx5-grip-* with a twin for almost every suffix (same stances, transitions, carry poses).  The MPX5 set is also what holds the
No Return M4 (rifle-assault-firefly, the Assault Rifle) - and the TPS grip IS that M4's grip (tps_shotgun.GRIP_OFF: the M4 grip moved
by a pure translation into the Tac's root frame).  So the MPX5 hand-to-gun relation, shifted by GRIP_OFF, puts the palm on the TPS grip.

What changes, per frame of every played absolute pump clip (only the right hand; m14_hand.rehand does the work):
  r_hand_prop          = the MPX5 twin's at the same normalized time, its translation moved by -GRIP_OFF in the gun frame
                         (gun root = M4 root - GRIP_OFF: the Tac's root sits GRIP_OFF behind / under where the M4's would)
  r_shoulder / r_elbow / r_wrist   re-solved (two-bone IK on base-male-skel) so the gun keeps its world pose; the left hand (pump,
                         shells) is untouched
  20 right finger rows = the MPX5 twin's
The pump's rack (shotgun-remington-pump-<stance>-rechamber-arms, rack_clips: the Tac aimed and fired with the pistol grip but racked with the stock-wrist
hand) is not a grip-* name, so the grip-* bake left it as the game's.  The rack's arms layer writes the hand
props (aimed stances: ONLY the props, the stock aim part's r_hand_prop held still; hip / prone: the right arm and fingers too).  Its
r_hand_prop per frame = the game's x the grip move GRIP_FIX (stock aim part prop -> the Tac's, in the gun frame): an aimed rack shows exactly
the Tac's aim hand, a hip rack keeps its own gun motion in the hand.  Arm clips are re-solved so the gun keeps its world pose; fingers =
the stance's MPX5 hand (fallback_for).  The shell reload's arms clips (shotgun-remington-pump-reload-<stance>-<start|mid|end>-arms)
get the same treatment (they write the right arm, prop and fingers).  Not carried: the -gun clips (pump slide, gun rig), -sub (the
reference pose of the additive -spine layer, never shown), supine (downed).
Aim adds (shotgun-remington-pump-grip-{stand,crouch}-aim-add, additive over Ellie's motion-matching aim base) are re-baked here like
db_hold.py does for the M14: composite on the MP base, prop + fingers swapped, right arm re-solved, add rows rewritten.

  python tac_hand.py          bake + self-check (decoded back), save tools/features/data/tac-hand
  python tac_hand.py grip     measure only: where the MPX5 palm lands vs the TPS grip, per stance"""
import json
import os
import struct
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(TOOLS, "features"), os.path.join(TOOLS, "models"), TOOLS]
import db_hold as H  # noqa: E402
import m14_hand as M  # noqa: E402
import p1_anims  # noqa: E402
import p1_carrier  # noqa: E402
import frontier_anims as fa  # noqa: E402
from p1_rig import qmul, qinv, qrot, qnorm, fk  # noqa: E402

PAK = "anim-player-gun-ellie"
MP = "base-male-skel"
DATA = os.path.join(TOOLS, "features", "data", "tac-hand")
PRE = ("shotgun-pump-grip-", "shotgun-remington-pump-grip-")
RACK_PRE = "shotgun-remington-pump-"         # + a stance + "-rechamber-arms" (the rack) / "reload-" + a stance + a piece + "-arms" (rack_clips)
# the grip move per rack stance: the stock aim part whose r_hand_prop the rack starts from, and the Tac hand of that part (tac_hand)
RACK_REST = {"crouch-aim": "shotgun-remington-pump-grip-crouch-aim-part", "crouch-aim-block": "shotgun-remington-pump-grip-crouch-aim-part"}
RACK_REST_DEFAULT = "shotgun-remington-pump-grip-stand-aim-part"
TWIN_PRE = "rifle-mpx5-grip-"
# not carried: cover (no player cover in MP), landings, horse, reference / prop-only poses; additive clips are the aim adds (bake_adds)
SKIP = ("cover", "land-hard", "horse", "-ref", "prop-only")
TWIN_EXTRA = {"stand-aim^remington-pump-carry-tense-wide": "stand-aim^mpx5-carry-tense"}
GRIP_OFF = np.array([0.0, -0.004, -0.097])      # = tps_shotgun.GRIP_OFF (M4 frame -> Tac frame); checked against it in main
AIM = {   # stance: (MP motion-matching aim base, the pump's add, the pump's aim part)
    "stand": ("ellie-mm-rifle-aim-idle", "shotgun-remington-pump-grip-stand-aim-add", "shotgun-remington-pump-grip-stand-aim-part"),
    "crouch": ("ellie-mm-rifle-crouch-aim-idle", "shotgun-remington-pump-grip-crouch-aim-add", "shotgun-remington-pump-grip-crouch-aim-part"),
}


def _anims():
    return p1_carrier.anims(p1_carrier.load(p1_carrier.game_pak(PAK)))


def clips():
    a = _anims()
    p = p1_carrier.load(p1_carrier.game_pak(PAK))
    out = []
    for n in sorted(k for k in a if k.startswith(PRE)):
        if any(s in n for s in SKIP) or struct.unpack_from("<H", p.d, a[n][1] + 0x20)[0] == 2:
            continue
        out.append(n)
    return out


def rack_clips():
    """the pump's absolute rack arms clips (the hand props, and on the hip / prone racks the right arm, while the pump is worked)"""
    a = _anims()
    p = p1_carrier.load(p1_carrier.game_pak(PAK))
    return [n for n in sorted(a) if is_rack(n) and "supine" not in n
            and not any(s in n for s in SKIP) and struct.unpack_from("<H", p.d, a[n][1] + 0x20)[0] != 2]


def is_rack(n):
    """a pump rack or shell reload arms clip (not a grip-* name)"""
    return n.startswith(RACK_PRE) and "grip" not in n and (n.endswith("-rechamber-arms") or (n.startswith(RACK_PRE + "reload-") and n.endswith("-arms")))


def rack_stance(n):
    """the stance of a rack / reload clip: aim, crouch-aim, crouch, prone, stand, stand-relaxed, ..."""
    s = n[len(RACK_PRE):-len("-arms")]
    if s.startswith("reload-"):
        return s[len("reload-"):].rsplit("-", 1)[0]          # reload-<stance>-<start|mid|end>
    return s[:-len("-rechamber")]


def _tcomp(a, b):
    """local transform rows (quat 4:8, translation 8:11): a then b in a's frame"""
    r = a.copy()
    r[4:8] = qnorm(qmul(a[4:8], b[4:8]))
    r[8:11] = a[8:11] + qrot(a[4:8], b[8:11])
    return r


def _tinv(a):
    r = a.copy()
    qi = qinv(a[4:8])
    r[4:8] = qi
    r[8:11] = -qrot(qi, a[8:11])
    return r


def grip_fix(rack):
    """(stock rest prop, Tac rest prop, the gun-frame move stock -> Tac) for a rack clip"""
    part = RACK_REST.get(rack_stance(rack), RACK_REST_DEFAULT)
    E = H.rig("ellie-skel")
    stock = p1_anims.decode(H.clip_bytes(PAK, part))[0][0, E.idx["r_hand_prop"]].copy()
    tac, _ = tac_hand(part, 1)
    tac = tac["r_hand_prop"][0].copy()
    return stock, tac, _tcomp(_tinv(stock), tac)


def twin_for(name):
    if not any(name.startswith(x) for x in PRE):          # a rack / reload clip: no MPX5 twin by name, the stance's hand pose
        return fallback_for(name)
    pre = next(x for x in PRE if name.startswith(x))
    s = name[len(pre):]
    a = _anims()
    cands = ([TWIN_EXTRA[s]] if s in TWIN_EXTRA else []) + [s.replace("remington-pump-", "mpx5-").replace("remington-bolt-", "mpx5-")]
    for c in cands:
        if TWIN_PRE + c in a:
            return TWIN_PRE + c
    return fallback_for(name)


def fallback_for(name):
    if "prone" in name or "supine" in name:
        return TWIN_PRE + "prone-aim-part"
    if "crouch" in name:
        return TWIN_PRE + "crouch-hands"
    if "aim" in name:
        return TWIN_PRE + "stand-aim-hands"
    return TWIN_PRE + "carry-hands"


def shift_prop(row, R):
    """MPX5 r_hand_prop local row -> the Tac's: the gun root GRIP_OFF further along -GRIP_OFF in the gun frame (rotation kept)"""
    g, pr = R.idx["r_hand_prop_attachment"], R.idx["r_hand_prop"]
    assert R.parent[g] == pr, "r_hand_prop_attachment is not a child of r_hand_prop"
    row = row.copy()
    row[8:11] = row[8:11] + qrot(qnorm(row[4:8]), qrot(qnorm(R.bind[g, 4:8]), -GRIP_OFF))
    return row


def tac_hand(name, nf):
    """m14_hand.stock_hand for the Tac: per-frame target rows {joint: (nf, 12)} from the MPX5 twin (prop shifted onto the TPS grip)"""
    tw = twin_for(name)
    t = M.ref_track(tw, nf)
    used = [tw]
    for fb in (fallback_for(name), TWIN_PRE + "r-hand"):
        if len(t) >= 1 + len(M.FINGERS):
            break
        if fb == tw:
            continue
        f = M.ref_track(fb, 1)
        miss = [k for k in f if k not in t]
        for k in miss:
            t[k] = np.repeat(f[k], nf, axis=0)
        if miss:
            used.append(f"{fb} ({len(miss)} rows)")
    R = H.rig(MP)
    if "r_hand_prop" in t:
        t["r_hand_prop"] = np.stack([shift_prop(r, R) for r in t["r_hand_prop"]])
    if is_rack(name):                         # the rack / shell reload: its own prop motion x the grip move (grip_fix)
        E = H.rig("ellie-skel")
        own = p1_anims.decode(H.clip_bytes(PAK, name))[0][:, E.idx["r_hand_prop"]]
        assert len(own) == nf, f"{name}: {len(own)} frames, asked {nf}"
        _, _, fix = grip_fix(name)
        t["r_hand_prop"] = np.stack([_tcomp(r, fix) for r in own])
        used.append(f"own prop x grip fix ({RACK_REST.get(rack_stance(name), RACK_REST_DEFAULT)})")
    return t, used


# m14_hand's machinery on the Ellie pump set
M.SRC_PAK = PAK
M.REF_PAK = PAK
M.stock_hand = tac_hand


def bake_adds(log=print):
    """the aim adds: composite (MP aim base + the pump's add + its aim part) on base-male-skel, the right hand -> the MPX5 hand on the
    TPS grip, the right arm re-solved so the gun keeps its pose, the add's right-arm + finger rows rewritten"""
    out, report = {}, {}
    R, E = H.rig(MP), H.rig("ellie-skel")
    for st, (base_n, add_n, part_n) in AIM.items():
        base = H.decoded("anim-ellie-player-mm-aim", base_n, "ellie-skel")
        add = H.decoded(PAK, add_n, "ellie-skel")
        part = H.decoded(PAK, part_n, "ellie-skel")
        L, wq, wp = H.compose(MP, base, add, part, False)
        g = R.idx["r_hand_prop_attachment"]
        tp, tq = wp[g].copy(), wq[g].copy()
        tw = twin_for(part_n)
        hd = H.decoded(PAK, tw, "ellie-skel")
        if "r_hand_prop" not in hd:
            hd = {**H.decoded(PAK, TWIN_PRE + "stand-aim-hands", "ellie-skel"), **hd}
        prop = shift_prop(hd["r_hand_prop"], R)
        fingers = {n: hd[n] for n in M.FINGERS if n in hd}
        Lh = L.copy()
        Lh[R.idx["r_hand_prop"], 4:11] = prop[4:11]
        for n, row in fingers.items():
            Lh[R.idx[n], 4:8] = row[4:8]
        wqh, wph = fk(Lh, R.parent)
        L3 = H.solve_arm(MP, Lh, wqh, wph, "r", tp, tq)
        base_L, _, _ = H.compose(MP, base, {}, {}, False)
        new_add = {jn: qnorm(qmul(qinv(base_L[R.idx[jn], 4:8]), L3[R.idx[jn], 4:8])) for jn in ["r_shoulder", "r_elbow", "r_wrist"] + list(fingers)}
        c = H.clip_bytes(PAK, add_n)
        r, fps = p1_anims.decode(c)
        written = [i for i in range(r.shape[1]) if not np.all(np.isnan(r[0, i]))]
        for jn, q in new_add.items():
            i = E.idx[jn]
            if i not in written:
                log(f"  {st:6s} {add_n} does not write {jn}: left as the base's")
                continue
            if np.dot(q, r[0, i, 4:8]) < 0:
                q = -q
            r[:, i, 4:8] = q
        new = p1_anims.encode(r, fps, fa._groups(c), struct.unpack_from("<I", c, 4)[0], written, additive=True)
        back, _ = p1_anims.decode(new)
        d = {E.names[i]: back[0, i] for i in written}
        part_new = {**part, "r_hand_prop": prop}
        L4, wq4, wp4 = H.compose(MP, base, d, part_new, False)
        gun_cm = float(np.linalg.norm(wp4[g] - tp) * 100)
        gun_deg = M._ang(wq4[g], tq)
        left_cm = float(np.linalg.norm(wp4[R.idx["l_hand_prop_attachment"]] - wp[R.idx["l_hand_prop_attachment"]]) * 100)
        rep = dict(twin=tw, gun_cm=round(gun_cm, 3), gun_deg=round(gun_deg, 3), left_cm=round(left_cm, 3),
                   hand_turn_on_gun_deg=round(M._ang(part["r_hand_prop"][4:8], prop[4:8]), 1))
        log(f"  {add_n:52s} {rep}")
        assert gun_cm < 0.2 and gun_deg < 0.2 and left_cm < 0.05, f"{add_n}: bake check failed {rep}"
        out[add_n], report[add_n] = new, rep
        # the aim part's prop must match the add's solve: replace it too (props only)
        out[part_n + "#prop"] = prop
    return out, report


def grip_check(log=print):
    """the MPX5 palm (r_middlea / r_index_meta) in the gun root frame, original pump hand vs the shifted MPX5 hand, per stance"""
    R = H.rig(MP)
    for st, (base_n, add_n, part_n) in AIM.items():
        base = H.decoded("anim-ellie-player-mm-aim", base_n, "ellie-skel")
        add = H.decoded(PAK, add_n, "ellie-skel")
        part = H.decoded(PAK, part_n, "ellie-skel")
        hd = H.decoded(PAK, twin_for(part_n), "ellie-skel")
        for label, pr in (("pump hand", part["r_hand_prop"]), ("mpx5 hand", hd.get("r_hand_prop")), ("tac hand", shift_prop(hd["r_hand_prop"], R))):
            L, wq, wp = H.compose(MP, base, {}, {"r_hand_prop": pr}, False)
            g = R.idx["r_hand_prop_attachment"]
            pts = {n: qrot(qinv(wq[g]), wp[R.idx[n]] - wp[g]) for n in ("r_wrist", "r_middlea", "r_index_meta")}
            log(f"  {st:6s} {label:10s} " + ", ".join(f"{n} {np.round(v * 100, 1).tolist()}" for n, v in pts.items()) + " cm (gun frame)")


def save(out, report):
    os.makedirs(DATA, exist_ok=True)
    meta = {}
    raw = p1_carrier.game_pak(PAK)
    for n, clip in sorted(out.items()):
        if n.endswith("#prop"):
            continue
        pre = next((x for x in PRE if n.startswith(x)), None)
        fn = ("rk-" + n[len(RACK_PRE):] if pre is None else ("rp-" if pre == PRE[1] else "p-") + n[len(pre):]).replace("^", "~") + ".clip"
        open(os.path.join(DATA, fn), "wb").write(clip)
        _, evs = p1_carrier.ref_events(raw, n)
        meta[n] = {"file": fn, "report": report[n], "events": [[sid, fr, [list(x) for x in pr]] for sid, fr, pr in (evs or [])]}
    json.dump(meta, open(os.path.join(DATA, "meta.json"), "w"), indent=1)


def load():
    """[(key, clip bytes, 'part' / 'add', events)] carrier jobs + {key: played name} (build_dll.stage_db_reload: the clips ride on Ellie-rig
    carrier slots, db_reload.ELLIE_BODY_CARRIERS; t2r-ext answers the played names only while the body holds the Tac, TAC_GATED)"""
    meta = json.load(open(os.path.join(DATA, "meta.json")))
    jobs, names = [], {}
    for n, m in sorted(meta.items()):
        key = f"tachand|{n}"
        add = n.endswith("-aim-add")
        evs = None if add else ([(sid, fr, [tuple(x) for x in pr]) for sid, fr, pr in m.get("events", [])] or None)
        jobs.append((key, open(os.path.join(DATA, m["file"]), "rb").read(), "add" if add else "part", evs))
        names[key] = n
    return jobs, names


def main():
    sys.path.insert(0, os.path.join(TOOLS, "models"))
    import tps_shotgun
    assert np.allclose(tps_shotgun.GRIP_OFF, GRIP_OFF), "GRIP_OFF differs from tps_shotgun.GRIP_OFF"
    if len(sys.argv) > 1 and sys.argv[1] == "grip":
        grip_check()
        return
    out, report = {}, {}
    names = clips()
    print(f"{len(names)} absolute pump clips")
    racks = rack_clips()
    print(f"{len(racks)} rack / shell reload arms clips")
    for rk in racks:      # the convention check: an aimed rack (prop held at the stock aim part's) must land exactly on the Tac aim hand
        stock, tac, fix = grip_fix(rk)
        own = p1_anims.decode(H.clip_bytes(PAK, rk))[0][0, H.rig("ellie-skel").idx["r_hand_prop"]]
        if M._ang(own[4:8], stock[4:8]) < 0.01 and np.linalg.norm(own[8:11] - stock[8:11]) < 1e-4:
            got = _tcomp(own, fix)
            assert M._ang(got[4:8], tac[4:8]) < 0.01 and np.linalg.norm(got[8:11] - tac[8:11]) < 1e-4, f"{rk}: grip fix does not reach the Tac hand"
            print(f"  {rk}: aimed rack -> the Tac aim hand (< 0.1 mm)")
    names += racks
    for n in names:
        c, r = M.rehand(n)
        if c:
            out[n], report[n] = c, r
    o2, r2 = bake_adds()
    out.update(o2)
    report.update(r2)
    save(out, report)
    print("saved", DATA, sum(1 for k in out if not k.endswith("#prop")), "clips", sum(len(c) for k, c in out.items() if not k.endswith("#prop")), "bytes")


if __name__ == "__main__":
    main()
