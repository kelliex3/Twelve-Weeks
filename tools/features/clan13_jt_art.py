"""JOURNAL tab art (placeholder until the 3D book renders its own pages): crops of an SP journal
screenshot (re/clan-ui-1208/journal-page-src.webp, deer sketches), blurred a little + faded, + a big open-book pictogram, into the clan13 temp icon dir.
Usage: python clan13_jt_art.py <screenshot>.  Shipping needs these through make_icons (the _1080p / _1440p variants) like the other c13 icons."""
import sys, os, tempfile
import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageEnhance
SRC = sys.argv[1]
OUT = os.path.join(tempfile.gettempdir(), "t2r-clan13-icons")
src = Image.open(SRC).convert("RGB")
print(src.size)

def fade(im, sat=0.35, bright=0.55, bottom=0.45, edge=0.0, blur=0.0):
    if blur:                                                        # blurred a little
        im = im.filter(ImageFilter.GaussianBlur(blur))
    im = ImageEnhance.Color(im).enhance(sat)
    im = ImageEnhance.Brightness(im).enhance(bright)
    a = np.asarray(im).astype(np.float32)
    h, w = a.shape[:2]
    y = np.linspace(0, 1, h)[:, None]
    g = np.clip((y - (1 - bottom)) / bottom, 0, 1) ** 1.3          # darken the lower part, where the label sits
    a *= (1 - 0.72 * g)[..., None]
    alpha = np.full((h, w), 255.0)
    if edge:
        x = np.linspace(0, 1, w)[None, :]
        ex = np.clip(np.minimum(x, 1 - x) / edge, 0, 1)
        ey = np.clip(np.minimum(y, 1 - y) / (edge * w / h), 0, 1)
        alpha = 255 * (ex * ey) ** 1.5
    out = np.dstack([np.clip(a, 0, 255), alpha]).astype(np.uint8)
    return Image.fromarray(out, "RGBA")

def crop_aspect(box, aspect):
    x0, y0, x1, y1 = box
    w, h = x1 - x0, y1 - y0
    if w / h > aspect:
        nw = h * aspect; x0 += (w - nw) / 2; x1 = x0 + nw
    else:
        nh = w / aspect; y0 += (h - nh) / 2; y1 = y0 + nh
    return src.crop((int(x0), int(y0), int(x1), int(y1)))

jobs = {
    "c13-jt-page": ((1000, 190, 1590, 1000), 960 / 1300.0, (768, 1040), dict(blur=2.2)),     # the JOURNAL tab card (clan13_widgets JRC_*)
}
for nm, (box, asp, size, kw) in jobs.items():
    im = fade(crop_aspect(box, asp).resize(size, Image.LANCZOS), **kw)
    im.save(os.path.join(OUT, nm + ".png")); print(nm, im.size)

# open-book pictogram, white on alpha (the stock c13-book shape, drawn big: 62x48 stock is too small to blow up)
SS = 4; W, H = 640, 480
c = Image.new("L", (W * SS, H * SS), 0); d = ImageDraw.Draw(c)
def bez(p0, p1, p2, n=60):
    return [((1 - t) ** 2 * p0[0] + 2 * (1 - t) * t * p1[0] + t * t * p2[0], (1 - t) ** 2 * p0[1] + 2 * (1 - t) * t * p1[1] + t * t * p2[1]) for t in np.linspace(0, 1, n)]
s = SS
cx, gap = W / 2, 14
for side in (-1, 1):
    ox = cx + side * gap                    # spine edge of this page
    fx = cx + side * (W / 2 - 34)          # fore edge
    top = bez((ox, 92), (ox + side * 120, 28), (fx, 54))
    bot = bez((fx, 392), (ox + side * 140, 380), (ox, 432))
    d.polygon([(x * s, y * s) for x, y in top + bot], fill=255)
    # the cover lip under the pages
    lip = bez((cx + side * 4, 470), (ox + side * 150, 414), (cx + side * (W / 2 - 4), 430))
    inner = bez((cx + side * (W / 2 - 18), 412), (ox + side * 150, 398), (cx + side * 4, 452))
    d.polygon([(x * s, y * s) for x, y in lip + inner], fill=255)
    d.polygon([((cx + side * (W / 2 - 4)) * s, 430 * s), ((cx + side * (W / 2 - 4)) * s, 80 * s), ((cx + side * (W / 2 - 18)) * s, 80 * s), ((cx + side * (W / 2 - 18)) * s, 412 * s)], fill=255)
c = c.resize((W, H), Image.LANCZOS)
ic = Image.merge("RGBA", (Image.new("L", (W, H), 255),) * 3 + (c,))
ic.save(os.path.join(OUT, "c13-jt-book.png")); print("book", ic.size)
