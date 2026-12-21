# Qodora Arena 456 v1.3 - foolproof one-click setup.
# Fixes: "The game module 'QodoraArena456' could not be found" - that error means
# the C++ module DLL was never compiled. This script compiles FIRST, verifies the
# DLL exists, imports voice/sound/characters, creates the level, and only then
# opens the editor. It never opens the editor into the module error.
$ErrorActionPreference = "Continue"
$ProjectDir = Split-Path -Parent $PSScriptRoot
$UProject = Join-Path $ProjectDir "QodoraArena456.uproject"
$LogDir = Join-Path $ProjectDir "Saved\Logs"
New-Item -ItemType Directory -Force -Path $LogDir | Out-Null
$CompileLog = Join-Path $LogDir "compile-log.txt"
$ImportLog = Join-Path $LogDir "import-log.txt"

Write-Host "============================================================" -ForegroundColor Cyan
Write-Host " Qodora Arena 456 v1.3 - Setup and Play" -ForegroundColor Cyan
Write-Host " Project: $UProject"
Write-Host "============================================================"

function Stop-WithHelp($Message) {
    Write-Host ""
    Write-Host "ERROR: $Message" -ForegroundColor Red
    Write-Host "Bangla: uporer laal error-ta screenshot kore Muse-ke pathao,"
    Write-Host "othoba 2-COLLECT-ERROR-LOG.bat chaliye Desktop-er"
    Write-Host "QodoraArena456-ErrorLog.txt file-ta pathao."
    Read-Host "Press Enter to close"
    exit 1
}

# --- Path warnings (spaces are handled by quoting; long/non-ASCII paths break UBT) ---
if ($ProjectDir -match "Downloads") {
    Write-Host "WARNING: project is inside Downloads. Move it to C:\QodoraGames\QodoraArena456 for a safe short path." -ForegroundColor Yellow
}
if ($ProjectDir.Length -gt 150) {
    Write-Host "WARNING: project path is very long ($($ProjectDir.Length) chars). Move it to C:\QodoraGames\QodoraArena456." -ForegroundColor Yellow
}
if ($ProjectDir -match "[^\x00-\x7F]") {
    Write-Host "WARNING: project path has non-English characters. Move it to C:\QodoraGames\QodoraArena456." -ForegroundColor Yellow
}

# --- 1) Find Unreal Engine 5.9 / any 5.x (v1.3 expanded detection) ---
# v1.2 only checked HKLM registry + 4 hard-coded folders and falsely said
# "Unreal Engine 5 not found" on a PC with UE 5.9.0 installed (Epic Launcher
# screenshot confirmed). v1.3 checks: saved path, Epic Launcher manifest,
# registry (HKLM/HKCU/WOW6432Node/project-file), env vars, ALL fixed drives,
# Desktop/Start Menu shortcuts, then a manual UnrealEditor.exe picker.
$script:DetectLines = @()
$script:Candidates = @()
$DetectLog = Join-Path $LogDir "engine-detect-log.txt"
function Log-Detect($Message) {
    $script:DetectLines += $Message
    Write-Host $Message
}
function Save-DetectLog {
    try { $script:DetectLines | Set-Content $DetectLog -Encoding UTF8 } catch {}
}
function Add-Candidate($Dir, $Source, $VersionHint) {
    if (-not $Dir) { return }
    $d = ([string]$Dir).Trim().Trim('"')
    if (-not $d) { return }
    # Accept UnrealEditor.exe path, Engine folder, or engine root folder.
    if ($d -match '(?i)UnrealEditor\.exe$') {
        $binDir = Split-Path -Parent $d
        $d = Split-Path -Parent (Split-Path -Parent (Split-Path -Parent $binDir))
    } elseif ((Split-Path -Leaf $d) -ieq 'Engine') {
        $d = Split-Path -Parent $d
    }
    $exe = Join-Path $d "Engine\Binaries\Win64\UnrealEditor.exe"
    if (-not (Test-Path $exe)) {
        Log-Detect "  candidate rejected (no UnrealEditor.exe): $d  [source: $Source]"
        return
    }
    # Version: Engine\Build\Build.version first, then hint, then folder name.
    $ver = $null
    $buildVerFile = Join-Path $d "Engine\Build\Build.version"
    if (Test-Path $buildVerFile) {
        try {
            $bv = Get-Content $buildVerFile -Raw | ConvertFrom-Json
            if ($bv.MajorVersion -ne $null -and $bv.MinorVersion -ne $null) {
                $ver = "$($bv.MajorVersion).$($bv.MinorVersion)"
            }
        } catch {}
    }
    if (-not $ver -and $VersionHint -and ([string]$VersionHint -match '(\d+)\.(\d+)')) {
        $ver = "$($Matches[1]).$($Matches[2])"
    }
    if (-not $ver -and ((Split-Path -Leaf $d) -match '(\d+)\.(\d+)')) {
        $ver = "$($Matches[1]).$($Matches[2])"
    }
    if (-not $ver) { $ver = "0.0" }
    foreach ($c in $script:Candidates) {
        if ($c.Dir.ToLower() -eq $d.ToLower()) { return }
    }
    $script:Candidates += [pscustomobject]@{ Version = $ver; Dir = $d; Source = $Source }
    Log-Detect "  FOUND candidate: UE $ver at $d  [source: $Source]"
}

