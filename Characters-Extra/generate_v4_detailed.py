#!/usr/bin/env python3
"""V4 detailed inspired characters: tracksuit patches/numbers, guard harness,
front-man cape. Original faces/designs, reference used only for general style.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from generate_realistic_v2 import human
from generate_characters import TEAL, TEAL_D, PINK, PINK_D, BLACK, WHITE, NAVY, GOLD, SKIN, SKIN2
import make_glb

HERE = os.path.dirname(os.path.abspath(__file__))
SEG = {  # seven-segment: a,b,c,d,e,f,g
 '0':(1,1,1,1,1,1,0),'1':(0,1,1,0,0,0,0),'2':(1,1,0,1,1,0,1),
 '3':(1,1,1,1,0,0,1),'4':(0,1,1,0,0,1,1),'5':(1,0,1,1,0,1,1),
 '6':(1,0,1,1,1,1,1),'7':(1,1,1,0,0,0,0),'8':(1,1,1,1,1,1,1),
 '9':(1,1,1,1,0,1,1)}

def digit(b, mat, cx, cz, d, s=1.0):
    w,h,t,y = 0.022*s,0.04*s,0.006*s,-0.168*s
    on=SEG[d]
    if on[0]: b.box("DigitSeg",mat,cx,y,cz+h/2,w,0.008*s,t)
    if on[1]: b.box("DigitSeg",mat,cx+w/2,y,cz+h/4,t,0.008*s,h/2)
    if on[2]: b.box("DigitSeg",mat,cx+w/2,y,cz-h/4,t,0.008*s,h/2)
    if on[3]: b.box("DigitSeg",mat,cx,y,cz-h/2,w,0.008*s,t)
    if on[4]: b.box("DigitSeg",mat,cx-w/2,y,cz-h/4,t,0.008*s,h/2)
    if on[5]: b.box("DigitSeg",mat,cx-w/2,y,cz+h/4,t,0.008*s,h/2)
    if on[6]: b.box("DigitSeg",mat,cx,y,cz,w,0.008*s,t)

def add_player_details(b, number, vote):
    m_white=b.mat("White",WHITE); m_black=b.mat("Black",BLACK)
    m_patch=b.mat("PatchBlue",(0.10,0.25,0.75)) if vote=='O' else b.mat("PatchRed",(0.80,0.08,0.12))
    m_num=b.mat("NumberPatch",(0.05,0.20,0.18))
    # collar + white shoulder stripes
    b.frustum("JacketCollar", b.mat("SuitDark",TEAL_D), 0,0,1.46,1.58,0.13,0.11,ry_scale=0.75)
    for side,x in (("L",-0.20),("R",0.20)):
        b.box(f"ShoulderStripe_{side}",m_white,x,0,1.50,0.10,0.20,0.035)
        b.box(f"SleeveStripe_{side}",m_white,x+(0.035 if side=="R" else -0.035),0,1.25,0.025,0.05,0.55)
    # chest patches: vote left (viewer), number right
    b.box("VotePatch",m_patch,-0.11,-0.155,1.34,0.11,0.02,0.07)
    if vote=='O':
        b.box("VoteO_Top",m_white,-0.11,-0.17,1.365,0.05,0.01,0.012)
        b.box("VoteO_Bottom",m_white,-0.11,-0.17,1.315,0.05,0.01,0.012)
        b.box("VoteO_Left",m_white,-0.135,-0.17,1.34,0.012,0.01,0.05)
        b.box("VoteO_Right",m_white,-0.085,-0.17,1.34,0.012,0.01,0.05)
    else:
        for i in range(5):
            t=i/4-0.5
            b.box("VoteX",m_white,-0.11+t*0.05,-0.17,1.34+t*0.04,0.014,0.01,0.014)
            b.box("VoteX",m_white,-0.11+t*0.05,-0.17,1.34-t*0.04,0.014,0.01,0.014)
    b.box("NumberPatch",m_num,0.11,-0.155,1.34,0.13,0.02,0.07)
    for i,ch in enumerate(number):
        digit(b,m_white,0.075+i*0.035,1.34,ch)
    # jacket pockets + white undershirt V
    b.box("Undershirt",m_white,0,-0.14,1.47,0.09,0.02,0.12)
    for side,x in (("L",-0.13),("R",0.13)):
        b.box(f"Pocket_{side}",b.mat("SuitDark",TEAL_D),x,-0.145,1.02,0.11,0.02,0.09)
    return b

def add_glasses(b):
    m=b.mat("Black",BLACK)
    for x in (-0.05,0.05):
        b.box("GlassesTop",m,x,-0.115,1.835,0.075,0.01,0.012)
        b.box("GlassesBottom",m,x,-0.115,1.765,0.075,0.01,0.012)
        b.box("GlassesSide",m,x-0.037,-0.115,1.80,0.01,0.01,0.07)
        b.box("GlassesSide",m,x+0.037,-0.115,1.80,0.01,0.01,0.07)
    b.box("GlassesBridge",m,0,-0.115,1.82,0.03,0.01,0.01)

def add_hair_style(b, style, color):
    m=b.mat("HairStyle",color)
    if style=="purple_spiky":
        for i,x in enumerate((-0.08,-0.04,0,0.04,0.08)):
            b.frustum("SpikyHair",m,x,0,1.88,2.06-abs(i-2)*0.025,0.035,0.008,ry_scale=0.9,seg=8)
    elif style=="long":
        b.ellipsoid("LongHair",m,0,0.10,1.55,0.14,0.06,0.38,seg=14,rings=12)
    elif style=="bun":
        b.ellipsoid("HairBun",m,0,0.10,1.94,0.07,0.07,0.07,seg=12,rings=10)
    elif style=="bob":
        b.ellipsoid("BobHair",m,0,0.05,1.72,0.145,0.11,0.20,seg=16,rings=12)
    elif style=="curly":
        for x in (-0.09,-0.045,0,0.045,0.09):
            b.ellipsoid("CurlyHair",m,x,0,1.92,0.05,0.05,0.05,seg=10,rings=8)

def add_guard_details(b):
    m_black=b.mat("Black",BLACK); m_dark=b.mat("SuitDark",PINK_D)
    b.frustum("HoodRing",b.mat("Suit",PINK),0,0.02,1.52,1.98,0.17,0.15,ry_scale=0.85,seg=18)
    for side,x in (("L",-0.13),("R",0.13)):
        b.box(f"HarnessStrap_{side}",m_black,x,-0.15,1.22,0.045,0.02,0.62)
        b.box(f"ChestPocket_{side}",m_dark,x,-0.155,1.30,0.11,0.02,0.12)
    b.box("Belt",m_black,0,0,0.98,0.40,0.30,0.07)
    b.box("BeltBuckle",b.mat("Buckle",(0.6,0.6,0.62)),0,-0.16,0.98,0.09,0.02,0.05)
    return b

def add_frontman_details(b):
    m_black=b.mat("Black",BLACK)
    b.frustum("Cape",m_black,0,0.08,0.45,1.55,0.48,0.24,ry_scale=0.62,seg=20)
    b.frustum("Hood",m_black,0,0.04,1.48,2.00,0.20,0.16,ry_scale=0.85,seg=18)
    # geometric mask facets
    m_mask=b.mat("MaskFacet",(0.16,0.16,0.18))
    b.box("MaskNose",m_mask,0,-0.16,1.74,0.05,0.05,0.18)
    b.box("MaskBrow",m_mask,0,-0.145,1.86,0.20,0.03,0.05)
    for side,x in (("L",-0.08),("R",0.08)):
        b.box(f"MaskCheek_{side}",m_mask,x,-0.14,1.68,0.09,0.03,0.14)
    b.box("Belt",m_black,0,0,0.96,0.42,0.32,0.08)
    return b

# 16 original player variants (general style only, no actor likeness)
variants=[
 ("007",'O',dict(), "curly", True),
 ("149",'X',dict(female=True,old=True), "bun", False),
 ("120",'O',dict(female=True), "bob", False),
 ("246",'X',dict(), None, False),
 ("125",'X',dict(), None, False),
 ("095",'X',dict(female=True), "bob", False),
 ("222",'X',dict(female=True,skin=SKIN2), "long", False),
 ("333",'O',dict(), None, False),
 ("124",'O',dict(female=True), "long", False),
 ("230",'O',dict(), "purple_spiky", False),
 ("380",'O',dict(female=True), "bob", False),
 ("044",'O',dict(female=True,skin=SKIN2), "bun", False),
 ("388",'O',dict(), "long", False),
 ("390",'X',dict(), None, False),
 ("456",'X',dict(), None, False),
 ("001",'O',dict(old=True), None, False),
]
chars=[]
for i,(num,vote,kw,style,glasses) in enumerate(variants,1):
    b=human(f"V4_Player_{num}",TEAL,TEAL_D,**kw)
    add_player_details(b,num,vote)
    if style: add_hair_style(b,style,(0.45,0.15,0.75) if style=="purple_spiky" else (0.08,0.05,0.04))
    if glasses: add_glasses(b)
    chars.append(b)

for name,sym in (("V4_Guard_Circle","circle"),("V4_Guard_Triangle","triangle"),("V4_Guard_Square","square")):
    b=human(name,PINK,PINK_D,mask=True,symbol=sym)
    add_guard_details(b); chars.append(b)

b=human("V4_FrontMan",BLACK,BLACK,mask=True,mask_color=(0.10,0.10,0.12),coat=True)
add_frontman_details(b); chars.append(b)

for c in chars:
    path,nv,nf=c.save(); print(os.path.basename(path),nv,"verts",nf,"faces")
sources,x=[],0.0
for c in chars:
    sources.append((os.path.join(HERE,c.name+".obj"),x,c.name+"_")); x+=1.35
make_glb.build_glb(sources, os.path.join(HERE,"AllCharacters_Detailed_v4.glb"))
