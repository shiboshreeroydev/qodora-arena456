# Qodora Arena 456 v1.2 — Module Error Fix

## Error-ta ki chilo
`The game module 'QodoraArena456' could not be found. Please ensure that this module exists and that it is compiled.`

Mane: project-er C++ code tomar PC-te compile hoy nai, tai Unreal game module (DLL) khuje pay nai.
`.uproject` ba Epic Launcher theke direct open korle, othoba Visual Studio C++ tools na thakle, thik ei error-tai ashe.

## v1.2-e ki fix holo
1. **Age `1-OPEN-ME-FIRST-Setup-And-Play.bat` chalate hobe** — setup compile kore DLL ache kina verify kore, tarpor editor khole. Compile fail hole editor khulbe na, laal error + log dekhabe.
2. **Visual Studio na thakle / purano hole** setup jiggesh korbe (Y/N) — Y dile official Microsoft Build Tools download kore shudhu C++ ongsho install kore nijei compile-e jabe (3–6 GB, 10–30 min). N dile manual steps dekhiye theme jabe.
3. **C++ code audit fix:** editor-only `SetActorLabel` guard, deprecated `SetSkeletalMesh` bodle `SetSkeletalMeshAsset`, TObjectPtr/GC-safe reference, SkyLight/Directional/Point light-er missing include, UMG-dependent `FInputModeGameOnly` sorano, int64 printf cast, aro IWYU include.
4. **Error log:** compile-er full log `Saved/Logs/compile-log.txt`-e thakbe. Problem hole `2-COLLECT-ERROR-LOG.bat` chalao — Desktop-e `QodoraArena456-ErrorLog.txt` banabe, ota Muse-ke pathao.
5. Game, character, 45 voice/sound — sob ager motoi, kichu bodlay nai.

## Exact steps
1. Purano QodoraArena456 folder delete koro.
2. v1.2 zip extract koro `C:\QodoraGames\`-e.
3. `C:\QodoraGames\QodoraArena456\1-OPEN-ME-FIRST-Setup-And-Play.bat` double-click.
4. Visual Studio install chaile **Y** likhe Enter (admin permission chaile Yes).
5. Compile sesh (5–15 min) -> editor khulbe -> sobuj **Play** -> **Enter** = Red Light Green Light. 1–9 onno game, Esc menu.
6. Ekbar setup sofol hole porer bar Epic Launcher / `.uproject` diyeo open korte parba.

## Sotti kotha
Project-ta Muse-er VM-e UE5 diye compile kore test kora jay nai — prothom compile tomar PC-tei hobe.
Setup ekhon compile na hole editor khulbe na, exact error log dekhabe — seta pathale porer fix exact hobe.
