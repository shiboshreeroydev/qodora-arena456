"""
QodoraArena456 - Red Light Green Light arena builder for Blender
Run inside Blender: Scripting workspace -> Open this file -> Run Script
WARNING: Run in a NEW empty Blender file. It clears the current scene.
Original design, low-poly, made for Low laptop -> Ultra/PS5 scaling.
Units: meters. Field runs along +Y. Player starts at Y=0, doll at Y=60.
"""
import bpy
import math

# ---------- clear scene ----------
bpy.ops.object.select_all(action='SELECT')
bpy.ops.object.delete(use_global=False)
for block in (bpy.data.meshes, bpy.data.materials, bpy.data.cameras, bpy.data.lights):
    pass  # keep data clean-up simple; orphan purge below
bpy.ops.outliner.orphans_purge(do_recursive=True)

scene = bpy.context.scene
scene.unit_settings.system = 'METRIC'
scene.unit_settings.scale_length = 1.0

# ---------- collection ----------
col = bpy.data.collections.new("RLGL_Arena")
scene.collection.children.link(col)

def material(name, rgba):
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    bsdf = mat.node_tree.nodes["Principled BSDF"]
    bsdf.inputs["Base Color"].default_value = rgba
    bsdf.inputs["Roughness"].default_value = 0.85
    return mat

MAT_SAND   = material("M_Ground_Sand",   (0.76, 0.66, 0.45, 1))
MAT_WALL   = material("M_Wall_Sky",      (0.45, 0.75, 0.90, 1))
MAT_WHITE  = material("M_Line_White",    (1.00, 1.00, 1.00, 1))
MAT_RED    = material("M_Line_Red",      (0.85, 0.10, 0.15, 1))
MAT_PINK   = material("M_Guard_Pink",    (0.95, 0.35, 0.55, 1))
MAT_TEAL   = material("M_Player_Teal",   (0.05, 0.45, 0.40, 1))
MAT_WOOD   = material("M_Wood",          (0.45, 0.30, 0.18, 1))
MAT_GREEN  = material("M_Tree_Green",    (0.15, 0.45, 0.20, 1))
MAT_DARK   = material("M_Dark",          (0.08, 0.08, 0.10, 1))

def box(name, loc, scale, mat):
    bpy.ops.mesh.primitive_cube_add(location=loc)
    obj = bpy.context.active_object
    obj.name = name
    obj.dimensions = scale
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    if mat:
        obj.data.materials.append(mat)
    # move to arena collection
    for c in obj.users_collection:
        c.objects.unlink(obj)
    col.objects.link(obj)
    return obj

def cylinder(name, loc, radius, depth, mat, vertices=16):
    bpy.ops.mesh.primitive_cylinder_add(vertices=vertices, radius=radius, depth=depth, location=loc)
    obj = bpy.context.active_object
    obj.name = name
    if mat:
        obj.data.materials.append(mat)
    for c in obj.users_collection:
        c.objects.unlink(obj)
    col.objects.link(obj)
    return obj

FIELD_W = 30.0   # X width (m)
FIELD_L = 60.0   # Y length (m)
WALL_H = 6.0

# ---------- ground ----------
box("Ground", (0, FIELD_L/2, -0.05), (FIELD_W, FIELD_L, 0.1), MAT_SAND)

# ---------- lines ----------
box("StartLine",  (0, 2, 0.02),        (FIELD_W, 0.4, 0.04), MAT_WHITE)
box("FinishLine", (0, FIELD_L-4, 0.02), (FIELD_W, 0.4, 0.04), MAT_RED)
# side boundary lines
box("Boundary_L", (-FIELD_W/2+0.3, FIELD_L/2, 0.02), (0.3, FIELD_L, 0.04), MAT_WHITE)
box("Boundary_R", ( FIELD_W/2-0.3, FIELD_L/2, 0.02), (0.3, FIELD_L, 0.04), MAT_WHITE)

# ---------- walls (painted sky walls, original design) ----------
box("Wall_Left",  (-FIELD_W/2-0.25, FIELD_L/2, WALL_H/2), (0.5, FIELD_L, WALL_H), MAT_WALL)
box("Wall_Right", ( FIELD_W/2+0.25, FIELD_L/2, WALL_H/2), (0.5, FIELD_L, WALL_H), MAT_WALL)
box("Wall_Back",  (0, -0.25, WALL_H/2),                  (FIELD_W+1, 0.5, WALL_H), MAT_WALL)
box("Wall_Front", (0, FIELD_L+0.25, WALL_H/2),           (FIELD_W+1, 0.5, WALL_H), MAT_WALL)

# ---------- doll platform + tree (placeholder, detailed model later) ----------
box("DollPlatform", (0, FIELD_L-1.5, 0.5), (6, 3, 1.0), MAT_DARK)
cylinder("TreeTrunk", (2.2, FIELD_L-1.5, 3.0), 0.35, 4.0, MAT_WOOD, vertices=10)
bpy.ops.mesh.primitive_ico_sphere_add(subdivisions=2, radius=2.0, location=(2.2, FIELD_L-1.5, 6.0))
tree_top = bpy.context.active_object
tree_top.name = "TreeTop"
tree_top.data.materials.append(MAT_GREEN)
for c in tree_top.users_collection:
    c.objects.unlink(tree_top)
col.objects.link(tree_top)

# doll placeholder: body + head (replace with MetaHuman/custom model in Ultra pass)
cylinder("DollBody_Placeholder", (-1.5, FIELD_L-1.5, 2.5), 0.7, 3.0, MAT_PINK, vertices=12)
bpy.ops.mesh.primitive_uv_sphere_add(segments=16, ring_count=12, radius=0.85,
                                     location=(-1.5, FIELD_L-1.5, 4.8))
doll_head = bpy.context.active_object
doll_head.name = "DollHead_Placeholder"
doll_head.data.materials.append(MAT_WHITE)
for c in doll_head.users_collection:
    c.objects.unlink(doll_head)
col.objects.link(doll_head)

# ---------- guard towers (4 corners) ----------
for i, (x, y) in enumerate([(-13, 4), (13, 4), (-13, FIELD_L-8), (13, FIELD_L-8)]):
    box(f"GuardTower_{i+1}", (x, y, 2.5), (1.6, 1.6, 5.0), MAT_DARK)
    box(f"GuardTowerTop_{i+1}", (x, y, 5.3), (2.2, 2.2, 0.6), MAT_PINK)

# ---------- player start markers (10 spawn points, visual guide) ----------
for i in range(10):
    x = -13.5 + i * 3.0
    cylinder(f"SpawnMarker_{i+1:02d}", (x, 1.0, 0.05), 0.45, 0.1, MAT_TEAL, vertices=12)

# ---------- sun light for preview ----------
bpy.ops.object.light_add(type='SUN', location=(20, 10, 30))
sun = bpy.context.active_object
sun.name = "PreviewSun"
sun.rotation_euler = (math.radians(50), 0, math.radians(30))
sun.data.energy = 3.0

# ---------- camera for preview ----------
bpy.ops.object.camera_add(location=(0, -18, 22))
cam = bpy.context.active_object
cam.name = "PreviewCamera"
cam.rotation_euler = (math.radians(55), 0, 0)
scene.camera = cam

print("RLGL arena built:", len(col.objects), "objects in collection RLGL_Arena")
print("Next: File > Save As > RLGL_Arena.blend, then export FBX for UE5.")
