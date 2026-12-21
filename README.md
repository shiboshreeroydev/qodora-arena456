# QodoraArena456 — UE5 Arena Game

A Squid Game-inspired Unreal Engine 5 arena game by **Qodora Software Solution Service Ltd.** — original characters, voice, sound and code. No Netflix assets, audio or actor likenesses.

![Characters](Characters-Extra/V5_Preview.png)

## What's inside

- **Full UE5 C++ project** (`QodoraArena456.uproject`, `Source/`, `Config/`)
  - Red Light Green Light full loop, plus playable loops for Ddakji, Dalgona, Tug of War, Marbles, Glass Bridge, Final, Pentathlon mini-games, Mingle and Recruiter tasks
  - 456 players, prize pool, O/X vote
  - Low graphics default so it runs on Intel UHD laptops, scalable up to high-end PC
- **Character models** (`Content/Characters/`, `Characters-Extra/`)
  - `AllCharacters_Realistic_v2.glb` — the main character set
  - 10 game-ready GLBs (Player Male/Female/Old Man, Guard Circle/Triangle/Square, Front Man, Giant Doll, Recruiter, VIP) — each rigged with 8 animations
  - Detailed v4, Fixed v5, combined game-ready packs, and the Python generators that built them
- **Audio** (`Content/Audio/`) — 45 original WAVs: 29 voice lines, 13 SFX, 3 music loops
- **Tools** (`Tools/`) — setup/import scripts and `QodoraArena456-FIX-v2.bat`

## Run it (Windows)

1. Install **Unreal Engine 5.9** (Epic Games Launcher) and Visual Studio with the C++ game workload.
2. Clone or download this repo to a short path, e.g. `C:\QodoraGames\QodoraArena456`.
3. Double-click **`1-OPEN-ME-FIRST-Setup-And-Play.bat`** — do not open the `.uproject` first. The setup finds your UE install, compiles the C++ module, then opens the editor.
4. Press **Play**, then **Enter** for Red Light Green Light.
5. If anything fails, run `2-COLLECT-ERROR-LOG.bat` and check the log it puts on your Desktop.

Bangla guide: [README-BN.md](README-BN.md) · Fix notes: [FIX-v1.3-BN.md](FIX-v1.3-BN.md)

## Status

- Project files verified (zip re-extraction, asset inventory); first compile + Play test happens on the developer's Windows PC with UE 5.9.0.
- PS5 builds need Sony developer registration and a devkit — not included.

## Credits

Built by Shiboshree Roy (Devil), Qodora Software Solution Service Ltd., Banani, Dhaka, Bangladesh.
