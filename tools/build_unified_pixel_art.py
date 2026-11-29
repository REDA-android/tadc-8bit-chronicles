#!/usr/bin/env python3
"""Build a 100% unified Deltarune/Gatekid3 pixel-art sprite set & 32x32 tileset."""
import os
from PIL import Image, ImageDraw

SPRITE_DIR = "/home/antigravity/tadc-native-rpg/assets/sprites"
TILE_DIR = "/home/antigravity/tadc-native-rpg/assets/tiles"
PREVIEW_DIR = "/home/antigravity/.gemini/jetski/brain/v1/default/jetski_remote_agents_3p_devbox/9e78b9d0-f17e-4abb-b5ac-15ca0608a022"

os.makedirs(SPRITE_DIR, exist_ok=True)
os.makedirs(TILE_DIR, exist_ok=True)

OUTLINE = (24, 16, 36, 255)


def normalize_user_sprite(name, target_h):
    """Snap extracted Gatekid3 PNG onto crisp pixel-art resolution (2x native pixel)."""
    path = os.path.join(SPRITE_DIR, name)
    if not os.path.exists(path):
        return
    im = Image.open(path).convert("RGBA")
    w, h = im.size
    # Quantize to crisp pixel height (no blur)
    new_h = target_h
    new_w = max(8, int(round(w * new_h / float(h))))
    small = im.resize((new_w, new_h), Image.Resampling.NEAREST)
    # Clean semi-transparent edge pixels to crisp 0 or 255 alpha
    px = small.load()
    for y in range(new_h):
        for x in range(new_w):
            r, g, b, a = px[x, y]
            px[x, y] = (r, g, b, 255) if a >= 128 else (0, 0, 0, 0)
    small.save(path, "PNG")
    print(f"Normalized {name} -> {new_w}x{new_h}")


def add_outline(img):
    """Add crisp 1px dark outline around non-transparent pixels."""
    w, h = img.size
    out = Image.new("RGBA", (w + 2, h + 2), (0, 0, 0, 0))
    out.paste(img, (1, 1))
    px = out.load()
    to_outline = []
    for y in range(h + 2):
        for x in range(w + 2):
            if px[x, y][3] == 0:
                for nx, ny in ((x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)):
                    if 0 <= nx < w + 2 and 0 <= ny < h + 2 and px[nx, ny][3] > 0:
                        to_outline.append((x, y))
                        break
    for x, y in to_outline:
        px[x, y] = OUTLINE
    return out


