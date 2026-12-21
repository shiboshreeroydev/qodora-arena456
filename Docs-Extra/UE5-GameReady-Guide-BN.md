# Game-Ready Character Pack V5 — UE5 Guide

## প্যাকেজে যা আছে
- 16 Player + 3 Guard + Front Man = 20 character, প্রতিটার আলাদা `_GameReady.glb`
- Doll Giant আলাদা animated file
- `AllCharacters_GameReady_v5.glb` — Blender-এ সবাইকে একসঙ্গে preview করার জন্য
- প্রতিটা character: 15-joint rig, ~4,100–5,700 triangle, materials embedded

## Animation (প্রতিটা character-এ 8টা)
| Animation | কাজ | Loop |
|---|---|---|
| Idle | দাঁড়িয়ে থাকা | হ্যাঁ |
| Walk | হাঁটা (1.0s) | হ্যাঁ |
| Run | দৌড় (0.64s) | হ্যাঁ |
| Freeze_RedLight | Red Light-এ থেমে যাওয়া | না |
| HeadTurn_Doll | মাথা ঘোরানো (Doll-এর জন্য মূল) | না |
| Jump | লাফ | না |
| Fall_Eliminated | পড়ে যাওয়া / eliminate | না |
| Vote_RaiseHand | ভোটে হাত তোলা | না |

Animation গুলো in-place (জায়গায় দাঁড়িয়ে) — UE5-এ Character Movement দিয়ে সামনে এগোবে, এটাই standard পদ্ধতি।

## Blender-এ test
1. File → Import → glTF 2.0 → `AllCharacters_GameReady_v5.glb`
2. Animation workspace → armature select → Action Editor থেকে Walk → Space

## UE5-এ import (আসল game-এর জন্য)
1. Project খোলো (Scalable preset, আগের checklist অনুযায়ী)
2. Content Browser-এ `Content/Characters/` folder বানাও
3. একটা `_GameReady.glb` drag করে ওই folder-এ ফেলো
4. Import dialog-এ: **Import Mesh + Import Animations** দুটোই ON রাখো
5. Import হলে পাবে: Skeletal Mesh + Skeleton + 8টা Anim Sequence + Materials
6. Skeletal Mesh খুলে Preview Animation থেকে Walk চালিয়ে দেখো
7. বাকি character গুলো একইভাবে import করো

## Game-এ বসানো
- Player character: Blueprint Character বানিয়ে Mesh-এ Skeletal Mesh বসাও, AnimBP-তে Idle/Walk/Run blendspace
- Capsule: radius ~34 cm, half-height ~88 cm (character ~1.85 m)
- NPC: একই Blueprint-এর copy, শুধু mesh বদলে দিলেই আলাদা player
- 456 NPC-র জন্য: কাছের জন full character, দূরের জনদের animation tick কমিয়ে দাও (LOD/optimization পরে)

## সীমা (সত্যি কথা)
- Rigid-weight rig: body part joint-এর সঙ্গে শক্তভাবে বাঁধা, film/MetaHuman মানের smooth skin না
- মুখ original stylized, actor-দের হুবহু মুখ না
- UE5-এ তোমার PC-তে import করে Walk চালানোই আসল test; সমস্যা হলে screenshot দিও
