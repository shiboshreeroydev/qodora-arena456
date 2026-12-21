> **v1.3 UPDATE:** Tomar PC-te **Unreal Engine 5.9.0 installed** confirm
> hoyeche. v1.2 setup seta khuje na peye "not found" bolchilo — v1.3-te
> detection fix: Epic Launcher record + sob drive + shortcut theke khujbe,
> tao na pele file window-e `UnrealEditor.exe` select korte dibe ar path
> save kore rakhbe (`Tools\engine-path.txt`). UE 5.9-er jonno Visual
> Studio 2026 lagbe, na thakle setup Y/N jiggesh kore install kore nibe.
> Bistari to: `FIX-v1.3-BN.md`

# Qodora Arena 456 — UE5 Full Project (Season 1 + Season 2)

> **AGE `1-OPEN-ME-FIRST-Setup-And-Play.bat` CHALAO.**
> `.uproject` / Epic Launcher theke direct open korle
> "The game module 'QodoraArena456' could not be found" error asbe,
> karon age C++ compile korte hoy. Setup compile + DLL verify kore
> tarpor editor khole. Visual Studio C++ na thakle setup Y/N jiggesh
> kore nijei install kore nibe. Problem hole `2-COLLECT-ERROR-LOG.bat`
> chaliye Desktop-er `QodoraArena456-ErrorLog.txt` Muse-ke pathao.
> Bistari to: `FIX-v1.3-BN.md`


Devil, এটা তোমার Epic Games Launcher / Unreal Engine 5-এর full project।
সব voice + sound **original** (নিজের TTS announcer + নিজের বানানো SFX/music)।
Netflix-এর audio, logo, actor-এর মুখ, copied music — কিছুই নেই।

## প্রথমে যা লাগবে (একবার)
1. **Epic Games Launcher** থেকে **Unreal Engine 5.3 বা নতুন** install করা থাকতে হবে।
2. **Visual Studio 2022 Community** (free) + installer-এ **"Game development with C++"** tick।
   - না থাকলে Setup নিজে warning দেখাবে আর কোথা থেকে install করবে বলে দেবে।

