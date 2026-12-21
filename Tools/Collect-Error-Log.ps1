# Collects compile/import/editor logs into one file on the Desktop to send to Muse.
$ProjectDir = Split-Path -Parent $PSScriptRoot
$Desktop = [Environment]::GetFolderPath("Desktop")
$Out = Join-Path $Desktop "QodoraArena456-ErrorLog.txt"
$lines = @()
$lines += "Qodora Arena 456 error log - $(Get-Date -Format 'yyyy-MM-dd HH:mm:ss')"
$lines += "Project: $ProjectDir"
$lines += "Windows: $([Environment]::OSVersion.VersionString)"
$lines += ""
$uproject = Join-Path $ProjectDir "QodoraArena456.uproject"
if (Test-Path $uproject) { $lines += "--- QodoraArena456.uproject ---"; $lines += (Get-Content $uproject -Raw) }
$dll = Join-Path $ProjectDir "Binaries\Win64\UnrealEditor-QodoraArena456.dll"
$lines += "Module DLL exists: $(Test-Path $dll)  ($dll)"
$lines += "Level exists: $(Test-Path (Join-Path $ProjectDir 'Content\Maps\L_Arena.umap'))"
$enginePathFile = Join-Path $ProjectDir "Tools\engine-path.txt"
$lines += "Saved engine path (Tools\engine-path.txt): $(if (Test-Path $enginePathFile) { (Get-Content $enginePathFile -Raw).Trim() } else { 'not saved yet' })"
$detectLog = Join-Path $ProjectDir "Saved\Logs\engine-detect-log.txt"
if (Test-Path $detectLog) { $lines += ""; $lines += "===== engine-detect-log.txt ====="; $lines += (Get-Content $detectLog) }
$logDir = Join-Path $ProjectDir "Saved\Logs"
if (Test-Path $logDir) {
    Get-ChildItem $logDir -File | Sort-Object LastWriteTime -Descending | Select-Object -First 6 | ForEach-Object {
        $lines += ""
        $lines += "===== $($_.Name) (last 300 lines) ====="
        $lines += (Get-Content $_.FullName -Tail 300)
    }
} else {
    $lines += "No Saved\Logs folder yet - setup was not run, or project was opened directly."
}
$lines | Set-Content $Out -Encoding UTF8
Write-Host "Error log toiri: $Out" -ForegroundColor Green
Write-Host "Ei file-ta Muse-ke pathao."
