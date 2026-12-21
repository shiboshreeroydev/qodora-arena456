# Squid Game-Inspired UE5 Game — Scalable Project Plan
## PS5 + সব ধরনের PC/Laptop-এর জন্য

> নোট: এটি original design-এর inspired game হবে। Squid Game / GTA-র original asset, logo, character model বা music ব্যবহার করা যাবে না।

## ১. সিদ্ধান্ত: কোনটা দিয়ে শুরু হবে
**আগে UE5 Scalable Full Project Plan, তারপর Low-PC Playable Prototype।**

কারণ:
- Plan ছাড়া prototype বানালে PS5 port ও Ultra graphics-এর সময় পুরো project আবার বানাতে হবে।
- Developer PC: i5-10310U, 16 GB RAM, Intel UHD Graphics (integrated)। তাই development হবে Low mode-এ।
- একই project থেকে Low / Medium / High / Ultra / PS5 build বের হবে graphics scalability settings দিয়ে।

## ২. Software Stack
| কাজ | Software |
|---|---|
| Game Engine | Unreal Engine 5 (latest stable, Preview নয়) |
| 3D Model | Blender (free) |
| Realistic Character | MetaHuman (শুধু High/Ultra/PS5) |
| Texture/Asset | Fab, Quixel Megascans |
| Texture Painting | Substance Painter (paid) অথবা Blender (free) |
| Code | Blueprint প্রথমে, পরে C++ (Visual Studio 2022) |
| Version Control | Git + Git LFS |
| Sound | MetaSounds (UE5 built-in) + original sound |

## ৩. Graphics Scalability Tier

### Low — দুর্বল laptop (developer PC সহ)
- Resolution: 720p, TSR upscaling
- Lumen: OFF, baked/static lighting
- Nanite: OFF, low-poly model + LOD
- Shadow: Low, Ray Tracing: OFF
- Texture: সর্বোচ্চ 1K
- NPC: simple model, দূরের NPC-র animation বন্ধ
- Target: 30 FPS

### Medium — GTX 1660 / RTX 3050 class
- 1080p, Lumen Software mode
- Nanite: শুধু বড় environment asset-এ
- Texture: 2K, Shadow: Medium
- Target: 60 FPS

### High — RTX 3060/4060 class
- 1080p–1440p, Lumen High
- Nanite ON, Virtual Shadow Maps
- Texture: 2K–4K, MetaHuman character
- Target: 60 FPS

### Ultra / PS5 Quality
- 1440p render → 4K upscaled output
- Nanite + Lumen + Ray-traced reflection
- Texture: 4K, সব effect ON
- Target: Quality 30 FPS / Performance 60 FPS (কম resolution-এ)

## ৪. Performance Budget (সব tier-এর জন্য বাধ্যতামূলক)
- প্রতিটি model-এ কমপক্ষে 3টি LOD থাকতে হবে।
- এক arena-তে একসঙ্গে সর্বোচ্চ draw call সীমা ঠিক করে Instanced Static Mesh ব্যবহার করতে হবে।
- 456 জন খেলোয়াড়: কাছের 20 জন detailed, বাকিরা simple/instanced model; দূরের NPC-র tick বন্ধ।
- প্রতিটি arena আলাদা Level; Level Streaming দিয়ে load/unload।
- Texture streaming ON; Low mode-এ texture pool ছোট রাখতে হবে।
- কোনো PC-only plugin ব্যবহার করা যাবে না (PS5 port-এর জন্য)।
- Gamepad + keyboard/mouse দুটোই প্রথম দিন থেকে support।

## ৫. Project Folder Structure
```
Content/
  Core/          GameMode, GameInstance, SaveSystem, ScalabilityManager
  Characters/    Player, NPC (Low/High version), Guard
  Arenas/
    S1_RedLightGreenLight/
    S1_Dalgona/
    S1_TugOfWar/
    S1_Marbles/
    S1_GlassBridge/
    S1_FinalSquid/
    S2_Pentathlon/
    S2_Mingle/
  UI/            MainMenu, HUD, VoteUI, SettingsUI
  Audio/         Music, SFX, Voice
  Materials/     Master materials (Low/High switch সহ)
```

