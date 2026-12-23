"""Render runs/demo_figure/otfs_ofdm_branch.drawio directly to a crisp 2x PNG.
Run: PYTHONDONTWRITEBYTECODE=1 python3 -m runs.demo_figure.render_drawio_png
"""
from pathlib import Path
import html
import re
import xml.etree.ElementTree as ET
from PIL import Image, ImageDraw, ImageFont

DRAWIO = Path("/home/legion/OTFS_FPGA_Implementation_6G/runs/demo_figure/otfs_ofdm_branch.drawio")
OUT = DRAWIO.with_suffix(".png")
SCALE = 2.0

tree = ET.parse(DRAWIO)
root = tree.getroot()
model = root.find(".//mxGraphModel")
pw = int(float(model.attrib["pageWidth"]) * SCALE)
ph = int(float(model.attrib["pageHeight"]) * SCALE)

im = Image.new("RGB", (pw, ph), (255, 255, 255))
draw = ImageDraw.Draw(im)

def parse_style(s):
    d = {}
    for part in (s or "").split(";"):
        if "=" in part:
            k, v = part.split("=", 1)
            d[k.strip()] = v.strip()
        elif part.strip():
            d[part.strip()] = "1"
    return d

def hex_rgb(h, default=(0, 0, 0)):
    if not h or h == "none":
        return None
    h = h.lstrip("#")
    if len(h) == 6:
        return tuple(int(h[i:i+2], 16) for i in (0, 2, 4))
    return default

def get_font(sz, bold=False):
    px = max(10, int(round(sz * SCALE)))
    candidates = [
        "/usr/share/fonts/truetype/liberation/LiberationSerif-Bold.ttf" if bold else "/usr/share/fonts/truetype/liberation/LiberationSerif-Regular.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSerif-Bold.ttf" if bold else "/usr/share/fonts/truetype/dejavu/DejaVuSerif.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf" if bold else "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
    ]
    for c in candidates:
        if Path(c).exists():
            return ImageFont.truetype(c, px)
    return ImageFont.load_default()

def draw_dashed_rect(bbox, col, width=2, dash=12, gap=8):
    x0, y0, x1, y1 = bbox
    segs = [((x0, y0), (x1, y0)), ((x1, y0), (x1, y1)), ((x1, y1), (x0, y1)), ((x0, y1), (x0, y0))]
    for (ax, ay), (bx, by) in segs:
        draw_dashed_seg((ax, ay), (bx, by), col, width, dash, gap)

def draw_dashed_seg(p0, p1, col, width=2, dash=12, gap=8):
    x0, y0 = p0; x1, y1 = p1
    dist = ((x1 - x0) ** 2 + (y1 - y0) ** 2) ** 0.5
    if dist == 0:
        return
    ux, uy = (x1 - x0) / dist, (y1 - y0) / dist
    s = 0.0
    while s < dist:
        e = min(s + dash, dist)
        draw.line([(x0 + ux * s, y0 + uy * s), (x0 + ux * e, y0 + uy * e)], fill=col, width=width)
        s += dash + gap

def draw_arrow_head(p_prev, p_end, col, size=12):
    x0, y0 = p_prev; x1, y1 = p_end
    dx, dy = x1 - x0, y1 - y0
    dist = (dx * dx + dy * dy) ** 0.5
    if dist == 0:
        return
    ux, uy = dx / dist, dy / dist
    px, py = -uy, ux
    tip = (x1, y1)
    l = (x1 - ux * size + px * size * 0.52, y1 - uy * size + py * size * 0.52)
    r = (x1 - ux * size - px * size * 0.52, y1 - uy * size - py * size * 0.52)
    draw.polygon([tip, l, r], fill=col)

def rect_edge_point(box, toward):
    x0, y0, x1, y1 = box
    cx, cy = (x0 + x1) / 2, (y0 + y1) / 2
    tx, ty = toward
    dx, dy = tx - cx, ty - cy
    if dx == 0 and dy == 0:
        return (cx, cy)
    if abs(dx) * (y1 - y0) > abs(dy) * (x1 - x0):
        return (x1 if dx > 0 else x0, cy)
    return (cx, y1 if dy > 0 else y0)

