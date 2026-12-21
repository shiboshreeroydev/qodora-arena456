#!/usr/bin/env python3
"""Convert character OBJ+MTL files to single-file GLB (materials embedded).
One .glb imports into Blender with File > Import > glTF 2.0 - no zip, no MTL.
"""
import json, math, os, struct, glob

HERE = os.path.dirname(os.path.abspath(__file__))

def parse_mtl(path):
    mats, cur = {}, None
    if not os.path.exists(path):
        return mats
    for line in open(path):
        p = line.split()
        if not p:
            continue
        if p[0] == 'newmtl':
            cur = p[1]; mats[cur] = (0.8, 0.8, 0.8)
        elif p[0] == 'Kd' and cur:
            mats[cur] = tuple(float(x) for x in p[1:4])
    return mats

def parse_obj(path, x_offset=0.0, prefix=""):
    verts, groups = [], {}  # (object, material) -> [faces]
    mats = parse_mtl(path[:-4] + '.mtl')
    cur_obj, cur_mat = "Object", None
    for line in open(path):
        p = line.split()
        if not p:
            continue
        if p[0] == 'v':
            x, y, z = (float(v) for v in p[1:4])
            ox, oy = x_offset if isinstance(x_offset, tuple) else (x_offset, 0.0)
            verts.append((x + ox, y + oy, z))
        elif p[0] == 'o':
            cur_obj = prefix + p[1]
        elif p[0] == 'usemtl':
            cur_mat = p[1]
        elif p[0] == 'f':
            idx = [int(i.split('/')[0]) - 1 for i in p[1:]]
            groups.setdefault((cur_obj, cur_mat), []).append(idx)
    return verts, groups, mats

def build_glb(sources, out_path):
    """sources: list of (obj_path, x_offset, name_prefix)"""
    all_groups = []   # (node_name, material_rgb, positions, normals, indices)
    mat_index, materials = {}, []
    for path, x_off, prefix in sources:
        verts, groups, mats = parse_obj(path, x_off, prefix)
        for (obj, mat), faces in groups.items():
            rgb = mats.get(mat, (0.8, 0.8, 0.8))
            if rgb not in mat_index:
                mat_index[rgb] = len(materials)
                materials.append({
                    "name": f"Mat_{len(materials)}",
                    "pbrMetallicRoughness": {
                        "baseColorFactor": [rgb[0], rgb[1], rgb[2], 1.0],
                        "metallicFactor": 0.0, "roughnessFactor": 0.85},
                    "doubleSided": True})
            pos, nor, idx = [], [], []
            for face in faces:
                # triangulate fan
                for t in range(1, len(face) - 1):
                    tri = [face[0], face[t], face[t + 1]]
                    pts = [verts[i] for i in tri]
                    # Blender (x,y,z) -> glTF (x,z,-y)
                    g = [(p[0], p[2], -p[1]) for p in pts]
                    u = [g[1][i] - g[0][i] for i in range(3)]
                    v = [g[2][i] - g[0][i] for i in range(3)]
                    n = (u[1]*v[2]-u[2]*v[1], u[2]*v[0]-u[0]*v[2], u[0]*v[1]-u[1]*v[0])
                    ln = math.sqrt(sum(c*c for c in n)) or 1.0
                    n = tuple(c/ln for c in n)
                    base = len(pos) // 3
                    for p in g:
                        pos.extend(p); nor.extend(n)
                    idx.extend([base, base+1, base+2])
            all_groups.append((obj, mat_index[rgb], pos, nor, idx))

    bin_data = bytearray()
    buffer_views, accessors, meshes, nodes = [], [], [], []
    def add_view(data, target):
        off = len(bin_data)
        bin_data.extend(data)
        while len(bin_data) % 4:
            bin_data.append(0)
        buffer_views.append({"buffer": 0, "byteOffset": off,
                             "byteLength": len(data), "target": target})
        return len(buffer_views) - 1
    for name, mi, pos, nor, idx in all_groups:
        pv = add_view(struct.pack('<%df' % len(pos), *pos), 34962)
        nv = add_view(struct.pack('<%df' % len(nor), *nor), 34962)
        iv = add_view(struct.pack('<%dI' % len(idx), *idx), 34963)
        xs, ys, zs = pos[0::3], pos[1::3], pos[2::3]
        accessors.append({"bufferView": pv, "componentType": 5126, "count": len(pos)//3,
                          "type": "VEC3", "min": [min(xs), min(ys), min(zs)],
                          "max": [max(xs), max(ys), max(zs)]})
        accessors.append({"bufferView": nv, "componentType": 5126,
                          "count": len(nor)//3, "type": "VEC3"})
        accessors.append({"bufferView": iv, "componentType": 5125,
                          "count": len(idx), "type": "SCALAR"})
        pa, na, ia = len(accessors)-3, len(accessors)-2, len(accessors)-1
        meshes.append({"name": name, "primitives": [
            {"attributes": {"POSITION": pa, "NORMAL": na},
             "indices": ia, "material": mi}]})
        nodes.append({"name": name, "mesh": len(meshes)-1})

    gltf = {"asset": {"version": "2.0", "generator": "Qodora character builder"},
            "scene": 0, "scenes": [{"nodes": list(range(len(nodes)))}],
            "nodes": nodes, "meshes": meshes, "materials": materials,
            "accessors": accessors, "bufferViews": buffer_views,
            "buffers": [{"byteLength": len(bin_data)}]}
    js = json.dumps(gltf).encode()
    while len(js) % 4:
        js += b' '
    total = 12 + 8 + len(js) + 8 + len(bin_data)
    with open(out_path, 'wb') as f:
        f.write(struct.pack('<III', 0x46546C67, 2, total))
        f.write(struct.pack('<II', len(js), 0x4E4F534A)); f.write(js)
        f.write(struct.pack('<II', len(bin_data), 0x004E4942)); f.write(bin_data)
    tris = sum(len(g[4])//3 for g in all_groups)
    print(os.path.basename(out_path), os.path.getsize(out_path), "bytes,",
          len(nodes), "parts,", tris, "triangles")
    return out_path

if __name__ == '__main__':
    files = sorted(glob.glob(os.path.join(HERE, '[0-9][0-9]_*.obj')))
    files = [f for f in files if 'Together' not in f]
    # one GLB per character
    for f in files:
        build_glb([(f, 0.0, "")], f[:-4] + '.glb')
    # all characters together, side by side, ONE file
    sources, x = [], 0.0
    for f in files:
        sources.append((f, x, os.path.basename(f)[:-4] + "_"))
        x += 6.0 if 'Doll' in f else 1.6
    build_glb(sources, os.path.join(HERE, 'AllCharacters.glb'))
