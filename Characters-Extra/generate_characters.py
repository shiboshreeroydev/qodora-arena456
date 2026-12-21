#!/usr/bin/env python3
"""Generate low-poly original game characters as OBJ+MTL for Blender import.
Blocky stylized humanoids, meters, feet at Z=0, facing -Y (Blender front).
Each body part is a named object/group so it can be edited separately.
"""
import math, os, zipfile

OUT = os.path.dirname(os.path.abspath(__file__))

class ObjBuilder:
    def __init__(self, name):
        self.name = name
        self.verts = []
        self.faces = []  # (material, group, [indices])
        self.materials = {}
    def mat(self, name, rgb):
        self.materials[name] = rgb
        return name
    def box(self, group, mat, cx, cy, cz, sx, sy, sz):
        x0,x1 = cx-sx/2, cx+sx/2
        y0,y1 = cy-sy/2, cy+sy/2
        z0,z1 = cz-sz/2, cz+sz/2
        v = [(x0,y0,z0),(x1,y0,z0),(x1,y1,z0),(x0,y1,z0),
             (x0,y0,z1),(x1,y0,z1),(x1,y1,z1),(x0,y1,z1)]
        base = len(self.verts)
        self.verts.extend(v)
        quads = [(0,3,2,1),(4,5,6,7),(0,1,5,4),(1,2,6,5),(2,3,7,6),(3,0,4,7)]
        for q in quads:
            self.faces.append((mat, group, [base+i+1 for i in q]))
    def cylinder(self, group, mat, cx, cy, cz, r, h, seg=12):
        base = len(self.verts)
        for i in range(seg):
            a = 2*math.pi*i/seg
            self.verts.append((cx+r*math.cos(a), cy+r*math.sin(a), cz-h/2))
        for i in range(seg):
            a = 2*math.pi*i/seg
            self.verts.append((cx+r*math.cos(a), cy+r*math.sin(a), cz+h/2))
        for i in range(seg):
            j = (i+1) % seg
            self.faces.append((mat, group, [base+i+1, base+j+1, base+seg+j+1, base+seg+i+1]))
        self.faces.append((mat, group, [base+seg+i+1 for i in range(seg)]))
        self.faces.append((mat, group, [base+i+1 for i in reversed(range(seg))]))
    def save(self):
        mtl_path = os.path.join(OUT, self.name + ".mtl")
        obj_path = os.path.join(OUT, self.name + ".obj")
        with open(mtl_path, "w") as f:
            for name, (r,g,b) in self.materials.items():
                f.write(f"newmtl {name}\nKd {r} {g} {b}\nKa 0.1 0.1 0.1\nKs 0.05 0.05 0.05\nNs 20\n\n")
        with open(obj_path, "w") as f:
            f.write(f"# {self.name} - original low-poly character, meters, feet at Z=0\n")
            f.write(f"mtllib {self.name}.mtl\n")
            for x,y,z in self.verts:
                f.write(f"v {x:.4f} {y:.4f} {z:.4f}\n")
            cur_group, cur_mat = None, None
            for mat, group, idx in self.faces:
                if group != cur_group:
                    f.write(f"o {group}\n"); cur_group = group
                if mat != cur_mat:
                    f.write(f"usemtl {mat}\n"); cur_mat = mat
                f.write("f " + " ".join(str(i) for i in idx) + "\n")
        return obj_path, len(self.verts), len(self.faces)

SKIN=(0.92,0.72,0.55); SKIN2=(0.80,0.58,0.42)
TEAL=(0.04,0.42,0.38); TEAL_D=(0.03,0.32,0.30)
PINK=(0.92,0.30,0.50); PINK_D=(0.78,0.22,0.42)
BLACK=(0.05,0.05,0.07); WHITE=(0.95,0.95,0.95)
HAIR=(0.08,0.05,0.04); GREY=(0.75,0.75,0.75)
GOLD=(0.85,0.65,0.20); NAVY=(0.08,0.10,0.25)
RED=(0.75,0.10,0.15); ORANGE=(0.95,0.55,0.10); YELLOW=(0.98,0.80,0.25)