cells = root.findall(".//mxCell")
boxes = {}

# Pass 1: vertices
for c in cells:
    if c.attrib.get("vertex") != "1":
        continue
    g = c.find("mxGeometry")
    if g is None:
        continue
    x = float(g.attrib.get("x", 0)) * SCALE
    y = float(g.attrib.get("y", 0)) * SCALE
    w = float(g.attrib.get("width", 0)) * SCALE
    h = float(g.attrib.get("height", 0)) * SCALE
    boxes[c.attrib["id"]] = (x, y, x + w, y + h)
    st = parse_style(c.attrib.get("style", ""))
    fc = hex_rgb(st.get("fillColor", "none"))
    ec = hex_rgb(st.get("strokeColor", "#000000"))
    lw = max(1, int(round(float(st.get("strokeWidth", 1)) * SCALE)))
    rad = 0
    if st.get("rounded") == "1":
        arc = float(st.get("arcSize", 10)) / 100.0
        rad = int(min(w, h) * arc)

    if st.get("dashed") == "1":
        if fc:
            draw.rectangle((x, y, x + w, y + h), fill=fc)
        draw_dashed_rect((x, y, x + w, y + h), ec, width=lw, dash=int(12), gap=int(8))
    elif rad > 0:
        draw.rounded_rectangle((x, y, x + w, y + h), radius=rad, fill=fc, outline=ec, width=lw)
    else:
        draw.rectangle((x, y, x + w, y + h), fill=fc, outline=ec, width=lw)

    # Label text
    val = html.unescape(c.attrib.get("value", ""))
    if not val:
        continue
    tcol = hex_rgb(st.get("fontColor", "#111111"))
    fs = float(st.get("fontSize", 11))
    all_bold = st.get("fontStyle") == "1"
    lines = re.split(r"<br\s*/?>", val, flags=re.I)
    parsed_lines = []
    for ln in lines:
        is_b = all_bold or bool(re.search(r"<b>", ln, re.I))
        clean = re.sub(r"<[^>]+>", "", ln).strip()
        parsed_lines.append((clean, get_font(fs, bold=is_b)))

    # Measure total height
    line_h = []
    for txt, fnt in parsed_lines:
        bb = draw.textbbox((0, 0), txt or "Ag", font=fnt)
        line_h.append(bb[3] - bb[1] + 5)
    tot_h = sum(line_h)

    if st.get("verticalAlign") == "top":
        ty = y + float(st.get("spacingTop", 4)) * SCALE + 4
        tx_left = x + float(st.get("spacingLeft", 8)) * SCALE
        for (txt, fnt), lh in zip(parsed_lines, line_h):
            bb = draw.textbbox((0, 0), txt, font=fnt)
            draw.text((tx_left, ty - bb[1]), txt, font=fnt, fill=tcol)
            ty += lh
    else:
        ty = y + (h - tot_h) / 2
        for (txt, fnt), lh in zip(parsed_lines, line_h):
            bb = draw.textbbox((0, 0), txt, font=fnt)
            tw = bb[2] - bb[0]
            draw.text((x + (w - tw) / 2, ty - bb[1]), txt, font=fnt, fill=tcol)
            ty += lh

