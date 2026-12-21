@echo off
title QodoraArena456 - FIX v2
color 0A
set "LOG=%USERPROFILE%\Desktop\Qodora-FIX-LOG.txt"
echo ============================================================
echo  QodoraArena456 FIX v2
echo  UE 5.9 khuje project setup chalabe. Kichu select korte hobe na.
echo  Window bondho koiro na. Sheshe pause thakbe.
echo ============================================================
echo.
echo [%date% %time%] FIX v2 start > "%LOG%"

set "UEEXE="
for %%D in (C D E F) do (
  if not defined UEEXE if exist "%%D:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" set "UEEXE=%%D:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe"
  if not defined UEEXE if exist "%%D:\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" set "UEEXE=%%D:\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe"
  if not defined UEEXE if exist "%%D:\Program Files (x86)\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" set "UEEXE=%%D:\Program Files (x86)\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe"
  if not defined UEEXE if exist "%%D:\Games\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" set "UEEXE=%%D:\Games\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe"
  if not defined UEEXE if exist "%%D:\UnrealEngine\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" set "UEEXE=%%D:\UnrealEngine\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe"
  if not defined UEEXE if exist "%%D:\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe" set "UEEXE=%%D:\UE_5.9\Engine\Binaries\Win64\UnrealEditor.exe"
)

if not defined UEEXE (
  echo UE 5.9 common folder-e pelam na.
  echo UE NOT FOUND in common folders >> "%LOG%"
  echo.
  echo Epic Launcher theke Unreal Engine 5.9.0 Launch kore editor khola rekhe
  echo ei bat file abar chalao. Tao na hole Desktop-er Qodora-FIX-LOG.txt pathao.
  pause
  exit /b 1
)

echo UE peyechi: %UEEXE%
echo UE=%UEEXE% >> "%LOG%"
for %%F in ("%UEEXE%") do set "UEBIN=%%~dpF"
for %%F in ("%UEBIN%..\..") do set "UEROOT=%%~fF"
echo Engine folder: %UEROOT%
echo UEROOT=%UEROOT% >> "%LOG%"
echo.

set "PROJ="
if exist "%USERPROFILE%\Documents\Unreal Projects\QodoraArena456\QodoraArena456.uproject" set "PROJ=%USERPROFILE%\Documents\Unreal Projects\QodoraArena456"
if not defined PROJ if exist "%USERPROFILE%\OneDrive\Documents\Unreal Projects\QodoraArena456\QodoraArena456.uproject" set "PROJ=%USERPROFILE%\OneDrive\Documents\Unreal Projects\QodoraArena456"
if not defined PROJ if exist "C:\QodoraGames\QodoraArena456\QodoraArena456.uproject" set "PROJ=C:\QodoraGames\QodoraArena456"
if not defined PROJ if exist "C:\QodoraGames\QodoraArena456\QodoraArena456\QodoraArena456.uproject" set "PROJ=C:\QodoraGames\QodoraArena456\QodoraArena456"
if not defined PROJ if exist "%USERPROFILE%\Desktop\QodoraArena456\QodoraArena456.uproject" set "PROJ=%USERPROFILE%\Desktop\QodoraArena456"
if not defined PROJ if exist "%USERPROFILE%\Downloads\QodoraArena456\QodoraArena456.uproject" set "PROJ=%USERPROFILE%\Downloads\QodoraArena456"
if not defined PROJ if exist "%USERPROFILE%\Downloads\QodoraArena456\QodoraArena456\QodoraArena456.uproject" set "PROJ=%USERPROFILE%\Downloads\QodoraArena456\QodoraArena456"
for %%D in (D E F) do (
  if not defined PROJ if exist "%%D:\QodoraGames\QodoraArena456\QodoraArena456.uproject" set "PROJ=%%D:\QodoraGames\QodoraArena456"
  if not defined PROJ if exist "%%D:\QodoraArena456\QodoraArena456.uproject" set "PROJ=%%D:\QodoraArena456"
)

if not defined PROJ (
  echo Project folder pelam na.
  echo PROJECT NOT FOUND >> "%LOG%"
  echo.
  echo v1.3 zip-ta C:\QodoraGames\ folder-e extract kore ei bat abar chalao.
  echo Tao na hole Desktop-er Qodora-FIX-LOG.txt pathao.
  pause
  exit /b 1
)

echo Project peyechi: %PROJ%
echo PROJ=%PROJ% >> "%LOG%"
if not exist "%PROJ%\Tools" mkdir "%PROJ%\Tools"
> "%PROJ%\Tools\engine-path.txt" echo %UEROOT%
echo Engine path save hoyeche.
echo.

if exist "%PROJ%\1-OPEN-ME-FIRST-Setup-And-Play.bat" (
  echo Ekhon setup + compile shuru hocche. 5-15 minute lagte pare.
  echo Visual Studio chaile Y chap diye Enter dio.
  echo.
  call "%PROJ%\1-OPEN-ME-FIRST-Setup-And-Play.bat"
) else (
  echo 1-OPEN-ME-FIRST file project-e nai. v1.3 zip abar extract koro.
  echo SETUP BAT MISSING >> "%LOG%"
)

echo.
echo Shesh. Uporer lekhar screenshot pathao, othoba Desktop-er Qodora-FIX-LOG.txt pathao.
pause
