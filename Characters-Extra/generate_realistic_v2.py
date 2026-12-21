#!/usr/bin/env python3
"""V2 smoother, more human-like low-poly characters -> OBJ, then GLB via make_glb.
Rounded ellipsoid/frustum body parts, face features, hair, layered clothes.
Still stylized low-poly (not film/MetaHuman), but far more human than blocky v1.
"""
import math, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from generate_characters import ObjBuilder, SKIN, SKIN2, TEAL, TEAL_D, PINK, PINK_D, BLACK, WHITE, HAIR, GREY, GOLD, NAVY, ORANGE, YELLOW
import make_glb

# --- extend ObjBuilder with smooth shapes ---
def ellipsoid(self, group, mat, cx, cy, cz, rx, ry, rz, seg=14, rings=10):
    base = len(self.verts)
    for r in range(rings + 1):
        phi = math.pi * r / rings
        for s in range(seg):
            th = 2 * math.pi * s / seg
            self.verts.append((cx + rx*math.sin(phi)*math.cos(th),
                               cy + ry*math.sin(phi)*math.sin(th),
                               cz + rz*math.cos(phi)))
    for r in range(rings):
        for s in range(seg):
            a = base + r*seg + s + 1
            b = base + r*seg + (s+1) % seg + 1
            c = base + (r+1)*seg + (s+1) % seg + 1
            d = base + (r+1)*seg + s + 1
            self.faces.append((mat, group, [a, b, c, d]))

def frustum(self, group, mat, cx, cy, z0, z1, r0, r1, ry_scale=0.72, seg=14):
    base = len(self.verts)
    for (z, r) in ((z0, r0), (z1, r1)):
        for s in range(seg):
            th = 2 * math.pi * s / seg
            self.verts.append((cx + r*math.cos(th), cy + r*ry_scale*math.sin(th), z))
    for s in range(seg):
        a = base + s + 1; b = base + (s+1) % seg + 1
        c = base + seg + (s+1) % seg + 1; d = base + seg + s + 1
        self.faces.append((mat, group, [a, b, c, d]))
    self.faces.append((mat, group, [base+seg+s+1 for s in range(seg)]))
    self.faces.append((mat, group, [base+s+1 for s in reversed(range(seg))]))

ObjBuilder.ellipsoid = ellipsoid
ObjBuilder.frustum = frustum