def humanoid(name, suit, suit_dark, skin=SKIN, hair=HAIR, female=False,
             old=False, mask=None, mask_color=BLACK, symbol=None,
             coat=False, scale=1.0, dress=False):
    b = ObjBuilder(name)
    m_suit=b.mat("Suit",suit); m_dark=b.mat("SuitDark",suit_dark)
    m_skin=b.mat("Skin",skin); m_hair=b.mat("Hair",GREY if old else hair)
    m_white=b.mat("White",WHITE); m_black=b.mat("Black",BLACK)
    m_shoe=b.mat("Shoes",WHITE if suit==TEAL else BLACK)
    s=scale
    hip_w = 0.34*s; shoulder_w = (0.40 if female else 0.46)*s
    # legs
    for side, x in (("L",-0.11*s),("R",0.11*s)):
        if dress:
            b.box(f"Leg_{side}", m_skin, x, 0, 0.45*s, 0.13*s, 0.15*s, 0.80*s)
            b.box(f"Sock_{side}", m_white, x, 0, 0.18*s, 0.14*s, 0.16*s, 0.28*s)
        else:
            b.box(f"Leg_{side}", m_suit, x, 0, 0.45*s, 0.16*s, 0.18*s, 0.82*s)
            if suit==TEAL:
                b.box(f"LegStripe_{side}", m_white, x+(0.09*s if side=="R" else -0.09*s), 0, 0.45*s, 0.03*s, 0.19*s, 0.82*s)
        b.box(f"Shoe_{side}", m_shoe, x, -0.04*s, 0.05*s, 0.15*s, 0.30*s, 0.10*s)
    # torso
    if dress:
        b.cylinder("Dress", b.mat("DressOrange",ORANGE), 0, 0, 1.05*s, 0.34*s, 0.75*s, seg=14)
        b.box("Torso", m_white, 0, 0, 1.38*s, shoulder_w, 0.24*s, 0.42*s)
    else:
        b.box("Torso", m_suit, 0, 0, 1.18*s, shoulder_w, 0.26*s, 0.68*s)
        b.box("Zipper", m_white if suit==TEAL else m_dark, 0, -0.14*s, 1.18*s, 0.04*s, 0.02*s, 0.66*s)
        if coat:
            b.box("CoatSkirt", m_suit, 0, 0.03*s, 0.78*s, shoulder_w+0.08*s, 0.32*s, 0.55*s)
    # arms
    for side, x in (("L",-(shoulder_w/2+0.09*s)),("R",(shoulder_w/2+0.09*s))):
        arm_mat = m_white if dress else m_suit
        b.box(f"Arm_{side}", arm_mat, x, 0, 1.14*s, 0.13*s, 0.15*s, 0.66*s)
        if suit==TEAL:
            b.box(f"ArmStripe_{side}", m_white, x+(0.075*s if side=="R" else -0.075*s), 0, 1.14*s, 0.03*s, 0.16*s, 0.66*s)
        b.box(f"Hand_{side}", m_skin, x, 0, 0.76*s, 0.11*s, 0.12*s, 0.14*s)
    # head
    b.cylinder("Neck", m_skin, 0, 0, 1.56*s, 0.07*s, 0.12*s, seg=10)
    b.box("Head", m_skin, 0, 0, 1.74*s, 0.26*s, 0.24*s, 0.32*s)
    if mask:
        m_mask=b.mat("Mask",mask_color)
        b.box("Mask", m_mask, 0, -0.135*s, 1.74*s, 0.27*s, 0.04*s, 0.34*s)
        # hood
        b.box("Hood", m_suit, 0, 0.05*s, 1.78*s, 0.34*s, 0.22*s, 0.42*s)
        if symbol=="circle":
            # ring made of 4 thin boxes facing front (-Y)
            b.box("Symbol_Circle_Top", m_white, 0, -0.16*s, 1.89*s, 0.14*s, 0.02*s, 0.03*s)
            b.box("Symbol_Circle_Bottom", m_white, 0, -0.16*s, 1.75*s, 0.14*s, 0.02*s, 0.03*s)
            b.box("Symbol_Circle_Left", m_white, -0.07*s, -0.16*s, 1.82*s, 0.03*s, 0.02*s, 0.14*s)
            b.box("Symbol_Circle_Right", m_white, 0.07*s, -0.16*s, 1.82*s, 0.03*s, 0.02*s, 0.14*s)
        elif symbol=="triangle":
            b.box("Symbol_Triangle", m_white, 0, -0.16*s, 1.82*s, 0.14*s, 0.02*s, 0.14*s)
        elif symbol=="square":
            b.box("Symbol_Square", m_white, 0, -0.16*s, 1.82*s, 0.15*s, 0.02*s, 0.15*s)
            b.box("Symbol_SquareHole", m_mask, 0, -0.175*s, 1.82*s, 0.09*s, 0.02*s, 0.09*s)
    else:
        # eyes
        for side,x in (("L",-0.06*s),("R",0.06*s)):
            b.box(f"Eye_{side}", m_black, x, -0.125*s, 1.78*s, 0.035*s, 0.015*s, 0.035*s)
        # hair
        if female or dress:
            b.box("Hair_Top", m_hair, 0, 0.02*s, 1.93*s, 0.30*s, 0.28*s, 0.12*s)
            b.box("Hair_Back", m_hair, 0, 0.14*s, 1.66*s, 0.30*s, 0.08*s, 0.55*s)
            if dress:  # twin tails
                for side,x in (("L",-0.19*s),("R",0.19*s)):
                    b.box(f"HairTail_{side}", m_hair, x, 0, 1.68*s, 0.10*s, 0.12*s, 0.45*s)
        elif old:
            b.box("Hair_Top", m_hair, 0, 0.03*s, 1.92*s, 0.28*s, 0.24*s, 0.08*s)
        else:
            b.box("Hair_Top", m_hair, 0, 0.01*s, 1.92*s, 0.28*s, 0.26*s, 0.11*s)
    return b

