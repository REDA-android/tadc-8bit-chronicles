#!/usr/bin/env python3
"""Extract transparent pixel-art sprites from Gatekid3 pink-background frames."""
import os
from collections import deque
from PIL import Image, ImageDraw

SRC_DIR = "/home/antigravity"
OUT_DIR = "/home/antigravity/tadc-native-rpg/assets/sprites"
PREVIEW_PATH = "/home/antigravity/.gemini/jetski/brain/v1/default/jetski_remote_agents_3p_devbox/9e78b9d0-f17e-4abb-b5ac-15ca0608a022/extracted_sprites_preview.png"

os.makedirs(OUT_DIR, exist_ok=True)


def is_pink_bg(r, g, b):
    """Detect the pink/salmon background & geometric pink shapes (plus floor)."""
    # Main pink bg is roughly (235..255, 130..175, 150..185)
    # Darker pink shapes are roughly (210..245, 105..155, 125..170)
    # Kaufmo's muted dusty pink bg is roughly (190..225, 135..170, 150..180)
    # Floor maroon line is roughly (145..200, 60..105, 80..120)
    if r > 175 and r > g + 35 and r > b + 20 and abs(g - b) < 42 and g > 85 and b > 100:
        return True
    # Also catch muted dusty pink in Kaufmo (image_5)
    if r > 165 and r > g + 25 and r > b + 15 and g > 110 and b > 120 and b >= g - 5:
        return True
    return False


def is_floor_line(r, g, b):
    """Detect the horizontal dark-pink floor bar."""
    return (130 <= r <= 205 and 55 <= g <= 115 and 70 <= b <= 130 and r > g + 45)


def extract_sprite(src_path, out_name, crop_box=None, remove_inner_pink=True, trim_bottom_floor=True):
    img = Image.open(src_path).convert("RGBA")
    if crop_box:
        img = img.crop(crop_box)
    w, h = img.size
    px = img.load()

    # 1. Detect horizontal floor line in lower 35% of image and crop everything at/below it
    floor_y = h
    if trim_bottom_floor:
        for y in range(int(h * 0.55), h):
            floor_hits = 0
            for x in range(w):
                r, g, b, _ = px[x, y]
                if is_floor_line(r, g, b):
                    floor_hits += 1
            if floor_hits > w * 0.45:
                floor_y = max(1, y - 2)
                break
        if floor_y < h:
            img = img.crop((0, 0, w, floor_y))
            w, h = img.size
            px = img.load()

    # 2. Flood-fill from all border pixels through pink background pixels
    visited = [[False] * w for _ in range(h)]
    q = deque()
    for x in range(w):
        for y in (0, h - 1):
            r, g, b, _ = px[x, y]
            if is_pink_bg(r, g, b) or is_floor_line(r, g, b):
                visited[y][x] = True
                q.append((x, y))
    for y in range(h):
        for x in (0, w - 1):
            if not visited[y][x]:
                r, g, b, _ = px[x, y]
                if is_pink_bg(r, g, b) or is_floor_line(r, g, b):
                    visited[y][x] = True
                    q.append((x, y))

    while q:
        x, y = q.popleft()
        px[x, y] = (0, 0, 0, 0)
        for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
            if 0 <= nx < w and 0 <= ny < h and not visited[ny][nx]:
                r, g, b, _ = px[nx, ny]
                if is_pink_bg(r, g, b) or is_floor_line(r, g, b):
                    visited[ny][nx] = True
                    q.append((nx, ny))

    # 3. Optionally remove enclosed pink holes (between legs, arms, etc.)
    if remove_inner_pink:
        for y in range(h):
            for x in range(w):
                r, g, b, a = px[x, y]
                if a > 0 and is_pink_bg(r, g, b):
                    if 215 <= r <= 255 and 120 <= g <= 168 and 138 <= b <= 182 and (b - g) <= 24:
                        px[x, y] = (0, 0, 0, 0)

    # 4. De-fringe 1px anti-aliased pink halo adjacent to transparent pixels
    to_clear = []
    for y in range(h):
        for x in range(w):
            r, g, b, a = px[x, y]
            if a > 0 and is_pink_bg(r, g, b):
                for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
                    if 0 <= nx < w and 0 <= ny < h and px[nx, ny][3] == 0:
                        to_clear.append((x, y))
                        break
    for x, y in to_clear:
        px[x, y] = (0, 0, 0, 0)

    # 5. Auto-crop to non-transparent bounding box
    bbox = img.getbbox()
    if bbox:
        img = img.crop(bbox)

    out_path = os.path.join(OUT_DIR, out_name)
    img.save(out_path, "PNG")
    print(f"Saved {out_name}: {img.size[0]}x{img.size[1]}")
    return out_name, img


jobs = [
    ("image_8.png", "pomni.png", None, False, True),
    ("image_4.png", "jax.png", None, False, True),
    ("image_13.png", "ragatha.png", None, False, True),
    ("image_3.png", "kinger.png", None, False, True),
    ("image_11.png", "kinger_lucid.png", None, False, True),
    ("image_2.png", "zooble.png", None, False, True),
    ("image_9.png", "caine.png", None, True, False),
    ("image_5.png", "kaufmo_abstract.png", None, False, True),
    ("image_12.png", "gummigoo.png", None, True, True),
    ("image_6.png", "disappearing_guy.png", None, True, True),
]

results = []
for src, out_name, crop_box, inner, floor in jobs:
    path = os.path.join(SRC_DIR, src)
    if os.path.exists(path):
        results.append(extract_sprite(path, out_name, crop_box, inner, floor))

# Also extract Bubble from the right half of image_10.png
img10_path = os.path.join(SRC_DIR, "image_10.png")
if os.path.exists(img10_path):
    im10 = Image.open(img10_path)
    w10, h10 = im10.size
    results.append(extract_sprite(img10_path, "bubble.png", (int(w10 * 0.48), 0, w10, h10), True, True))

# Build contact sheet preview on dark checkerboard
cols = 4
cell_w, cell_h = 220, 220
rows = (len(results) + cols - 1) // cols
sheet = Image.new("RGBA", (cols * cell_w, rows * cell_h), (24, 20, 40, 255))
draw = ImageDraw.Draw(sheet)

for y in range(0, rows * cell_h, 16):
    for x in range(0, cols * cell_w, 16):
        if ((x // 16) + (y // 16)) % 2 == 0:
            draw.rectangle([x, y, x + 15, y + 15], fill=(34, 30, 54, 255))

for idx, (name, sp) in enumerate(results):
    r_idx = idx // cols
    c_idx = idx % cols
    ox = c_idx * cell_w
    oy = r_idx * cell_h
    # Fit sprite inside 180x170
    sw, sh = sp.size
    scale = min(180 / max(1, sw), 170 / max(1, sh))
    nw, nh = max(1, int(sw * scale)), max(1, int(sh * scale))
    sp_res = sp.resize((nw, nh), Image.Resampling.NEAREST)
    sheet.paste(sp_res, (ox + (cell_w - nw) // 2, oy + 12 + (170 - nh) // 2), sp_res)
    draw.rectangle([ox, oy, ox + cell_w - 1, oy + cell_h - 1], outline=(100, 90, 140, 255))
    draw.text((ox + 10, oy + cell_h - 22), f"{name} ({sw}x{sh})", fill=(255, 220, 120, 255))

sheet.save(PREVIEW_PATH, "PNG")
print("Saved preview:", PREVIEW_PATH)