# Pass 2: edges
for c in cells:
    if c.attrib.get("edge") != "1":
        continue
    g = c.find("mxGeometry")
    if g is None:
        continue
    st = parse_style(c.attrib.get("style", ""))
    ec = hex_rgb(st.get("strokeColor", "#333333"))
    lw = max(1, int(round(float(st.get("strokeWidth", 1)) * SCALE)))
    is_dashed = st.get("dashed") == "1"

    mids = []
    arr_el = g.find("Array")
    if arr_el is not None:
        for p in arr_el.findall("mxPoint"):
            mids.append((float(p.attrib["x"]) * SCALE, float(p.attrib["y"]) * SCALE))

    src_id = c.attrib.get("source")
    tgt_id = c.attrib.get("target")
    sp_el = g.find("./mxPoint[@as='sourcePoint']")
    tp_el = g.find("./mxPoint[@as='targetPoint']")

    if sp_el is not None:
        p0 = (float(sp_el.attrib["x"]) * SCALE, float(sp_el.attrib["y"]) * SCALE)
    elif src_id in boxes:
        sb = boxes[src_id]
        if mids:
            mx0, my0 = mids[0]
            if sb[1] <= my0 <= sb[3]:
                p0 = (sb[2] if mx0 >= sb[2] else sb[0], my0)
            elif sb[0] <= mx0 <= sb[2]:
                p0 = (mx0, sb[3] if my0 >= sb[3] else sb[1])
            else:
                p0 = rect_edge_point(sb, (mx0, my0))
        else:
            tb = boxes[tgt_id]
            p0 = rect_edge_point(sb, ((tb[0] + tb[2]) / 2, (tb[1] + tb[3]) / 2))
    else:
        continue

    if tp_el is not None:
        p1 = (float(tp_el.attrib["x"]) * SCALE, float(tp_el.attrib["y"]) * SCALE)
    elif tgt_id in boxes:
        tb = boxes[tgt_id]
        if mids:
            mx1, my1 = mids[-1]
            if tb[1] <= my1 <= tb[3]:
                p1 = (tb[0] if mx1 <= tb[0] else tb[2], my1)
            elif tb[0] <= mx1 <= tb[2]:
                p1 = (mx1, tb[1] if my1 <= tb[1] else tb[3])
            else:
                p1 = rect_edge_point(tb, (mx1, my1))
        else:
            sb = boxes[src_id]
            p1 = rect_edge_point(tb, ((sb[0] + sb[2]) / 2, (sb[1] + sb[3]) / 2))
    else:
        continue

    # Keep straight horizontal/vertical when boxes overlap on an axis and no mids given
    if not mids and src_id in boxes and tgt_id in boxes:
        sb, tb = boxes[src_id], boxes[tgt_id]
        oy0, oy1 = max(sb[1], tb[1]), min(sb[3], tb[3])
        ox0, ox1 = max(sb[0], tb[0]), min(sb[2], tb[2])
        if oy1 - oy0 > 8 and (sb[2] < tb[0] or tb[2] < sb[0]):
            ym = (oy0 + oy1) / 2
            p0 = (sb[2] if sb[2] < tb[0] else sb[0], ym)
            p1 = (tb[0] if sb[2] < tb[0] else tb[2], ym)
        elif ox1 - ox0 > 8 and (sb[3] < tb[1] or tb[3] < sb[1]):
            xm = (ox0 + ox1) / 2
            p0 = (xm, sb[3] if sb[3] < tb[1] else sb[1])
            p1 = (xm, tb[1] if sb[3] < tb[1] else tb[3])

    pts = [p0, *mids, p1]
    for a, b in zip(pts[:-1], pts[1:]):
        if is_dashed:
            draw_dashed_seg(a, b, ec, width=lw, dash=12, gap=8)
        else:
            draw.line([a, b], fill=ec, width=lw)
    if len(pts) >= 2:
        draw_arrow_head(pts[-2], pts[-1], ec, size=10 + lw)

    val = html.unescape(c.attrib.get("value", "")).strip()
    if val:
        fnt = get_font(float(st.get("fontSize", 10)), bold=True)
        tcol = hex_rgb(st.get("fontColor", st.get("strokeColor", "#111111")))
        # Place label along the longest horizontal segment near the box
        best = max(zip(pts[:-1], pts[1:]), key=lambda s: abs(s[1][0] - s[0][0]))
        mx = (best[0][0] + best[1][0]) / 2
        my = (best[0][1] + best[1][1]) / 2
        bb = draw.textbbox((0, 0), val, font=fnt)
        tw, th = bb[2] - bb[0], bb[3] - bb[1]
        pad = 6
        draw.rectangle((mx - tw / 2 - pad, my - th / 2 - 3, mx + tw / 2 + pad, my + th / 2 + 3), fill=(255, 255, 255))
        draw.text((mx - tw / 2, my - th / 2 - bb[1]), val, font=fnt, fill=tcol)

im.save(OUT, dpi=(200, 200))
print("Saved", OUT, im.size)
