"""Full-resolution (300 DPI) pure-Python extension of the ORIGINAL otfs_core diagram
extracted straight from docs/reports/latex/main.pdf (page 43).

- Original diagram is pasted pixel-for-pixel UNTOUCHED.
- Adds ONE black-box `ofdm_core` branching out from the 3 input boundary ports
  (`seed`, `RX I/Q`, `true paths`) and merging back at the 3 output boundary ports
  (`TX I/Q`, `cyc, clip`, `bit errors`).

Run: PYTHONDONTWRITEBYTECODE=1 python3 -m runs.demo_figure.otfs_branch_ofdm_fullres
"""
from pathlib import Path
import subprocess
from PIL import Image, ImageDraw, ImageFont

REPO = Path("/home/legion/OTFS_FPGA_Implementation_6G")
PDF = REPO / "docs/reports/latex/main.pdf"
SCRATCH = Path("/home/legion/.gemini/antigravity/brain/80af605b-8f07-47ad-8198-d335c1a1884f/scratch")
SCRATCH.mkdir(parents=True, exist_ok=True)

# 1. Render page 43 from the real PDF at full 300 DPI
p43_png = SCRATCH / "otfs_p43-43.png"
if not p43_png.exists():
    subprocess.run(["pdftoppm", "-png", "-r", "300", "-f", "43", "-l", "43", str(PDF), str(SCRATCH / "otfs_p43")], check=True)

orig_full = Image.open(p43_png).convert("RGB")

# Crop original diagram + legend + caption cleanly (no page number)
X0, Y0, X1, Y1 = 275, 655, 3230, 2025
orig = orig_full.crop((X0, Y0, X1, Y1))
ow, oh = orig.size

# Canvas padding around the untouched original
PAD_L = 320   # room for left branch-out buses (seed, RX I/Q, true paths)
PAD_R = 340   # room for right merge-back buses (TX I/Q, cyc/clip, bit errors)
PAD_T = 60
PAD_B = 460   # room for the single black-box `ofdm_core`

W = PAD_L + ow + PAD_R
H = PAD_T + oh + PAD_B
canvas = Image.new("RGB", (W, H), (255, 255, 255))
canvas.paste(orig, (PAD_L, PAD_T))

draw = ImageDraw.Draw(canvas)

# Load crisp TrueType fonts (DejaVu fallback)
def load_font(size, bold=False):
    candidates = [
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf" if bold else "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf" if bold else "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
    ]
    for c in candidates:
        if Path(c).exists():
            return ImageFont.truetype(c, size)
    return ImageFont.load_default()

F_TITLE = load_font(56, bold=True)
F_SUB   = load_font(30, bold=False)
F_LBL   = load_font(26, bold=True)
F_SMALL = load_font(24, bold=False)

# Helper to convert original page-43 pixel coords -> new canvas coords
def px(x, y):
    return (x - X0 + PAD_L, y - Y0 + PAD_T)

# Exact port coordinates verified from main.pdf page 43
L_EDGE = 314
R_EDGE = 3192
L_PORTS = [
    ("seed",       px(L_EDGE, 818)),
    ("RX I/Q",     px(L_EDGE, 1129)),
    ("true paths", px(L_EDGE, 1543)),
]
R_PORTS = [
    ("TX I/Q",     px(R_EDGE, 818),  False),
    ("cyc, clip",  px(R_EDGE, 1496), True),   # optional in Python software
    ("bit errors", px(R_EDGE, 1614), False),
]

# Colors
C_BRANCH = (185, 28, 28)    # deep red: branch OUT (inputs)
C_MERGE  = (29, 78, 216)    # deep blue: merge BACK (outputs)
C_BOX_FC = (24, 24, 27)     # dark slate black-box
C_BOX_EC = (0, 0, 0)

def dot(cx, cy, r, col):
    draw.ellipse((cx - r, cy - r, cx + r, cy + r), fill=col, outline=col)

def arrow_h(x0, y, x1, col, lw=6):
    draw.line([(x0, y), (x1, y)], fill=col, width=lw)
    d = 1 if x1 > x0 else -1
    draw.polygon([(x1, y), (x1 - d * 24, y - 13), (x1 - d * 24, y + 13)], fill=col)

def dashed_line(p0, p1, col, lw=5, dash=20, gap=14):
    x0, y0 = p0; x1, y1 = p1
    dist = ((x1 - x0) ** 2 + (y1 - y0) ** 2) ** 0.5
    if dist == 0:
        return
    ux, uy = (x1 - x0) / dist, (y1 - y0) / dist
    s = 0.0
    while s < dist:
        e = min(s + dash, dist)
        draw.line([(x0 + ux * s, y0 + uy * s), (x0 + ux * e, y0 + uy * e)], fill=col, width=lw)
        s += dash + gap