## চালানোর steps (ঠিক এইভাবে)
1. Zip-টা extract করো এই জায়গায়: `C:\QodoraGames\`
   (path-এ space/Bangla নাম রেখো না — UE compile-এ সমস্যা করে।)
2. `C:\QodoraGames\QodoraArena456\` folder খোলো।
3. **`1-OPEN-ME-FIRST-Setup-And-Play.bat`**-এ double-click করো।
4. কালো window-টা খোলা রাখো। এটা নিজে নিজে:
   - তোমার UE5 খুঁজে বের করবে, version ঠিক করবে,
   - C++ compile করবে (প্রথমবার **৫–১৫ মিনিট** লাগতে পারে),
   - voice/sound/music + তোমার character GLB গুলো import করবে,
   - `L_Arena` level বানাবে, তারপর editor খুলবে।
5. Editor খুললে উপরের **সবুজ Play ▶ button**-এ click করো।
6. Game শুরু: **Enter = Red Light Green Light**, **1–9 = অন্য game**, **Esc = menu**।

> দ্বিতীয়বার থেকে শুধু `QodoraArena456.uproject`-এ double-click করলেই editor খুলবে, Play চাপলেই game।

## Controls
| Key | কাজ |
|---|---|
| W A S D | হাঁটা/দৌড়ের দিক |
| Mouse | camera ঘোরানো |
| Shift | sprint (জোরে দৌড়) |
| Space | jump |
| E | action (throw / carve hold / pull / guess odd / invite) |
| Q | alt action (guess even / room lock / lottery) |
| A / D | Glass Bridge-এ left / right panel |
| O / X | vote: O = game চলবে, X = বন্ধ + prize ভাগ |
| F2 | graphics: Low → Medium → High → Ultra |
| Esc | menu |

## কোন game কীভাবে খেলবে
- **Enter — Red Light, Green Light (full loop):** ৫ মিনিটে লাল finish line পার হও।
  Green-এ দৌড়, Red-এ একদম স্থির (0.45s grace আছে)। পুতুলের মাথা ঘুরবে, announcer voice বলবে।
  NPC-রা freeze করবে, কেউ কেউ পড়ে যাবে (gore নেই), prize pool বাড়বে। শেষে O/X vote।
- **1 Ddakji:** power bar zone-এ (0.55–0.85) থাকলে E — ৩ বার tile উল্টাও।
- **2 Dalgona:** E ধরে রাখলে carve হবে, crack risk বাড়লে ছেড়ে দাও। 100% carve = pass।
- **3 Tug of War:** rhythm-এ E mash করে rope নিজের দিকে টানো।
- **4 Marbles:** E = odd guess, Q = even guess। ২০টা marble জিতলেই pass।
- **5 Glass Bridge:** A/D দিয়ে ১৮ জোড়া panel পার হও। একটা tempered, একটা ভাঙবে।
- **6 Final Squid:** defender-কে ফাঁকি দিয়ে লাল line (squid-এর মাথা) ছোঁও।
- **7 Pentathlon:** ৫ station পরপর — Ddakji, Flying Stone, Gonggi, Spinning Top, Jegi ×5।
- **8 Mingle:** number শুনে E দিয়ে ঠিক সংখ্যার group বানাও, Q দিয়ে room lock করো (10/4/3/6/2)।
- **9 Recruiter:** Bread/Lottery → RPS Minus One → Roulette (chance, graphic কিছু নেই)।
- **0 Vote:** O/X vote screen।

প্রতিটা elimination-এ prize pool-এ **100,000,000 won** যোগ হয়, সর্বোচ্চ **45,600,000,000 won**।
পুরো Season 1+2 draft data আছে `Content/Data/Games.json`-এ।

## তোমার character গুলো
`Content/Characters/`-এ আছে:
- তোমার নিজের upload করা `AllCharacters_Realistic_v2.glb` (original file, হুবহু),
- সেটা থেকে বানানো **10টা game-ready GLB** (Player Male/Female/OldMan, Guard Circle/Triangle/Square,
  FrontMan, Doll, Recruiter, VIP) — প্রতিটায় 1 skin + 8 animation
  (Idle, Walk, Run, Freeze_RedLight, HeadTurn_Doll, Jump, Fall_Eliminated, Vote_RaiseHand)।

Setup চালালে এগুলো `/Game/Characters`-এ import হবে। Player-এর body হিসেবে
`V2_01_Player_Male_GameReady` নিজে নিজে load হওয়ার চেষ্টা করবে।
না হলে teal tracksuit placeholder body দেখাবে — game তবু পুরো চলবে।

**নিজে assign করতে চাইলে (কয়েক click):**
1. Editor-এ Content Browser → `Content/Characters` → `V2_01_Player_Male_GameReady` double-click করে দেখো ঠিক আছে কিনা।
2. `Source/QodoraArena456/ArenaCharacter.h`-তে `AssignedMesh` property আছে — Blueprint বানিয়ে
   (Content Browser right-click → Blueprint Class → ArenaCharacter) সেখানে skeletal mesh বসাতে পারো।
3. Animation চালাতে Anim Blueprint লাগবে — এটা পরের step; এখন placeholder bob/walk দিয়ে movement বোঝা যায়।

## Graphics (তোমার PC অনুযায়ী)
- Default **Low**: 720p-friendly, Lumen/Nanite/ray tracing **off**, shadow off,
  screen percentage 75, মাত্র ~59টা visible NPC (কিন্তু হিসাব পুরো 456 জনের)।
  তোমার i5-10310U + 16GB + Intel UHD-তে এটাই ঠিক setting।
- Game-এর ভিতরে **F2** চাপলে Medium/High/Ultra হবে — ভালো GPU/PS5-class hardware-এর জন্য।
- **PS5:** আসল PS5 build-এর জন্য Sony developer registration + devkit লাগে; এই project
  scalable করে বানানো, কিন্তু PS5-এ সরাসরি চালানো যাবে না devkit ছাড়া।

## সৎ সীমাবদ্ধতা (honest limits)
- Voice original TTS — Netflix-এর doll voice নয়, কিন্তু Green/Red Light, elimination,
  vote, প্রতিটা game intro, Front Man line — সব voice-এ বলা হয়।
- Red Light Green Light **full loop**; বাকি game গুলো **playable simplified core loop**
  (objective + timer + win/eliminate + prize + vote আছে, কিন্তু show-এর মতো বড় arena scene নয়)।
- এই project Linux VM-এ বানানো; UE5 compile এখানে করা যায়নি।
  **প্রথম compile + Play test তোমার PC-তেই হবে** — Setup-And-Open.bat সেটাই করে দেবে।
  Compile error এলে লাল error-এর screenshot পাঠিও, ঠিক করে দেব।
- GTA-6 level graphics দাবি করছি না — Low mode-এ পরিষ্কার, হালকা, scalable arena।

## Folder map
- `QodoraArena456.uproject` — project file
- `Source/QodoraArena456/` — C++ game code (character, NPC, game mode, HUD, সব game loop)
- `Config/` — Low scalability + input (WASD/mouse/Shift/Space)
- `Content/Audio/Voice|SFX|Music/` — 29 voice + 13 SFX + 3 music (WAV 44.1kHz mono)
- `Content/Characters/` — তোমার original GLB + 10 game-ready GLB
- `Content/Data/Games.json` — Season 1+2 পুরো draft data
- `Tools/import_and_setup.py` — UE Python import script
- `Setup-And-Open.bat` — এক click setup

Done হলে জানিও — তারপর Anim Blueprint দিয়ে character animation, বড় arena scene,
আর multiplayer-এর দিকে যাব ইনশাআল্লাহ।