def human(name, suit, suit_dark, skin=SKIN, hair=HAIR, female=False, old=False,
          mask=None, mask_color=BLACK, symbol=None, coat=False, scale=1.0, dress=False):
    b = ObjBuilder(name)
    m_suit=b.mat("Suit",suit); m_dark=b.mat("SuitDark",suit_dark)
    m_skin=b.mat("Skin",skin); m_hair=b.mat("Hair",GREY if old else hair)
    m_white=b.mat("White",WHITE); m_black=b.mat("Black",BLACK)
    m_shoe=b.mat("Shoes",WHITE if suit==TEAL else BLACK)
    m_lip=b.mat("Lips",(0.65,0.30,0.28))
    s=scale
    sh = (0.20 if female else 0.23)*s  # shoulder half width
    # legs: thigh + shin (tapered)
    for side,x in (("L",-0.10*s),("R",0.10*s)):
        leg_mat = m_skin if dress else m_suit
        b.frustum(f"Thigh_{side}", leg_mat, x,0, 0.48*s,0.92*s, 0.075*s,0.095*s)
        b.frustum(f"Shin_{side}", leg_mat, x,0, 0.10*s,0.50*s, 0.055*s,0.075*s)
        if dress:
            b.frustum(f"Sock_{side}", m_white, x,0, 0.08*s,0.30*s, 0.06*s,0.065*s)
        if suit==TEAL:
            b.box(f"LegStripe_{side}", m_white, x+(0.085*s if side=="R" else -0.085*s),0,0.5*s,0.025*s,0.05*s,0.8*s)
        b.ellipsoid(f"Shoe_{side}", m_shoe, x,-0.05*s,0.055*s, 0.07*s,0.15*s,0.055*s)
    # hips + torso (tapered, chest wider than waist)
    if dress:
        b.frustum("DressSkirt", b.mat("DressOrange",ORANGE), 0,0, 0.72*s,1.22*s, 0.36*s,0.19*s, ry_scale=0.8, seg=18)
        b.frustum("Torso", m_white, 0,0, 1.18*s,1.52*s, 0.17*s,sh, ry_scale=0.68)
    else:
        b.frustum("Hips", m_suit, 0,0, 0.82*s,1.02*s, 0.185*s,0.17*s, ry_scale=0.7)
        b.frustum("Torso", m_suit, 0,0, 1.00*s,1.52*s, 0.165*s,sh, ry_scale=0.66)
        b.box("Zipper", m_white if suit==TEAL else m_dark, 0,-0.145*s,1.26*s,0.03*s,0.02*s,0.5*s)
        if coat:
            b.frustum("CoatSkirt", m_suit, 0,0.01*s, 0.55*s,1.05*s, 0.26*s,0.20*s, ry_scale=0.75)
    # shoulders + arms (upper + forearm + hand with fingers hint)
    for side,x in (("L",-sh),("R",sh)):
        b.ellipsoid(f"Shoulder_{side}", m_white if dress else m_suit, x,0,1.48*s, 0.085*s,0.085*s,0.09*s)
        ax = x + (0.05*s if side=="R" else -0.05*s)
        arm_mat = m_white if dress else m_suit
        b.frustum(f"UpperArm_{side}", arm_mat, ax,0, 1.08*s,1.46*s, 0.055*s,0.07*s, ry_scale=0.9)
        b.frustum(f"Forearm_{side}", arm_mat, ax,0, 0.78*s,1.10*s, 0.045*s,0.055*s, ry_scale=0.9)
        if suit==TEAL:
            b.box(f"ArmStripe_{side}", m_white, ax+(0.06*s if side=="R" else -0.06*s),0,1.12*s,0.02*s,0.04*s,0.62*s)
        b.ellipsoid(f"Hand_{side}", m_skin, ax,0,0.70*s, 0.045*s,0.035*s,0.09*s)
    # neck + head (rounded, jaw taper via second ellipsoid)
    b.cylinder("Neck", m_skin, 0,0,1.56*s, 0.055*s,0.14*s, seg=12)
    b.ellipsoid("Head", m_skin, 0,0,1.76*s, 0.115*s,0.105*s,0.145*s, seg=18, rings=14)
    b.ellipsoid("Jaw", m_skin, 0,-0.015*s,1.65*s, 0.09*s,0.085*s,0.08*s, seg=14, rings=10)
    if mask:
        m_mask=b.mat("Mask",mask_color)
        b.ellipsoid("Mask", m_mask, 0,-0.045*s,1.76*s, 0.12*s,0.09*s,0.15*s, seg=18, rings=14)
        b.ellipsoid("Hood", m_suit, 0,0.05*s,1.80*s, 0.15*s,0.11*s,0.17*s, seg=16, rings=12)
        if symbol=="circle":
            b.box("Symbol_Top", m_white, 0,-0.135*s,1.90*s,0.13*s,0.015*s,0.025*s)
            b.box("Symbol_Bottom", m_white, 0,-0.135*s,1.76*s,0.13*s,0.015*s,0.025*s)
            b.box("Symbol_Left", m_white, -0.065*s,-0.13*s,1.83*s,0.025*s,0.015*s,0.14*s)
            b.box("Symbol_Right", m_white, 0.065*s,-0.13*s,1.83*s,0.025*s,0.015*s,0.14*s)
        elif symbol=="triangle":
            b.box("Symbol_Triangle", m_white, 0,-0.135*s,1.84*s,0.13*s,0.015*s,0.13*s)
        elif symbol=="square":
            b.box("Symbol_Square", m_white, 0,-0.135*s,1.84*s,0.14*s,0.015*s,0.14*s)
            b.box("Symbol_SquareHole", m_mask, 0,-0.145*s,1.84*s,0.08*s,0.015*s,0.08*s)
    else:
        # face: eyes, brows, nose, mouth, ears
        for side,x in (("L",-0.045*s),("R",0.045*s)):
            b.ellipsoid(f"Eye_{side}", m_black, x,-0.10*s,1.80*s, 0.016*s,0.012*s,0.014*s, seg=10, rings=8)
            b.box(f"Brow_{side}", m_hair, x,-0.105*s,1.845*s,0.045*s,0.012*s,0.012*s)
            b.ellipsoid(f"Ear_{side}", m_skin, x*2.45,0,1.76*s, 0.02*s,0.03*s,0.045*s, seg=10, rings=8)
        b.ellipsoid("Nose", m_skin, 0,-0.115*s,1.74*s, 0.022*s,0.03*s,0.04*s, seg=10, rings=8)
        b.box("Mouth", m_lip, 0,-0.095*s,1.665*s,0.055*s,0.015*s,0.014*s)
        # hair cap + back
        b.ellipsoid("Hair_Top", m_hair, 0,0.025*s,1.845*s, 0.125*s,0.11*s,0.105*s, seg=18, rings=12)
        if female or dress:
            b.ellipsoid("Hair_Back", m_hair, 0,0.09*s,1.62*s, 0.13*s,0.06*s,0.30*s, seg=14, rings=12)
            if dress:
                for side,x in (("L",-0.17*s),("R",0.17*s)):
                    b.frustum(f"HairTail_{side}", m_hair, x,0, 1.30*s,1.78*s, 0.045*s,0.06*s, ry_scale=0.9)
    return b

chars=[
    human("V2_01_Player_Male", TEAL, TEAL_D),
    human("V2_02_Player_Female", TEAL, TEAL_D, skin=SKIN2, female=True),
    human("V2_03_Player_OldMan_001", TEAL, TEAL_D, old=True),
    human("V2_04_Guard_Circle", PINK, PINK_D, mask=True, symbol="circle"),
    human("V2_05_Guard_Triangle", PINK, PINK_D, mask=True, symbol="triangle"),
    human("V2_06_Guard_Square", PINK, PINK_D, mask=True, symbol="square"),
    human("V2_07_FrontMan", BLACK, BLACK, mask=True, mask_color=(0.12,0.12,0.14), coat=True),
    human("V2_08_Doll_Giant", YELLOW, ORANGE, female=True, dress=True, scale=2.3),
    human("V2_09_Recruiter_Suit", NAVY, NAVY),
    human("V2_10_VIP_GoldMask", BLACK, BLACK, mask=True, mask_color=GOLD, coat=True),
]
HERE=os.path.dirname(os.path.abspath(__file__))
for c in chars:
    # ObjBuilder.save writes next to generate_characters.py (same folder)
    path,nv,nf=c.save(); print(os.path.basename(path),nv,"verts",nf,"faces")
    make_glb.build_glb([(path,0.0,"")], path[:-4]+".glb")
sources,x=[],0.0
for c in chars:
    sources.append((os.path.join(HERE,c.name+".obj"), x, c.name+"_"))
    x += 6.0 if 'Doll' in c.name else 1.6
make_glb.build_glb(sources, os.path.join(HERE,"AllCharacters_Realistic_v2.glb"))
