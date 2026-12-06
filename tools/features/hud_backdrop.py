"""The game's own HUD backdrop, for our in-match HUD widgets (timer, radar, team figures, lives, PARTS, SUPPLIES, interrogation block).

The game's MP weapon HUD (hud-health-ammo/health-code-ref bgRect) and its reusable HUD backdrop (t2r-hud-rogue/t2r-blurred-bkg,
-circle) put no soft shadow behind their elements. Each one sits on the same small stack:

  blur-background.png   Stretch, white, alpha 255: the engine blurs the scene under this rectangle
  dark layer            square-32px (an Ellipse for a disc), tint t2-health-ammo-bg, with the engine's auto brightness
                        (brightnessSettingsId health-ammo): it darkens more over a bright scene and hardly at all over a dark one,
                        so white numbers stay readable on a bright sky (measured on the weapon HUD: a grey 153 sky reads 123
                        through it, about 20 % darker). Each backdrop measures and adjusts on its own channel,
                        "instance.t2r-<name>-<parent guid 8>-brightness" (the game's notification card uses "instance.hud-notification-brightness"
                        the same way). One shared id ("self" on every backdrop) left the figures box reading the radar's dark
                        ground: it hardly darkened over a bright sky.
  two hairlines         white, alpha 33, 2 units high: along the top and the bottom edge (rectangles only)

A round element (the health ring) uses the blur with a filled Ellipse as its mask, so the blur and the dark layer are a disc.
Our widgets use the same stack, so every HUD element shares one background.

The items are copies of the game's own ones (same keys, same values), so nothing depends on the page they are added to."""
import copy

import t2guid

BLUR = "general-textures/blur-background.png"
SQUARE = "general-textures/square-32px.png"
DARK_A = 11                         # the round mask's alpha (the mask itself is not drawn)
DARK_TINT = "t2-health-ammo-bg"      # the game's named colour for the weapon HUD / rogue HUD dark layer
def auto_bright(name, parent):
    """the dark layer's brightness keys: its own measure / adjust channel per backdrop (name + parent, as the INTERROGATIONS pieces all
    use "shade"), the weapon HUD's settings (health-ammo)"""
    ch = "instance.t2r-%s-%s-brightness" % (name, str(parent)[:8])
    return {"brightnessAdjustId": ch, "brightnessMeasureId": ch, "brightnessSettingsId": "health-ammo"}
LINE_A = 20                         # hairline alpha: the weapon HUD uses 25-33, ours are dimmer (user: ours stood out, and the left side
                                    # stacks several boxes where the game has one)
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


def rect(name, parent, cx, cy, w, h, lines=True, box=None, depth=0.0):
    """[group, blur, dark, (lineUp, lineDown)]: the game's rectangle backdrop centred on (cx, cy), w x h. box = the group's own
    placement keys instead of a centred box in top-left space (for a parent that anchors differently)."""
    g = _item(_GROUP, name, parent, depth=depth, **(box or _at(cx, cy, w, h)))
    out = [g,
           _item(_IMAGE, name + "Blur", g["guid"], path=BLUR, locked=1, **_FILL),
           _item(_IMAGE, name + "Dark", g["guid"], path=SQUARE, locked=1, depth=0.5, **dict(_FILL, **auto_bright(name, parent),
                                                                                         **{"tint.start": DARK_TINT, "tint.end": DARK_TINT}))]
    if lines:
        for k, (nm, ay) in enumerate((("LineUp", 0.0), ("LineDown", 1.0))):
            out.append(_item(_IMAGE, name + nm, g["guid"], path=SQUARE, scaleMode="Stretch", depth=1.0 + 2 * k,
                             **{"anchorMinN.x": 0.0, "anchorMaxN.x": 1.0, "anchorMinN.y": ay, "anchorMaxN.y": ay, "pivotN.x": 0.0,
                                "pivotN.y": ay, "pivotAs.x": 0.0, "pivotAs.y": 0.0, "rectSizeDelta.width": 0.0,
                                "rectSizeDelta.height": LINE_H, "color.a": LINE_A}))
    return out


def disc(name, parent, cx, cy, d, box=None, depth=0.0):
    """[group, blur, mask, dark]: the game's round backdrop (t2r-blurred-bkg-circle) centred on (cx, cy), diameter d"""
    g = _item(_GROUP, name, parent, focusable=1, depth=depth, **(box or _at(cx, cy, d, d)))
    return [g,
            _item(_IMAGE, name + "Blur", g["guid"], path=BLUR, locked=1, **_FILL),
            _item(_ELLIPSE, name + "Mask", g["guid"], locked=1, focusable=1, depth=1.0, isMaskOrClip=1, drawWhenMask=0,
                  **dict(_at(0, 0, d, d), **{"anchorMinN.x": 0.5, "anchorMinN.y": 0.5, "anchorMaxN.x": 0.5, "anchorMaxN.y": 0.5,
                                             "color.a": DARK_A, "tint.start": BLACK, "tint.end": BLACK})),
            _item(_ELLIPSE, name + "Dark", g["guid"], locked=1, depth=2.0, **dict(_FILL, **auto_bright(name, parent),
                                                                                   **{"tint.start": DARK_TINT, "tint.end": DARK_TINT}))]


def is_backdrop(i):
    return i.get("path") == BLUR
