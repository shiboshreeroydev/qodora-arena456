# Qodora Arena 456 — v1.1 fix (আগের zip-এর বদলে এটা ব্যবহার করো)

আগের zip (v1.0) পাঠানোর পর নিজে আবার check করে একটা আসল সমস্যা পেয়েছি:

## সমস্যা
`Setup-And-Open.bat` শুধু UE 5.0–5.6 খুঁজত। কিন্তু UE 5.9 বেরিয়েছে
10 December 2026-এ, তাই তুমি এখন Epic Launcher থেকে install করলে
সেটা 5.8/5.9 হবে — আগের script সেটা খুঁজে পেত না আর বলত
"Unreal Engine 5 not found", যদিও UE install করা আছে।

## v1.1-এ যা fix করা হয়েছে
1. Setup এখন **যেকোনো UE 5.x** খুঁজে বের করে (registry + Epic Games
   folder, সবচেয়ে নতুন version-টা নেয়) — 5.7/5.8/5.9 সব চলবে।
2. জোর করে DirectX 11 চালানোর setting সরিয়ে দেওয়া হয়েছে —
   UE 5.8/5.9-এ DirectX 12-ই standard, তোমার Intel UHD DX12 পারে।
   Low graphics mode আগের মতোই default আছে।
3. Visual Studio-র নির্দেশনা update: UE 5.8/5.9-এর জন্য
   **Visual Studio 2026 recommended, VS 2022 17.14 minimum**।
   Installer-এ দুটোই tick দিও: "Desktop development with C++" +
   "Game development with C++", সঙ্গে Windows 11 SDK।

বাকি সব আগের মতোই: একই game, একই character, একই 45টা voice/sound।

## ব্যবহার
1. এই v1.1 zip-টা `C:\QodoraGames\`-এ extract করো (আগেরটা থাকলে
   সেটা মুছে ফেলো, দুটো মেশাবে না)
2. `QodoraArena456\Setup-And-Open.bat` double-click
3. Editor খুললে সবুজ Play ▶, তারপর Enter = Red Light Green Light

সত্যি কথা আগেরটাই: প্রথম compile + Play test তোমার PC-তেই হবে,
আমার এখানে UE compile করা যায় না। লাল error এলে screenshot দিও।