Log-Detect "=== Unreal Engine detection (v1.3) ==="
Log-Detect "Expected on this PC: Unreal Engine 5.9.0 (Epic Launcher screenshot confirmed)."

# 1a) Saved path from a previous successful run / manual pick.
$EnginePathFile = Join-Path $PSScriptRoot "engine-path.txt"
Log-Detect "Searching: saved Tools\engine-path.txt"
if (Test-Path $EnginePathFile) {
    try {
        $saved = (Get-Content $EnginePathFile -Raw).Trim()
        if ($saved) { Add-Candidate $saved "engine-path.txt" $null }
    } catch {}
}

# 1b) Epic Launcher manifest: LauncherInstalled.dat (JSON InstallationList).
$manifestPaths = @(
    "C:\ProgramData\Epic\UnrealEngineLauncher\LauncherInstalled.dat",
    (Join-Path $env:ProgramData "Epic\UnrealEngineLauncher\LauncherInstalled.dat")
) | Select-Object -Unique
foreach ($manifest in $manifestPaths) {
    Log-Detect "Searching: Epic Launcher manifest $manifest"
    if (-not (Test-Path $manifest)) { continue }
    try {
        $mj = Get-Content $manifest -Raw | ConvertFrom-Json
        foreach ($item in @($mj.InstallationList)) {
            if ($item.InstallLocation) {
                Add-Candidate $item.InstallLocation "LauncherInstalled.dat $($item.AppName)" $item.AppName
            }
        }
    } catch {
        Log-Detect "  manifest JSON parse failed, trying text scan: $($_.Exception.Message)"
        try {
            $rawText = Get-Content $manifest -Raw
            foreach ($m in [regex]::Matches($rawText, '"InstallLocation"\s*:\s*"([^"]+)"')) {
                Add-Candidate ($m.Groups[1].Value -replace '\\\\', '\') "LauncherInstalled.dat (text scan)" $null
            }
        } catch {}
    }
}

# 1c) Registry: HKLM + HKCU + WOW6432Node + .uproject file association.
foreach ($hive in @(
    "HKLM:\SOFTWARE\EpicGames\Unreal Engine",
    "HKCU:\SOFTWARE\EpicGames\Unreal Engine",
    "HKLM:\SOFTWARE\WOW6432Node\EpicGames\Unreal Engine"
)) {
    Log-Detect "Searching: registry $hive"
    try {
        Get-ChildItem $hive -ErrorAction Stop | ForEach-Object {
            $ver = $_.PSChildName
            try { $dir = (Get-ItemProperty -Path $_.PSPath -ErrorAction Stop).InstalledDirectory } catch { $dir = $null }
            if ($dir) { Add-Candidate $dir "registry $hive\$ver" $ver }
        }
    } catch {}
}
Log-Detect "Searching: registry HKCR\Unreal.ProjectFile\shell\open\command"
try {
    $cmdKey = Get-ItemProperty "Registry::HKEY_CLASSES_ROOT\Unreal.ProjectFile\shell\open\command" -ErrorAction Stop
    $cmdVal = $cmdKey.'(default)'
    if ($cmdVal -and ($cmdVal -match '"([^"]*UnrealEditor\.exe)"')) {
        Add-Candidate $Matches[1] "registry Unreal.ProjectFile" $null
    } elseif ($cmdVal -and ($cmdVal -match '"([^"]*UnrealVersionSelector\.exe)"')) {
        $selDir = Split-Path -Parent $Matches[1]
        Log-Detect "  UnrealVersionSelector found at $selDir (not an engine root, skipping)"
    }
} catch {}

# 1d) Environment variables.
foreach ($envName in @("UE_ENGINE_PATH", "UNREAL_ENGINE_PATH")) {
    Log-Detect "Searching: environment variable $envName"
    $envVal = [Environment]::GetEnvironmentVariable($envName)
    if ($envVal) { Add-Candidate $envVal "env $envName" $null }
}

# 1e) ALL fixed drives, bounded patterns only (no full-disk recursion).
$driveRoots = @()
try {
    Get-PSDrive -PSProvider FileSystem -ErrorAction Stop | ForEach-Object {
        if ($_.Root -match '^[A-Za-z]:\\$') { $driveRoots += $_.Root }
    }
} catch {}
if ($driveRoots.Count -eq 0) { $driveRoots = @("C:\", "D:\", "E:\", "F:\") }
foreach ($drive in ($driveRoots | Select-Object -Unique)) {
    Log-Detect "Searching: drive $drive (bounded UE patterns)"
    foreach ($rel in @(
        "Epic Games", "Program Files\Epic Games", "Program Files (x86)\Epic Games",
        "UnrealEngine", "Games\Epic Games", "Games", ""
    )) {
        $base = if ($rel) { Join-Path $drive $rel } else { $drive }
        if (-not (Test-Path $base)) { continue }
        try {
            Get-ChildItem $base -Directory -ErrorAction SilentlyContinue | Where-Object {
                $_.Name -match '^(UE_5|UE_4|Unreal)'
            } | ForEach-Object {
                Add-Candidate $_.FullName "drive scan $base" $_.Name
            }
        } catch {}
    }
}

# 1f) Desktop / Start Menu shortcuts named Unreal*.lnk
Log-Detect "Searching: Desktop and Start Menu Unreal shortcuts"
try {
    $shell = New-Object -ComObject WScript.Shell
    $shortcutFolders = @(
        [Environment]::GetFolderPath("Desktop"),
        [Environment]::GetFolderPath("CommonDesktopDirectory"),
        (Join-Path ([Environment]::GetFolderPath("StartMenu")) "Programs"),
        (Join-Path ([Environment]::GetFolderPath("CommonStartMenu")) "Programs")
    ) | Select-Object -Unique
    foreach ($folder in $shortcutFolders) {
        if (-not $folder -or -not (Test-Path $folder)) { continue }
        Get-ChildItem $folder -Filter "Unreal*.lnk" -Recurse -ErrorAction SilentlyContinue |
            Select-Object -First 20 | ForEach-Object {
                try {
                    $sc = $shell.CreateShortcut($_.FullName)
                    if ($sc.TargetPath) { Add-Candidate $sc.TargetPath "shortcut $($_.Name)" $null }
                    if ($sc.WorkingDirectory) { Add-Candidate $sc.WorkingDirectory "shortcut working dir $($_.Name)" $null }
                } catch {}
            }
    }
} catch {
    Log-Detect "  shortcut scan skipped: $($_.Exception.Message)"
}

# 1g) Pick highest UE 5.x. UE4-only is reported clearly, then picker opens.
$Candidates = $script:Candidates
Log-Detect "Candidates found: $($Candidates.Count)"
$ue5 = @($Candidates | Where-Object { try { [version]$_.Version -ge [version]"5.0" } catch { $false } })
if ($ue5.Count -eq 0 -and $Candidates.Count -gt 0) {
    Write-Host "Shudhu purano Unreal Engine (UE4) pawa geche - ei project-er jonno UE5 lagbe." -ForegroundColor Yellow
    Write-Host "Only an old Unreal Engine (UE4) was found - this project needs UE5 (tomar PC-te 5.9.0 ache)." -ForegroundColor Yellow
}
if ($ue5.Count -eq 0) {
    Write-Host ""
    Write-Host "Auto-detection-e UE5 pawa jay nai, kintu tomar PC-te UE 5.9.0 installed ache." -ForegroundColor Yellow
    Write-Host "Ekhn ekta file select window khulbe. UnrealEditor.exe select koro, sadharonoto:" -ForegroundColor Yellow
    Write-Host "  ...\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" -ForegroundColor Yellow
    Write-Host "Location na janle: Epic Games Launcher > Unreal Engine > Library >" -ForegroundColor Yellow
    Write-Host "Unreal Engine 5.9.0-er pashe ... menu theke install folder dekha jay." -ForegroundColor Yellow
    $picked = $null
    try {
        Add-Type -AssemblyName System.Windows.Forms
        $dialog = New-Object System.Windows.Forms.OpenFileDialog
        $dialog.Title = "UnrealEditor.exe select koro (UE_5.9\Engine\Binaries\Win64)"
        $dialog.Filter = "UnrealEditor.exe|UnrealEditor.exe|Executable (*.exe)|*.exe"
        $dialog.FileName = "UnrealEditor.exe"
        if (Test-Path "C:\Program Files\Epic Games") { $dialog.InitialDirectory = "C:\Program Files\Epic Games" }
        if ($dialog.ShowDialog() -eq [System.Windows.Forms.DialogResult]::OK) { $picked = $dialog.FileName }
    } catch {
        Log-Detect "  file picker failed: $($_.Exception.Message)"
    }
    if (-not $picked) {
        $typed = Read-Host "Window cancel hole ekhane UnrealEditor.exe ba UE_5.9 folder-er full path paste kore Enter dao"
        if ($typed) { $picked = $typed.Trim().Trim('"') }
    }
    if ($picked) { Add-Candidate $picked "manual picker" $null }
    $Candidates = $script:Candidates
    $ue5 = @($Candidates | Where-Object { try { [version]$_.Version -ge [version]"5.0" } catch { $false } })
}
if ($ue5.Count -eq 0) {
    Save-DetectLog
    Write-Host ""
    Write-Host "ERROR: Unreal Engine 5 khuje pawa jay nai / Unreal Engine 5 could not be located." -ForegroundColor Red
    Write-Host "Tomar PC-te UE 5.9.0 installed ache (screenshot-e dekha geche), tai install korar dorkar nai -" -ForegroundColor Red
    Write-Host "setup shudhu folder-ta khuje pay nai. Epic Launcher > Library > 5.9.0-er ... menu theke" -ForegroundColor Red
    Write-Host "install location dekhe 1-OPEN-ME-FIRST abar chaliye picker-e UnrealEditor.exe select koro." -ForegroundColor Red
    Write-Host "Detection log: $DetectLog"
    Stop-WithHelp "UE5 location pawa jay nai. 2-COLLECT-ERROR-LOG.bat chaliye Desktop-er QodoraArena456-ErrorLog.txt pathao."
}
$best = $ue5 | Sort-Object @{ Expression = { try { [version]$_.Version } catch { [version]"0.0" } } } -Descending | Select-Object -First 1
$EngineDir = $best.Dir
$EngineVersionObj = [version]$best.Version
$EngineVer = "$($EngineVersionObj.Major).$($EngineVersionObj.Minor)"
Log-Detect "CHOSEN: Unreal Engine $EngineVer at $EngineDir [source: $($best.Source)]"
Save-DetectLog
try {
    $EngineDir | Set-Content $EnginePathFile -Encoding UTF8
    Write-Host "Engine path saved to Tools\engine-path.txt (porer bar auto peye jabe)."
} catch {}
Write-Host "Found Unreal Engine $EngineVer at $EngineDir" -ForegroundColor Green

# --- 2) Patch EngineAssociation to the installed version ---
try {
    $json = Get-Content $UProject -Raw | ConvertFrom-Json
    $json.EngineAssociation = $EngineVer
    $json | ConvertTo-Json -Depth 10 | Set-Content $UProject -Encoding UTF8
    Write-Host "EngineAssociation set to $EngineVer"
} catch {
    Stop-WithHelp "Could not update QodoraArena456.uproject: $($_.Exception.Message)"
}

# --- 3) Visual Studio C++ tools check (this is what compiles the game module) ---
function Get-VsInfo {
    $vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (-not (Test-Path $vswhere)) { return $null }
    try {
        $raw = & $vswhere -all -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -format json 2>$null
        if (-not $raw) { return $null }
        $list = ($raw -join "`n") | ConvertFrom-Json
        if (-not $list) { return $null }
        $items = @($list)
        $top = $items | Sort-Object { try { [version]$_.installationVersion } catch { [version]"0.0" } } -Descending | Select-Object -First 1
        return [pscustomobject]@{
            Path = $top.installationPath
            Version = $top.installationVersion
            VersionObj = $(try { [version]$top.installationVersion } catch { [version]"0.0" })
        }
    } catch { return $null }
}
# UE 5.8+ : VS 2026 (18.x) recommended, VS 2022 17.14 minimum.
# UE 5.3-5.7: VS 2022 17.4 minimum.
$MinVs = if ($EngineVersionObj -ge [version]"5.8") { [version]"17.14" } else { [version]"17.4" }
$vs = Get-VsInfo
$vsOk = ($null -ne $vs) -and ($vs.VersionObj -ge $MinVs)
if ($vsOk) {
    Write-Host "Visual Studio C++ tools OK: $($vs.Path) (version $($vs.Version))" -ForegroundColor Green
} else {
    if ($vs) {
        Write-Host "Visual Studio found but too old for UE $EngineVer : version $($vs.Version), need $MinVs or newer (VS 2026 recommended for UE 5.8+)." -ForegroundColor Yellow
    } else {
        Write-Host "Visual Studio C++ tools NOT found. Without them the game module cannot compile" -ForegroundColor Yellow
        Write-Host "and Unreal shows: The game module 'QodoraArena456' could not be found." -ForegroundColor Yellow
    }
    Write-Host ""
    Write-Host "Setup can download the FREE official Microsoft Visual Studio Build Tools"
    Write-Host "and install only the C++ parts Unreal needs (about 3-6 GB download,"
    Write-Host "10-30 min depending on internet). Windows may ask for admin permission."
    $answer = Read-Host "Install it now automatically? Type Y and press Enter (N = manual steps)"
    if ($answer -match "^[Yy]") {
        if ($EngineVersionObj -ge [version]"5.8") {
            $bootUrl = "https://aka.ms/vs/stable/vs_buildtools.exe"
            $sdkComponent = "Microsoft.VisualStudio.Component.Windows11SDK.26100"
        } else {
            $bootUrl = "https://aka.ms/vs/17/release/vs_BuildTools.exe"
            $sdkComponent = "Microsoft.VisualStudio.Component.Windows11SDK.22621"
        }
        $boot = Join-Path $env:TEMP "vs_BuildTools_Qodora.exe"
        Write-Host "Downloading from $bootUrl ..." -ForegroundColor Cyan
        try {
            Invoke-WebRequest -Uri $bootUrl -OutFile $boot -UseBasicParsing
        } catch {
            Stop-WithHelp "Download failed: $($_.Exception.Message). Check internet, or install manually from https://visualstudio.microsoft.com/downloads/ (tick Desktop development with C++ AND Game development with C++), then run 1-OPEN-ME-FIRST again."
        }
        Write-Host "Installing C++ Build Tools (a progress window will show). Do not close it..." -ForegroundColor Cyan
        $vsArgs = @(
            "--add", "Microsoft.VisualStudio.Workload.VCTools",
            "--add", "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
            "--add", $sdkComponent,
            "--add", "Microsoft.Net.Component.4.6.2.TargetingPack",
            "--includeRecommended", "--passive", "--norestart", "--wait"
        )
        $proc = Start-Process -FilePath $boot -ArgumentList $vsArgs -Wait -PassThru
        Write-Host "Build Tools installer finished (exit $($proc.ExitCode))."
        if ($proc.ExitCode -eq 3010) {
            Write-Host "Windows wants a RESTART to finish. Restart the PC, then run 1-OPEN-ME-FIRST again." -ForegroundColor Yellow
            Read-Host "Press Enter to close"; exit 0
        }
        $vs = Get-VsInfo
        $vsOk = ($null -ne $vs) -and ($vs.VersionObj -ge $MinVs)
        if (-not $vsOk) {
            Stop-WithHelp "Visual Studio C++ tools still not detected after install. Restart the PC and run 1-OPEN-ME-FIRST again. If it still fails, send the screenshot."
        }
        Write-Host "Visual Studio C++ tools OK now: $($vs.Path) (version $($vs.Version))" -ForegroundColor Green
    } else {
        Write-Host ""
        Write-Host "Manual install steps (free):" -ForegroundColor Yellow
        Write-Host " 1. https://visualstudio.microsoft.com/downloads/ theke Visual Studio Community / Build Tools nao"
        Write-Host "    (UE 5.8/5.9 hole VS 2026, na hole VS 2022 latest)."
        Write-Host " 2. Installer-e tick dao: Desktop development with C++ AND Game development with C++"
        Write-Host " 3. Windows 11 SDK + .NET SDK dekhale seguloo tick dao."
        Write-Host " 4. Install sesh hole 1-OPEN-ME-FIRST-Setup-And-Play.bat abar chalao."
        Write-Host "Editor ekhon khola hobe na, karon compile chara module error-tai asbe."
        Read-Host "Press Enter to close"; exit 0
    }
}

# --- 4) Compile the editor target, full log saved ---
$BuildBat = Join-Path $EngineDir "Engine\Build\BatchFiles\Build.bat"
Write-Host ""
Write-Host "Compiling QodoraArena456Editor (first time 5-15 min, window khola rakho)..." -ForegroundColor Cyan
Write-Host "Full log: $CompileLog"
& $BuildBat QodoraArena456Editor Win64 Development "-Project=$UProject" -WaitMutex -NoHotReload 2>&1 |
    Tee-Object -FilePath $CompileLog
$compileCode = $LASTEXITCODE
$Dll = Join-Path $ProjectDir "Binaries\Win64\UnrealEditor-QodoraArena456.dll"
if ($compileCode -ne 0 -or -not (Test-Path $Dll)) {
    Write-Host ""
    Write-Host "COMPILE FAILED (exit $compileCode). Game module DLL toiri hoy nai, tai editor khola hobe na." -ForegroundColor Red
    if (Test-Path $CompileLog) {
        $errLines = Select-String -Path $CompileLog -Pattern "error (C\d+|MSB\d+|LNK\d+)" | Select-Object -First 10
        if ($errLines) {
            Write-Host "--- First compiler errors ---" -ForegroundColor Red
            $errLines | ForEach-Object { Write-Host $_.Line -ForegroundColor Red }
        }
        Write-Host "--- Last 40 lines of compile log ---"
        Get-Content $CompileLog -Tail 40 | ForEach-Object { Write-Host $_ }
    }
    Stop-WithHelp "Compile failed. 2-COLLECT-ERROR-LOG.bat chaliye Desktop-er QodoraArena456-ErrorLog.txt pathao, othoba uporer laal error screenshot pathao."
}
Write-Host "Compile OK. Module DLL verified: $Dll" -ForegroundColor Green

# --- 5) Import voice/sound/characters + create L_Arena level ---
$Cmd = Join-Path $EngineDir "Engine\Binaries\Win64\UnrealEditor-Cmd.exe"
$Script = Join-Path $ProjectDir "Tools\import_and_setup.py"
Write-Host "Importing voice, sound, music and characters (first time koyek minute)..." -ForegroundColor Cyan
& $Cmd $UProject -run=pythonscript "-script=$Script" -unattended -nopause 2>&1 |
    Tee-Object -FilePath $ImportLog
$importCode = $LASTEXITCODE
$LevelFile = Join-Path $ProjectDir "Content\Maps\L_Arena.umap"
if (-not (Test-Path $LevelFile)) {
    Write-Host "Import step exit $importCode, level file missing: $LevelFile" -ForegroundColor Red
    if (Test-Path $ImportLog) { Get-Content $ImportLog -Tail 40 | ForEach-Object { Write-Host $_ } }
    Stop-WithHelp "Level L_Arena toiri hoy nai. 2-COLLECT-ERROR-LOG.bat chaliye error log pathao."
}
Write-Host "Import OK. Level verified: $LevelFile" -ForegroundColor Green

# --- 6) Open the editor (module + level verified, so no module error) ---
$Editor = Join-Path $EngineDir "Engine\Binaries\Win64\UnrealEditor.exe"
Write-Host "Opening Unreal Editor... editor khulle sobuj Play button chap dao." -ForegroundColor Green
Start-Process $Editor -ArgumentList "`"$UProject`""
Write-Host "Done. Play -> Enter = Red Light Green Light, 1-9 = other games, Esc = menu."
Write-Host "Porer bar theke Epic Launcher / .uproject diyeo open korte parba."
