#!/usr/bin/env python3
"""V5 fix after screenshot comparison: wider/real proportions, brighter suit
colors, bigger patches, grid arrangement like reference (2 rows players,
guards + front man in front). Original faces, style-matched details.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from generate_v4_detailed import (add_player_details, add_guard_details,
    add_frontman_details, add_glasses, add_hair_style, variants)
from generate_realistic_v2 import human
from generate_characters import BLACK, SKIN2, TEAL, TEAL_D, PINK, PINK_D, WHITE
import make_glb

HERE = os.path.dirname(os.path.abspath(__file__))
GREEN = (0.015, 0.42, 0.30)      # deep tracksuit green, brighter in render
GREEN_D = (0.01, 0.30, 0.22)
PINK_B = (0.95, 0.16, 0.38)
PINK_BD = (0.75, 0.10, 0.30)

def widen(b, fx=1.42, fy=1.28, fz=0.97):
    b.verts = [(x*fx, y*fy, z*fz) for (x, y, z) in b.verts]
    return b

chars = []
for num, vote, kw, style, glasses in variants:
    b = human(f"V5_Player_{num}", TEAL, TEAL_D, **kw)
    b.materials["Suit"]=GREEN; b.materials["SuitDark"]=GREEN_D; b.materials["Shoes"]=WHITE
    add_player_details(b, num, vote)
    if style:
        add_hair_style(b, style, (0.45, 0.15, 0.75) if style == "purple_spiky" else (0.08, 0.05, 0.04))
    if glasses:
        add_glasses(b)
    chars.append(widen(b))

for name, sym in (("V5_Guard_Circle", "circle"), ("V5_Guard_Triangle", "triangle"),
                  ("V5_Guard_Square", "square")):
    b = human(name, PINK, PINK_D, mask=True, symbol=sym)
    b.materials["Suit"]=PINK_B; b.materials["SuitDark"]=PINK_BD
    add_guard_details(b)
    chars.append(widen(b, 1.35, 1.25))

b = human("V5_FrontMan", BLACK, BLACK, mask=True, mask_color=(0.10, 0.10, 0.12), coat=True)
add_frontman_details(b)
chars.append(widen(b, 1.30, 1.22))

for c in chars:
    path, nv, nf = c.save()
    print(os.path.basename(path), nv, "verts", nf, "faces")

# arrangement: players 2 rows of 8 (like reference grid), guards+frontman front
sources = []
for i, c in enumerate(chars[:16]):
    row, col = divmod(i, 8)
    sources.append((os.path.join(HERE, c.name + ".obj"),
                    (col * 1.15, row * 1.6), c.name + "_"))
front = chars[16:]
for i, c in enumerate(front):
    # front man center, guards beside him, in front of players (y = -2.2)
    x = [0.0, 7.0, 3.5, 3.5][i] if i < 4 else i * 1.5
    # order: circle, triangle, square, frontman -> place frontman center
    xs = [1.2, 5.8, 7.0, 3.5]
    sources.append((os.path.join(HERE, c.name + ".obj"),
                    (xs[i], -2.4), c.name + "_"))
make_glb.build_glb(sources, os.path.join(HERE, "AllCharacters_Fixed_v5.glb"))
