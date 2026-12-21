# Qodora Arena 456 - UE5 import/setup (run by Setup-And-Open.bat via UnrealEditor-Cmd)
# Imports original WAV voice/SFX/music to /Game/Audio/... and GLB characters to
# /Game/Characters, creates /Game/Maps/L_Arena if missing, saves everything.
# Safe to run again: existing assets are replaced/kept without breaking the project.
import os
import unreal

PROJECT_DIR = unreal.Paths.project_dir()
CONTENT_DIR = os.path.join(PROJECT_DIR, "Content")

def log(msg):
    unreal.log("[QodoraArena456 setup] " + msg)

def import_files(folder, dest):
    full = os.path.join(CONTENT_DIR, folder)
    if not os.path.isdir(full):
        log("skip missing folder " + full)
        return 0
    tasks = []
    for name in sorted(os.listdir(full)):
        if name.lower().endswith((".wav", ".glb", ".gltf", ".fbx", ".png", ".jpg")):
            task = unreal.AssetImportTask()
            task.filename = os.path.join(full, name)
            task.destination_path = dest
            task.automated = True
            task.replace_existing = True
            task.save = True
            tasks.append(task)
    if tasks:
        unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)
        for t in tasks:
            log("imported %s -> %s (%s)" % (t.filename, dest, t.imported_object_paths))
    return len(tasks)

def ensure_level():
    level_path = "/Game/Maps/L_Arena"
    if unreal.EditorAssetLibrary.does_asset_exist(level_path):
        log("level exists: " + level_path)
        return
    os.makedirs(os.path.join(CONTENT_DIR, "Maps"), exist_ok=True)
    ok = False
    # UE 5.1+ preferred subsystem; fall back to legacy library.
    try:
        subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
        ok = subsystem.new_level(level_path)
    except Exception as e:
        log("LevelEditorSubsystem failed: %s" % e)
    if not ok:
        try:
            ok = unreal.EditorLevelLibrary.new_level(level_path)
        except Exception as e:
            log("EditorLevelLibrary failed: %s" % e)
    log("created level %s : %s" % (level_path, ok))
    # The arena itself is built procedurally by ArenaGameMode at BeginPlay,
    # so an empty level is correct and complete.
    try:
        unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)
    except Exception as e:
        log("save warning: %s" % e)

def main():
    log("project dir: " + PROJECT_DIR)
    total = 0
    total += import_files(os.path.join("Audio", "Voice"), "/Game/Audio/Voice")
    total += import_files(os.path.join("Audio", "SFX"), "/Game/Audio/SFX")
    total += import_files(os.path.join("Audio", "Music"), "/Game/Audio/Music")
    total += import_files("Characters", "/Game/Characters")
    ensure_level()
    try:
        unreal.EditorLoadingAndSavingUtils.save_dirty_packages(True, True)
    except Exception:
        pass
    log("DONE. Import tasks: %d. Open the project and press Play." % total)

main()