## ৬. Core System (সব গেমে common)
1. **Player System:** নম্বর, টাকা/ঋণ, alive/eliminated অবস্থা, save/load।
2. **Prize Pool System:** প্রতিটি elimination-এ প্রাইজ বাড়ে, UI-তে live দেখায়।
3. **Vote System:** O (চালিয়ে যাও) / X (বন্ধ করো), Season 2 নিয়ম।
4. **NPC AI:** প্রতিটি গেমে NPC-রা নিজে নিজে খেলবে, ভুল করবে, eliminate হবে।
5. **Elimination System:** গার্ড, sound, screen effect — সহিংসতা stylized রাখা হবে।
6. **Scalability Manager:** প্রথম launch-এ PC detect করে Low/Medium/High auto-select, settings থেকে বদলানো যাবে।
7. **Dormitory Hub:** গেমের মাঝে বিশ্রাম, কথা বলা, vote — সব arena এখান থেকে শুরু।

## ৭. গেম অনুযায়ী Implementation

### Season 1
1. **Red Light, Green Light:** Doll head rotation + motion detection zone; player speed check; NPC pathfinding; 5 মিনিট timer।
2. **Dalgona:** Shape selection UI; mouse/touch দিয়ে line trace; line থেকে সরে গেলে crack meter বাড়ে।
3. **Tug of War:** Team selection; rhythm/timing-based pull mechanic; দড়ির physics শুধু visual।
4. **Marbles:** Partner selection; odd/even guess mini-game; dialogue choice।
5. **Glass Bridge:** 18 জোড়া panel, random safe pattern; NPC-রা আগে যাবে; কাচ ভাঙার physics শুধু কাছের panel-এ।
6. **Final Squid Game:** Attacker/Defender role; কোর্ট zone detection; stamina-based লড়াই।

### Season 2
1. **Six-Legged Pentathlon:** 5 জনের team movement; 5টি mini-game station (Ddakji, Flying Stone, Gonggi, Spinning Top, Jegi)।
2. **Mingle:** Rotating platform; সংখ্যা ঘোষণা; room door logic; NPC group formation AI।

## ৮. Development Roadmap
| ধাপ | কাজ | কোথায় test হবে |
|---|---|---|
| 1 | UE5 install + Scalable project setup + settings menu | Developer PC (Low) |
| 2 | Prototype: Red Light, Green Light (player + 50 NPC) | Developer PC (Low) |
| 3 | Core system: prize pool, vote, save, dormitory hub | Developer PC |
| 4 | Season 1-এর বাকি 5 গেম | Developer PC (Low) |
| 5 | Season 2-এর Pentathlon + Mingle | Developer PC (Low) |
| 6 | High/Ultra graphics pass: Nanite, Lumen, MetaHuman | শক্তিশালী PC / Cloud GPU |
| 7 | PC release build (Low–Ultra settings সহ) | বিভিন্ন PC-তে test |
| 8 | PS5 port: Sony developer registration + devkit + certification | PS5 devkit |

## ৯. PS5-এর বাস্তবতা
- UE5 PS5 support করে, কিন্তু retail PS5-এ নিজের game চালানো যায় না।
- Sony Interactive Entertainment-এর developer registration, devkit ও certification লাগবে।
- তাই আগে PC version, architecture PS5-ready রেখে; পরে port।

## ১০. প্রথম Prototype-এর Scope (ধাপ ২)
- একটি arena: Red Light, Green Light
- Player character: হাঁটা, দৌড়, থামা
- Doll: মাথা ঘোরানো + গান + motion detection
- 50 জন NPC: নিজে এগোবে, কেউ কেউ ভুল করে eliminate হবে
- Timer, finish line, win/lose screen
- Low settings-এ developer PC-তে 30 FPS target