def text_center(cx, cy, txt, font, fill):
    bb = draw.textbbox((0, 0), txt, font=font)
    tw, th = bb[2] - bb[0], bb[3] - bb[1]
    draw.text((cx - tw / 2, cy - th / 2 - bb[1]), txt, font=font, fill=fill)

def text_right(xr, cy, txt, font, fill):
    bb = draw.textbbox((0, 0), txt, font=font)
    tw, th = bb[2] - bb[0], bb[3] - bb[1]
    draw.text((xr - tw, cy - th / 2 - bb[1]), txt, font=font, fill=fill)

def text_left(xl, cy, txt, font, fill):
    bb = draw.textbbox((0, 0), txt, font=font)
    th = bb[3] - bb[1]
    draw.text((xl, cy - th / 2 - bb[1]), txt, font=font, fill=fill)

# Black-box `ofdm_core` centered under the original diagram
bw, bh = 1280, 270
bx0 = PAD_L + (ow - bw) // 2
by0 = PAD_T + oh + 100
bx1, by1 = bx0 + bw, by0 + bh

draw.rounded_rectangle((bx0, by0, bx1, by1), radius=24, fill=C_BOX_FC, outline=C_BOX_EC, width=6)
text_center((bx0 + bx1) / 2, by0 + 102, "ofdm_core", F_TITLE, (255, 255, 255))
text_center((bx0 + bx1) / 2, by0 + 190, "black-box module  (Python only — separate from otfs_core)", F_SUB, (212, 212, 216))

# Left branch-out lanes (distinct x offsets so wires never cross awkwardly)
L_LANES = [105, 185, 265]
BOX_IN_YS = [by0 + 68, by0 + 135, by0 + 202]

for (name, (px_l, py_l)), lx, ty in zip(L_PORTS, L_LANES, BOX_IN_YS):
    # Tap line just left of the original purple port box (does NOT touch inside original)
    tap_x = px_l - 8
    draw.line([(tap_x, py_l), (lx, py_l)], fill=C_BRANCH, width=6)
    dot(tap_x, py_l, 11, C_BRANCH)
    # Drop down vertically to black-box input row
    draw.line([(lx, py_l), (lx, ty)], fill=C_BRANCH, width=6)
    # Arrow into left side of `ofdm_core`
    arrow_h(lx, ty, bx0 - 4, C_BRANCH, lw=6)
    # Small port label right next to black-box entry
    text_right(bx0 - 32, ty - 26 if name != "RX I/Q" else ty - 26, name, F_LBL, C_BRANCH)

# Label above left bus
text_center(185, px(L_EDGE, 818)[1] - 46, "BRANCH OUT", F_LBL, C_BRANCH)

# Right merge-back lanes (distinct x offsets)
R_LANES = [W - 105, W - 185, W - 265]
BOX_OUT_YS = [by0 + 68, by0 + 135, by0 + 202]

for (name, (px_r, py_r), is_opt), rx, ty in zip(R_PORTS, R_LANES, BOX_OUT_YS):
    merge_x = px_r + 8
    if is_opt:
        dashed_line((bx1 + 4, ty), (rx, ty), C_MERGE, lw=5)
        dashed_line((rx, ty), (rx, py_r), C_MERGE, lw=5)
        dashed_line((rx, py_r), (merge_x + 22, py_r), C_MERGE, lw=5)
        draw.polygon([(merge_x, py_r), (merge_x + 24, py_r - 13), (merge_x + 24, py_r + 13)], fill=C_MERGE)
    else:
        draw.line([(bx1 + 4, ty), (rx, ty)], fill=C_MERGE, width=6)
        draw.line([(rx, ty), (rx, py_r)], fill=C_MERGE, width=6)
        arrow_h(rx, py_r, merge_x, C_MERGE, lw=6)
        dot(merge_x, py_r, 11, C_MERGE)
    lbl = f"{name} (opt.)" if is_opt else name
    text_left(bx1 + 32, ty - 26, lbl, F_LBL, C_MERGE)

# Label above right bus
text_center(W - 185, px(R_EDGE, 818)[1] - 46, "MERGE BACK", F_LBL, C_MERGE)

# Small legend line along the very bottom
text_center(
    W / 2, H - 36,
    "Original otfs_core diagram (docs/reports/latex/main.pdf, p. 43, 300 DPI) untouched.   Red: branch out (inputs)   ·   Blue: merge back (outputs, dashed = optional in Python).",
    F_SMALL, (71, 85, 105),
)

out_path = REPO / "runs/demo_figure/otfs_branch_ofdm_fullres.png"
canvas.save(out_path, dpi=(300, 300))
print("Saved", out_path, "resolution:", canvas.size)
