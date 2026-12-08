"""The game's own HUD backdrop, for our in-match HUD widgets (timer, radar, team figures, lives, PARTS, SUPPLIES, interrogation block).

The game's MP weapon HUD (hud-health-ammo/health-code-ref bgRect) and its reusable HUD backdrop (t2r-hud-rogue/t2r-blurred-bkg,
-circle) put no soft shadow behind their elements. Each one sits on the same small stack:

  blur-background.png   Stretch, white, alpha 255: the engine blurs the scene under this rectangle
  brightness measurer   an empty Group over the box with brightnessMeasureId + brightnessAdjustId on one channel and settings
                        health-ammo (the weapon HUD's "autoBrightness" group, the rogue HUD's "ab" group): the engine reads the scene
                        under this rectangle. The measurer draws nothing, so the box never measures its own dark layer.
  dark layer            a Group with tint t2-health-ammo-bg and brightnessAdjustId on that channel (settings health-ammo), holding
                        ONE black square-32px (a black Ellipse for a disc) that inherits the group's tint (the weapon HUD's "darkBg").
                        The named colour only gives the group's strength: the child is black, so the box can only darken.
                        NOT composited (12-08): the weapon HUD's darkBg is composited because it holds three overlapping black
                        pieces; ours holds one, and every composited node takes a cell of the engine's composite grid, which has
                        only 16 (gui2 system 23, dim 4). Ten-plus composited backdrops filled it, the FAR's composited circle-reticle
                        got no clean cell and drew a black bar inside its rect (bisected to this data; un-compositing them at run
                        time removed the bar). The engine's auto brightness
                        darkens it more over a bright scene and hardly at all over a dark one, so white numbers stay readable on a
                        bright sky (measured on the weapon HUD: a grey 153 sky reads 123 through it, about 20 % darker). Each backdrop
                        has its own channel, "instance.t2r-<name>-<parent guid 8>-brightness" (the game's notification card uses
                        "instance.hud-notification-brightness" the same way).
                        Two older layouts failed in game: one shared id ("self") on every backdrop left the figures box reading the
                        radar's dark ground, and the named colour put straight on a WHITE square (measure + adjust on that square)
                        drew the boxes LIGHT grey over a bright sky (the colour's own RGB is not dark; only its strength is meant).
  two hairlines         white Polylines, lineWidth 2, alpha 25, along the top and the bottom edge (rectangles only): the weapon
                        box's own lineUp / lineDown (health-code-ref bgRect). They used to be square-32px images stretched 2 units
                        high at alpha 20; the sliced texture's soft edges drew them far fainter than the game's.

A round element (the health ring) uses the blur with a filled Ellipse as its mask, so the blur and the dark layer are a disc.
Our widgets use the same stack, so every HUD element shares one background.

The items are copies of the game's own ones (same keys, same values), so nothing depends on the page they are added to."""
import copy

import t2guid

BLUR = "general-textures/blur-background.png"
SQUARE = "general-textures/square-32px.png"
DARK_A = 11                         # the round mask's alpha (the mask itself is not drawn)
DARK_TINT = "t2-health-ammo-bg"      # the game's named colour for the weapon HUD / rogue HUD dark layer
def channel(name, parent):
    """the backdrop's own measure / adjust channel (name + parent, as the INTERROGATIONS pieces all use "shade")"""
    return "instance.t2r-%s-%s-brightness" % (name, str(parent)[:8])
LINE_A = 25                         # hairline alpha = the MP weapon box's (health-code-ref bgRect lineUp / lineDown; SP health-root uses 33)
LINE_H = 2.0
WHITE, BLACK = 4294967295, 4278190080

_COMMON = {"animation": {"keyframes": {}}, "color.a": 255, "depth": 0.0, "focusable": 0, "inheritAlpha": 1, "inheritRotation": 1,
           "inheritScale": 1, "inheritTint": 0, "isMaskInverted": 0, "isMaskOrClip": 0, "layoutMode": "Unspecified", "locked": 0,
           "noSpawn": 0, "rotation": 0.0, "scale.x": 1.0, "scale.y": 1.0, "tint.blend": 0.0, "tint.end": WHITE, "tint.start": WHITE,
           "visible": 1}
_GROUP = dict(_COMMON, **{"class": "Group", "flowDirection": "NoFlow", "flowGridSize.x": 0, "flowGridSize.y": 0, "flowMargins.b": 0.0,
                          "flowMargins.l": 0.0, "flowMargins.r": 0.0, "flowMargins.t": 0.0, "flowSpacing": 0.0, "resizeDirection": "NoResize"})
_IMAGE = dict(_COMMON, **{"class": "Image", "alignH": 0, "alignV": 0, "autoSize": 0, "effect": "Regular", "scaleMode": "Stretch",
                          "slices": [0.328125, 0.328125, 0.328125, 0.328125]})
_ELLIPSE = dict(_COMMON, **{"class": "Ellipse", "beginDegrees": 0.0, "endDegrees": 360.0, "drawWhenMask": 1, "effect": "Regular",
                            "filled": 1, "lineWidth": 0.0})
_POLYLINE = dict(_COMMON, **{"class": "Polyline", "capStyle": "Flat", "closed": 0, "effect": "Regular", "focusable": 1, "isHoverable": 0,
                              "joinStyle": "Bevel", "lineWidth": 2.0, "pointsUv": [0.0, 0.5, 1.0, 0.5]})    # a copy of the weapon box's lineUp