def make_gangle(manager=False):
    im = Image.new("RGBA", (22, 34), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    # Comedy/tragedy mask head
    d.ellipse([4, 3, 17, 15], fill=(252, 248, 244, 255))
    d.arc([5, 4, 16, 14], 180, 360, fill=(225, 220, 232, 255))
    if manager:
        # Spudsy's red fast-food manager visor
        d.rectangle([3, 1, 18, 5], fill=(220, 42, 58, 255))
        d.rectangle([2, 4, 19, 6], fill=(180, 24, 40, 255))
        d.rectangle([9, 2, 12, 4], fill=(255, 214, 70, 255))
        # Happy plastic mask eyes & big smile
        d.rectangle([7, 7, 8, 9], fill=(24, 16, 36, 255))
        d.rectangle([13, 7, 14, 9], fill=(24, 16, 36, 255))
        d.arc([7, 8, 14, 13], 15, 165, fill=(220, 42, 58, 255))
        # Red manager tie
        d.rectangle([10, 16, 11, 21], fill=(255, 214, 70, 255))
    else:
        # Sad/comedy eyes + blue tear
        d.rectangle([7, 7, 8, 9], fill=(24, 16, 36, 255))
        d.rectangle([13, 7, 14, 9], fill=(24, 16, 36, 255))
        d.rectangle([7, 10, 8, 11], fill=(92, 184, 255, 255))
        d.rectangle([13, 10, 14, 11], fill=(92, 184, 255, 255))
        d.rectangle([9, 12, 12, 12], fill=(24, 16, 36, 255))
    # Flowing red ribbon body (loops)
    red = (232, 52, 72, 255)
    red_d = (176, 28, 50, 255)
    d.rectangle([9, 16, 12, 22], fill=red)
    d.line([(6, 18), (9, 20), (12, 20), (16, 18)], fill=red, width=2)
    d.line([(4, 21), (7, 24), (10, 22)], fill=red_d, width=2)
    d.line([(17, 21), (14, 24), (11, 22)], fill=red_d, width=2)
    # Ribbon legs
    d.line([(9, 23), (7, 28), (6, 32)], fill=red, width=2)
    d.line([(12, 23), (14, 28), (15, 32)], fill=red, width=2)
    return add_outline(im)


def make_gloink_queen():
    im = Image.new("RGBA", (36, 34), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    # Golden crown
    d.polygon([(11, 8), (13, 2), (16, 6), (18, 1), (20, 6), (23, 2), (25, 8)], fill=(255, 214, 70, 255))
    d.rectangle([11, 7, 25, 10], fill=(235, 175, 42, 255))
    # Plump magenta caterpillar body
    d.ellipse([3, 16, 32, 32], fill=(184, 66, 148, 255))
    d.ellipse([6, 9, 30, 26], fill=(224, 98, 182, 255))
    d.ellipse([9, 11, 26, 20], fill=(246, 148, 212, 255))
    # Expressive big eyes
    d.ellipse([10, 12, 16, 18], fill=(255, 255, 255, 255))
    d.ellipse([19, 12, 25, 18], fill=(255, 255, 255, 255))
    d.rectangle([12, 14, 14, 16], fill=(24, 16, 36, 255))
    d.rectangle([21, 14, 23, 16], fill=(24, 16, 36, 255))
    # Wide grin & colorful belly spots
    d.rectangle([13, 20, 22, 22], fill=(120, 24, 72, 255))
    d.rectangle([15, 20, 20, 21], fill=(255, 255, 255, 255))
    d.ellipse([8, 24, 12, 28], fill=(64, 182, 255, 255))
    d.ellipse([23, 24, 27, 28], fill=(255, 214, 70, 255))
    return add_outline(im)


def make_gloink_enemy():
    im = Image.new("RGBA", (20, 18), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    # Cute chaotic geometric Gloink critter
    d.polygon([(10, 2), (17, 7), (15, 15), (5, 15), (3, 7)], fill=(255, 92, 148, 255))
    d.polygon([(10, 3), (15, 7), (13, 12), (7, 12), (5, 7)], fill=(255, 148, 186, 255))
    d.rectangle([6, 7, 8, 9], fill=(255, 255, 255, 255))
    d.rectangle([11, 7, 13, 9], fill=(255, 255, 255, 255))
    d.point((7, 8), fill=(24, 16, 36, 255))
    d.point((12, 8), fill=(24, 16, 36, 255))
    # Little stubby feet
    d.rectangle([6, 15, 8, 17], fill=(58, 162, 255, 255))
    d.rectangle([11, 15, 13, 17], fill=(255, 214, 70, 255))
    return add_outline(im)


def make_loolilalu():
    im = Image.new("RGBA", (24, 34), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    # Candy crown
    d.polygon([(8, 6), (10, 2), (12, 5), (14, 2), (16, 6)], fill=(255, 214, 70, 255))
    # Pastel pink hair + cream face
    d.ellipse([4, 6, 19, 17], fill=(255, 138, 192, 255))
    d.ellipse([6, 8, 17, 16], fill=(255, 232, 214, 255))
    d.rectangle([8, 11, 9, 13], fill=(24, 16, 36, 255))
    d.rectangle([14, 11, 15, 13], fill=(24, 16, 36, 255))
    # Frosting princess gown
    d.polygon([(7, 17), (16, 17), (21, 32), (3, 32)], fill=(255, 148, 198, 255))
    d.rectangle([6, 22, 17, 25], fill=(142, 236, 245, 255))
    d.rectangle([4, 29, 19, 32], fill=(255, 242, 248, 255))
    return add_outline(im)


def make_ghost_baron():
    im = Image.new("RGBA", (26, 36), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    # Victorian top hat
    d.rectangle([7, 2, 18, 9], fill=(40, 56, 98, 255))
    d.rectangle([4, 8, 21, 10], fill=(32, 44, 82, 255))
    d.rectangle([7, 7, 18, 8], fill=(120, 238, 255, 255))
    # Spectral glowing head
    d.ellipse([6, 10, 19, 20], fill=(116, 228, 255, 255))
    d.rectangle([9, 13, 10, 15], fill=(255, 255, 255, 255))
    d.rectangle([15, 13, 16, 15], fill=(255, 255, 255, 255))
    # Mustache
    d.rectangle([8, 17, 17, 18], fill=(210, 248, 255, 255))
    # Floating spectral coat & wispy tail
    d.polygon([(5, 20), (20, 20), (23, 32), (17, 30), (13, 34), (8, 30), (3, 32)], fill=(68, 156, 222, 255))
    d.rectangle([11, 21, 14, 28], fill=(255, 214, 70, 255))
    return add_outline(im)


def make_chest(opened=False):
    im = Image.new("RGBA", (24, 20), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    # Wooden chest body
    d.rectangle([2, 8, 21, 18], fill=(168, 96, 44, 255))
    d.rectangle([2, 8, 21, 10], fill=(255, 209, 102, 255))
    if not opened:
        d.rectangle([2, 3, 21, 8], fill=(198, 118, 56, 255))
        d.rectangle([9, 7, 14, 12], fill=(255, 224, 92, 255))
        d.rectangle([11, 9, 12, 10], fill=(24, 16, 36, 255))
    else:
        d.rectangle([2, 1, 21, 6], fill=(120, 62, 28, 255))
        d.rectangle([4, 6, 19, 9], fill=(42, 22, 18, 255))
        d.rectangle([9, 6, 14, 9], fill=(255, 238, 120, 255))
    return add_outline(im)


def make_save_star():
    im = Image.new("RGBA", (18, 18), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    d.polygon([(9, 1), (11, 7), (17, 9), (11, 11), (9, 17), (7, 11), (1, 9), (7, 7)], fill=(255, 232, 76, 255))
    d.rectangle([7, 7, 11, 11], fill=(255, 255, 235, 255))
    return add_outline(im)


def build_tileset():
    """Build a crisp 32x32 Deltarune-style pixel-art tileset (16 cols x 4 rows = 512x128)."""
    T = 32
    cols, rows = 16, 4
    ts = Image.new("RGBA", (cols * T, rows * T), (0, 0, 0, 0))

    def tile(idx):
        cx = (idx % cols) * T
        cy = (idx // cols) * T
        sub = Image.new("RGBA", (T, T), (0, 0, 0, 255))
        return sub, ImageDraw.Draw(sub), cx, cy

    def put(sub, cx, cy):
        ts.paste(sub, (cx, cy))

    # --- ROW 0: CIRCUS TENT (0..7) & HALLWAY (8..15) ---
    # 0: Circus floor A (warm cream/blue checkered)
    s, d, cx, cy = tile(0)
    d.rectangle([0, 0, 31, 31], fill=(64, 46, 98))
    d.rectangle([0, 0, 15, 15], fill=(76, 56, 114))
    d.rectangle([16, 16, 31, 31], fill=(76, 56, 114))
    d.rectangle([0, 0, 31, 31], outline=(48, 34, 78))
    put(s, cx, cy)

    # 1: Circus floor B (accent gold-trimmed tile)
    s, d, cx, cy = tile(1)
    d.rectangle([0, 0, 31, 31], fill=(56, 40, 88))
    d.rectangle([4, 4, 27, 27], fill=(68, 50, 104), outline=(92, 70, 138))
    put(s, cx, cy)

    # 2: Royal red circus carpet (center)
    s, d, cx, cy = tile(2)
    d.rectangle([0, 0, 31, 31], fill=(182, 28, 56))
    d.rectangle([2, 0, 4, 31], fill=(245, 198, 78))
    d.rectangle([27, 0, 29, 31], fill=(245, 198, 78))
    d.polygon([(16, 8), (22, 16), (16, 24), (10, 16)], fill=(154, 20, 46))
    put(s, cx, cy)

    # 3: Circus Tent striped wall (SOLID)
    s, d, cx, cy = tile(3)
    for x in range(0, 32, 8):
        col = (212, 42, 62) if (x // 8) % 2 == 0 else (246, 204, 88)
        d.rectangle([x, 0, x + 7, 25], fill=col)
    d.rectangle([0, 26, 31, 31], fill=(112, 24, 42))
    d.line([(0, 26), (31, 26)], fill=(255, 224, 110))
    d.line([(0, 31), (31, 31)], fill=(24, 16, 36))
    put(s, cx, cy)

    # 4: Circus Wooden Stage floor
    s, d, cx, cy = tile(4)
    d.rectangle([0, 0, 31, 31], fill=(164, 96, 52))
    for y in range(0, 32, 8):
        d.line([(0, y), (31, y)], fill=(116, 62, 32))
    d.rectangle([0, 28, 31, 31], fill=(245, 198, 78))
    put(s, cx, cy)

    # 5: Colorful Toy Block Obstacle (SOLID)
    s, d, cx, cy = tile(5)
    d.rectangle([0, 0, 31, 31], fill=(64, 46, 98))
    d.rectangle([3, 3, 28, 28], fill=(58, 152, 238), outline=(24, 16, 36))
    d.rectangle([6, 6, 25, 23], fill=(92, 186, 255), outline=(42, 112, 196))
    d.rectangle([10, 10, 21, 19], fill=(255, 214, 70), outline=(24, 16, 36))
    put(s, cx, cy)

    # 6: Red Toy Block Obstacle (SOLID)
    s, d, cx, cy = tile(6)
    d.rectangle([0, 0, 31, 31], fill=(64, 46, 98))
    d.rectangle([3, 3, 28, 28], fill=(230, 58, 78), outline=(24, 16, 36))
    d.rectangle([6, 6, 25, 23], fill=(252, 102, 118), outline=(172, 30, 48))
    d.polygon([(16, 9), (22, 20), (10, 20)], fill=(255, 224, 92), outline=(24, 16, 36))
    put(s, cx, cy)

    # 7: Pillow Fort Wall (SOLID)
    s, d, cx, cy = tile(7)
    d.rectangle([0, 0, 31, 31], fill=(64, 46, 98))
    d.rounded_rectangle([2, 4, 29, 28], radius=6, fill=(138, 104, 198), outline=(24, 16, 36))
    d.rounded_rectangle([5, 7, 26, 22], radius=4, fill=(172, 138, 226))
    d.line([(6, 25), (25, 25)], fill=(233, 216, 166))
    put(s, cx, cy)

    # 8: Hallway purple patterned carpet
    s, d, cx, cy = tile(8)
    d.rectangle([0, 0, 31, 31], fill=(72, 34, 96))
    d.rectangle([4, 4, 27, 27], outline=(98, 48, 128))
    d.point((16, 16), fill=(192, 102, 212))
    d.rectangle([14, 14, 17, 17], fill=(116, 56, 148))
    put(s, cx, cy)

    # 9: Hallway ornate wall (SOLID)
    s, d, cx, cy = tile(9)
    d.rectangle([0, 0, 31, 31], fill=(56, 30, 78))
    d.rectangle([0, 20, 31, 31], fill=(92, 52, 38))
    d.line([(0, 20), (31, 20)], fill=(232, 188, 84))
    d.line([(0, 31), (31, 31)], fill=(24, 16, 36))
    put(s, cx, cy)

    # 10: Character Bedroom Door (SOLID)
    s, d, cx, cy = tile(10)
    d.rectangle([0, 0, 31, 31], fill=(56, 30, 78))
    d.rectangle([4, 2, 27, 31], fill=(142, 74, 52), outline=(24, 16, 36))
    d.rectangle([7, 5, 24, 28], fill=(176, 98, 66), outline=(255, 209, 102))
    d.rectangle([21, 16, 23, 18], fill=(255, 224, 92))
    put(s, cx, cy)

    # 11: Hallway puzzle switch OFF
    s, d, cx, cy = tile(11)
    d.rectangle([0, 0, 31, 31], fill=(72, 34, 96))
    d.rectangle([4, 4, 27, 27], fill=(240, 176, 44), outline=(24, 16, 36))
    d.rectangle([8, 8, 23, 23], fill=(255, 214, 92))
    put(s, cx, cy)

    # 12: Hallway puzzle switch ON
    s, d, cx, cy = tile(12)
    d.rectangle([0, 0, 31, 31], fill=(72, 34, 96))
    d.rectangle([4, 4, 27, 27], fill=(42, 204, 168), outline=(24, 16, 36))
    d.rectangle([8, 8, 23, 23], fill=(116, 246, 214))
    put(s, cx, cy)

    # --- ROW 1: GLOINK LAIR (16..19), ABSTRACT RIFT (20..23), CANDY KINGDOM (24..27) ---
    # 16: Gloink cavern floor
    s, d, cx, cy = tile(16)
    d.rectangle([0, 0, 31, 31], fill=(82, 36, 92))
    d.rectangle([0, 0, 15, 15], fill=(96, 44, 108))
    d.rectangle([16, 16, 31, 31], fill=(96, 44, 108))
    d.rectangle([0, 0, 31, 31], outline=(62, 26, 72))
    put(s, cx, cy)

    # 17: Gloink cavern crystal wall (SOLID)
    s, d, cx, cy = tile(17)
    d.rectangle([0, 0, 31, 31], fill=(48, 20, 62))
    d.polygon([(4, 28), (10, 6), (18, 28)], fill=(0, 212, 232), outline=(24, 16, 36))
    d.polygon([(16, 28), (24, 10), (30, 28)], fill=(255, 86, 162), outline=(24, 16, 36))
    d.line([(0, 31), (31, 31)], fill=(24, 16, 36))
    put(s, cx, cy)

    # 20: Abstract Rift void floor
    s, d, cx, cy = tile(20)
    d.rectangle([0, 0, 31, 31], fill=(22, 12, 38))
    d.rectangle([2, 2, 29, 29], outline=(46, 22, 76))
    d.rectangle([12, 12, 19, 19], fill=(32, 16, 54))
    put(s, cx, cy)

    # 21: Abstract Rift glitch wall (SOLID)
    s, d, cx, cy = tile(21)
    d.rectangle([0, 0, 31, 31], fill=(12, 6, 22))
    d.rectangle([3, 3, 28, 28], fill=(36, 12, 58), outline=(0, 245, 212))
    d.rectangle([8, 10, 24, 15], fill=(255, 42, 133))
    d.rectangle([6, 20, 20, 23], fill=(255, 234, 0))
    put(s, cx, cy)

    # 24: Candy Canyon caramel path floor
    s, d, cx, cy = tile(24)
    d.rectangle([0, 0, 31, 31], fill=(238, 178, 132))
    d.rectangle([0, 0, 15, 15], fill=(248, 196, 152))
    d.rectangle([16, 16, 31, 31], fill=(248, 196, 152))
    d.rectangle([0, 0, 31, 31], outline=(212, 148, 104))
    put(s, cx, cy)

    # 25: Candy Frosting Cliff Wall (SOLID)
    s, d, cx, cy = tile(25)
    d.rectangle([0, 0, 31, 31], fill=(208, 124, 84))
    d.rectangle([0, 0, 31, 14], fill=(255, 148, 196))
    for x in range(2, 30, 8):
        d.ellipse([x, 10, x + 6, 18], fill=(255, 148, 196))
    d.rectangle([6, 4, 10, 6], fill=(142, 236, 245))
    d.rectangle([20, 6, 24, 8], fill=(255, 224, 92))
    d.line([(0, 31), (31, 31)], fill=(24, 16, 36))
    put(s, cx, cy)

    # 26: Maple Syrup River (SOLID)
    s, d, cx, cy = tile(26)
    d.rectangle([0, 0, 31, 31], fill=(228, 144, 28))
    d.line([(4, 8), (18, 8)], fill=(255, 204, 84), width=2)
    d.line([(12, 22), (27, 22)], fill=(255, 204, 84), width=2)
    put(s, cx, cy)

    # 27: Candy Bridge over syrup (WALKABLE)
    s, d, cx, cy = tile(27)
    d.rectangle([0, 0, 31, 31], fill=(228, 144, 28))
    d.rectangle([0, 3, 31, 28], fill=(192, 118, 68), outline=(24, 16, 36))
    for x in range(0, 32, 8):
        d.line([(x, 4), (x, 27)], fill=(138, 76, 40))
    put(s, cx, cy)

    # --- ROW 2: MILDENHALL MANOR (32..35) & SPUDSY'S FAST-FOOD (36..41) ---
    # 32: Manor dark oak floorboards
    s, d, cx, cy = tile(32)
    d.rectangle([0, 0, 31, 31], fill=(42, 32, 48))
    for y in range(0, 32, 8):
        d.line([(0, y), (31, y)], fill=(28, 20, 34))
    d.line([(16, 0), (16, 8)], fill=(28, 20, 34))
    d.line([(8, 16), (8, 24)], fill=(28, 20, 34))
    put(s, cx, cy)

    # 33: Manor crimson runner rug
    s, d, cx, cy = tile(33)
    d.rectangle([0, 0, 31, 31], fill=(116, 22, 42))
    d.rectangle([2, 0, 3, 31], fill=(214, 168, 72))
    d.rectangle([28, 0, 29, 31], fill=(214, 168, 72))
    put(s, cx, cy)

    # 34: Manor haunted stone wall (SOLID)
    s, d, cx, cy = tile(34)
    d.rectangle([0, 0, 31, 31], fill=(54, 34, 62))
    d.rectangle([0, 18, 31, 31], fill=(38, 24, 44))
    d.rectangle([8, 4, 23, 15], fill=(78, 52, 88), outline=(182, 146, 68))
    d.line([(0, 31), (31, 31)], fill=(16, 10, 22))
    put(s, cx, cy)

    # 36: Spudsy's black & white checkered diner floor
    s, d, cx, cy = tile(36)
    d.rectangle([0, 0, 31, 31], fill=(238, 234, 242))
    d.rectangle([0, 0, 15, 15], fill=(44, 40, 56))
    d.rectangle([16, 16, 31, 31], fill=(44, 40, 56))
    put(s, cx, cy)

    # 37: Spudsy's diner tiled wall (SOLID)
    s, d, cx, cy = tile(37)
    d.rectangle([0, 0, 31, 31], fill=(122, 206, 212))
    d.rectangle([0, 18, 31, 22], fill=(232, 58, 76))
    d.rectangle([0, 23, 31, 31], fill=(242, 236, 226))
    d.line([(0, 31), (31, 31)], fill=(24, 16, 36))
    put(s, cx, cy)

    # 38: Spudsy's Chrome Kitchen Counter (SOLID)
    s, d, cx, cy = tile(38)
    d.rectangle([0, 0, 31, 31], fill=(184, 196, 212))
    d.rectangle([0, 0, 31, 10], fill=(232, 240, 248))
    d.rectangle([0, 11, 31, 14], fill=(232, 58, 76))
    d.rectangle([2, 16, 29, 29], fill=(138, 150, 168), outline=(24, 16, 36))
    put(s, cx, cy)

    # 39: Spudsy's Red Diner Booth Table (SOLID)
    s, d, cx, cy = tile(39)
    d.rectangle([0, 0, 31, 31], fill=(238, 234, 242))
    d.rectangle([0, 0, 15, 15], fill=(44, 40, 56))
    d.rectangle([16, 16, 31, 31], fill=(44, 40, 56))
    d.rounded_rectangle([3, 3, 28, 28], radius=4, fill=(218, 46, 66), outline=(24, 16, 36))
    d.rectangle([8, 7, 23, 24], fill=(116, 218, 208), outline=(24, 16, 36))
    put(s, cx, cy)

    # 40: Glowing Portal Tile (WALKABLE)
    s, d, cx, cy = tile(40)
    d.rectangle([0, 0, 31, 31], fill=(28, 16, 48))
    d.rectangle([2, 2, 29, 29], fill=(42, 196, 182), outline=(255, 232, 102))
    d.rectangle([8, 8, 23, 23], fill=(132, 248, 236))
    put(s, cx, cy)

    out_path = os.path.join(TILE_DIR, "tileset.png")
    ts.save(out_path, "PNG")
    print("Saved unified tileset:", out_path, ts.size)
    return ts


# 1. Normalize all 11 user sprites to unified crisp Deltarune pixel height
user_targets = [
    ("pomni.png", 34),
    ("jax.png", 44),
    ("ragatha.png", 40),
    ("kinger.png", 46),
    ("kinger_lucid.png", 46),
    ("zooble.png", 42),
    ("caine.png", 42),
    ("bubble.png", 28),
    ("kaufmo_abstract.png", 64),
    ("gummigoo.png", 42),
    ("disappearing_guy.png", 42),
]
for fname, th in user_targets:
    normalize_user_sprite(fname, th)

# 2. Generate matching thick-outlined pixel-art sprites for ALL remaining characters/objects
generated = {
    "gangle.png": make_gangle(False),
    "manager_gangle.png": make_gangle(True),
    "gloink_queen.png": make_gloink_queen(),
    "gloink_enemy.png": make_gloink_enemy(),
    "loolilalu.png": make_loolilalu(),
    "ghost_baron.png": make_ghost_baron(),
    "chest_closed.png": make_chest(False),
    "chest_open.png": make_chest(True),
    "save_star.png": make_save_star(),
}
for fname, img in generated.items():
    img.save(os.path.join(SPRITE_DIR, fname), "PNG")
    print(f"Generated matching pixel sprite {fname}: {img.size[0]}x{img.size[1]}")

# 3. Build unified 32x32 pixel-art tileset
ts = build_tileset()
ts.resize((ts.width * 2, ts.height * 2), Image.Resampling.NEAREST).save(
    os.path.join(PREVIEW_DIR, "v2_tileset_preview.png"), "PNG"
)
print("Done!")
