# Blender দিয়ে শুরু — প্রথম কাজ: Red Light Green Light Arena

## ধাপ ১: Blender install
- blender.org থেকে latest stable Blender download করে install করো (free)।
- প্রথমবার খুললে General template select করো।

## ধাপ ২: Arena auto-build script চালাও
আমি একটা script বানিয়ে দিয়েছি যেটা পুরো arena-র low-poly কাঠামো এক ক্লিকে বানিয়ে দেবে:
ground, start/finish line, চারদিকের wall, doll platform + গাছ, doll placeholder, 4টা guard tower, 10টা spawn marker।

1. Blender-এ নতুন file খোলো (script বর্তমান scene মুছে ফেলবে, তাই পুরনো কাজ থাকলে আগে save করো)।
2. উপরের tab থেকে **Scripting** workspace-এ যাও।
3. **Open** চেপে `build_rlgl_arena.py` file-টা select করো।
4. **Run Script** (▶) চাপো।
5. **Layout** tab-এ ফিরে গেলে arena দেখতে পাবে। Mouse-এর middle button ধরে ঘোরাও, scroll করে zoom করো।

## ধাপ ৩: Save করো
- File → Save As → `C:\QodoraGames\Blender\RLGL_Arena.blend`
- এই .blend file-টাই হবে arena-র master file; পরে যত detail যোগ করবে এখানেই।

## ধাপ ৪: নিজে হাতে শেখা (প্রথম সপ্তাহের কাজ)
Script দিয়ে বানানো arena-র উপর নিজে এই পরিবর্তনগুলো করে Blender শেখো:
1. Wall-এর রং বদলাও (Material properties → Base Color)।
2. Ground-এ নিজের পছন্দের texture দাও।
3. Doll placeholder-এর জায়গায় নিজে simple character বানানোর চেষ্টা করো (cube/sphere দিয়ে শুরু)।
4. Guard tower-এ সিঁড়ি বা জানালা যোগ করো।
5. প্রতিটি object-এর নাম ঠিক রাখো — UE5-এ import-এর পর এই নামেই চিনতে হবে।

## ধাপ ৫: UE5-এ নেওয়া (পরে, project তৈরি হলে)
1. Blender-এ সব object select করো (A চাপো)।
2. File → Export → FBX (.fbx), নাম `RLGL_Arena.fbx`।
3. Export settings: Apply Transform ON, Forward = -Z Forward, Up = Y Up (UE5-এর জন্য standard)।
4. UE5-এ Content Browser-এ drag করে import করো `Content/Arenas/S1_RedLightGreenLight/` folder-এ।

## নিয়ম (Low laptop → PS5 scaling-এর জন্য)
- Unit সবসময় **Meters**; arena-র মাপ: 30m চওড়া × 60m লম্বা।
- Low-poly রাখো: এক arena-তে মোট 50,000 triangle-এর নিচে (Low mode-এর জন্য)।
- প্রতিটি বড় model-এর পরে LOD version বানানো হবে।
- Original design: Squid Game-এর asset/model copy নয়, নিজের design।
