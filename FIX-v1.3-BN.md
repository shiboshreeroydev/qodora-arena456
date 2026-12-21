# Qodora Arena 456 — FIX v1.3 (UE 5.9.0 detection)

Devil, tomar Epic Launcher screenshot-e **Unreal Engine 5.9.0 installed**
clear dekha geche (Launch button shoho). v1.2 setup tobuo bolchilo
"Unreal Engine 5 not found" — karon script shudhu registry-r ekta jayga
ar 4ta nirdishto folder-e khujto. Tomar install onno jaygay thakay
khuje pay nai. Eta script-er dosh chilo, tomar na. Sorry 🙏

## v1.3-te ki fix holo
Setup ekhon UE khuje ei order-e:
1. `Tools\engine-path.txt` — age ekbar pawa gele save thake
2. **Epic Launcher-er nijer record** (`LauncherInstalled.dat`)
3. Registry (HKLM + HKCU + WOW6432Node + .uproject association)
4. Environment variable
5. **Sob drive** (C, D, E, F...) — Epic Games / UE_5.9 pattern folder
6. Desktop / Start Menu-r Unreal shortcut
7. Tao na pele **file select window** khulbe — nije
   `UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe` select kore dilei hobe,
   ar path-ta save hoye jabe porer barer jonno

Kothay kothay khujlo, ki pawa gelo — sob `Saved\Logs\engine-detect-log.txt`-e
lekha thakbe. Problem hole `2-COLLECT-ERROR-LOG.bat` chalale oi log shoho
Desktop-e `QodoraArena456-ErrorLog.txt` hobe, seta Muse-ke pathao.

## Ekhon ja korbe
1. Purano project folder delete koro
2. v1.3 zip `C:\QodoraGames\`-e extract koro
3. **`1-OPEN-ME-FIRST-Setup-And-Play.bat`** double-click koro
   (`.uproject` / Epic Launcher diye age khulo na — module error asbe)
4. UE 5.9.0 auto peye jabe. File window khulle `UnrealEditor.exe` select koro
   (location na janle Epic Launcher > Library > 5.9.0-er `...` menu dekho)
5. Visual Studio C++ na thakle **Y** dao — UE 5.9-er jonno VS 2026
   Build Tools auto-install hobe (3–6 GB, admin chaile Yes)
6. Compile 5–15 min → editor khulle sobuj **Play** → **Enter** =
   Red Light Green Light, 1–9 onno game, Esc menu

Game, character, 45ta voice/sound — sob ager motoi. Shudhu detection fix.
Prothom compile + Play test tomar PC-tei hobe (VM-e UE compile kora jay na).