chars = [
    humanoid("01_Player_Male", TEAL, TEAL_D),
    humanoid("02_Player_Female", TEAL, TEAL_D, skin=SKIN2, female=True),
    humanoid("03_Player_OldMan_001", TEAL, TEAL_D, old=True),
    humanoid("04_Guard_Circle", PINK, PINK_D, mask=True, symbol="circle"),
    humanoid("05_Guard_Triangle", PINK, PINK_D, mask=True, symbol="triangle"),
    humanoid("06_Guard_Square", PINK, PINK_D, mask=True, symbol="square"),
    humanoid("07_FrontMan", BLACK, BLACK, mask=True, mask_color=(0.12,0.12,0.14), coat=True),
    humanoid("08_Doll_Giant", YELLOW, ORANGE, female=True, dress=True, scale=2.3),
    humanoid("09_Recruiter_Suit", NAVY, NAVY),
    humanoid("10_VIP_GoldMask", BLACK, BLACK, mask=True, mask_color=GOLD, coat=True),
]

results=[]
for c in chars:
    path, nv, nf = c.save()
    results.append((os.path.basename(path), nv, nf))
    print(os.path.basename(path), "verts", nv, "faces", nf)

zip_path = os.path.join(OUT, "All-Characters-Blender-Import.zip")
with zipfile.ZipFile(zip_path, "w", zipfile.ZIP_DEFLATED) as z:
    for c in chars:
        z.write(os.path.join(OUT, c.name+".obj"), c.name+".obj")
        z.write(os.path.join(OUT, c.name+".mtl"), c.name+".mtl")
print("ZIP", zip_path, os.path.getsize(zip_path), "bytes")