_FILL = {"anchorMinN.x": 0.0, "anchorMinN.y": 0.0, "anchorMaxN.x": 1.0, "anchorMaxN.y": 1.0, "pivotN.x": 0.0, "pivotN.y": 0.0,
         "pivotAs.x": 0.0, "pivotAs.y": 0.0, "rectSizeDelta.width": 0.0, "rectSizeDelta.height": 0.0}


def _item(tpl, name, parent, **kv):
    i = copy.deepcopy(tpl)
    i.update(guid=t2guid.guid(), name=name, parent=parent)
    i.update(kv)
    return i


def _at(cx, cy, w, h):
    """a box centred on (cx, cy) in the parent's top-left space"""
    return {"anchorMinN.x": 0.0, "anchorMinN.y": 0.0, "anchorMaxN.x": 0.0, "anchorMaxN.y": 0.0, "pivotN.x": 0.5, "pivotN.y": 0.5,
            "pivotAs.x": float(cx), "pivotAs.y": float(cy), "rectSizeDelta.width": float(w), "rectSizeDelta.height": float(h)}


PAD_X, PAD_Y = 20.0, 10.0          # the same room on both sides of the content, left = right and top = bottom (4K px); tight like the
                                   # weapon HUD (its quick-throw box: 100 x 90 round an 84 px icon)


def padded(w, h):
    """content box (the drawn pixels, not the item rects) -> backdrop size"""
    return w + 2 * PAD_X, h + 2 * PAD_Y


def _measure_dark(name, parent, gid, fill_tpl, dark_depth=0.5, **fill_kv):
    """[measurer, dark group, black fill]: the weapon HUD's autoBrightness + darkBg pair on this backdrop's own channel"""
    ch = channel(name, parent)
    meas = _item(_GROUP, name + "Bright", gid, locked=1, focusable=1, depth=0.25, brightnessAdjustId=ch, brightnessMeasureId=ch,
                 brightnessSettingsId="health-ammo", **_FILL)
    dark = _item(_GROUP, name + "Dark", gid, locked=1, focusable=1, depth=dark_depth, brightnessAdjustId=ch,
                 brightnessSettingsId="health-ammo", **dict(_FILL, **{"tint.start": DARK_TINT, "tint.end": DARK_TINT}))
    fill = _item(fill_tpl, name + "DarkFill", dark["guid"], locked=1, inheritTint=1,
                 **dict(_FILL, **fill_kv, **{"tint.start": BLACK, "tint.end": BLACK}))
    return [meas, dark, fill]


def rect(name, parent, cx, cy, w, h, lines=True, box=None, depth=0.0, line_a=LINE_A, line_w=LINE_H):
    """[group, blur, dark, (lineUp, lineDown)]: the game's rectangle backdrop centred on (cx, cy), w x h. box = the group's own
    placement keys instead of a centred box in top-left space (for a parent that anchors differently). line_w: the hairlines' width in the
    parent's units (a parent scaled at run time passes LINE_H / its scale, so the lines still draw 2 px at 4K)."""
    g = _item(_GROUP, name, parent, depth=depth, **(box or _at(cx, cy, w, h)))
    out = [g,
           _item(_IMAGE, name + "Blur", g["guid"], path=BLUR, locked=1, **_FILL),
           ] + _measure_dark(name, parent, g["guid"], _IMAGE, path=SQUARE, scaleMode="Stretch")
    if lines:
        for k, (nm, ay) in enumerate((("LineUp", 0.0), ("LineDown", 1.0))):
            out.append(_item(_POLYLINE, name + nm, g["guid"], lineWidth=line_w, depth=1.0 + 2 * k,
                             **{"anchorMinN.x": 0.0, "anchorMaxN.x": 1.0, "anchorMinN.y": ay, "anchorMaxN.y": ay, "pivotN.x": 0.0,
                                "pivotN.y": ay, "pivotAs.x": 0.0, "pivotAs.y": 0.0, "rectSizeDelta.width": 0.0,
                                "rectSizeDelta.height": line_w, "color.a": line_a}))
    return out


def disc(name, parent, cx, cy, d, box=None, depth=0.0):
    """[group, blur, mask, dark]: the game's round backdrop (t2r-blurred-bkg-circle) centred on (cx, cy), diameter d"""
    g = _item(_GROUP, name, parent, focusable=1, depth=depth, **(box or _at(cx, cy, d, d)))
    return [g,
            _item(_IMAGE, name + "Blur", g["guid"], path=BLUR, locked=1, **_FILL),
            _item(_ELLIPSE, name + "Mask", g["guid"], locked=1, focusable=1, depth=1.0, isMaskOrClip=1, drawWhenMask=0,
                  **dict(_at(0, 0, d, d), **{"anchorMinN.x": 0.5, "anchorMinN.y": 0.5, "anchorMaxN.x": 0.5, "anchorMaxN.y": 0.5,
                                             "color.a": DARK_A, "tint.start": BLACK, "tint.end": BLACK})),
            ] + _measure_dark(name, parent, g["guid"], _ELLIPSE, dark_depth=2.0)


def is_backdrop(i):
    return i.get("path") == BLUR
