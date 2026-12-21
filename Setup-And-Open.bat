@echo off
title Qodora Arena 456 v1.3 - Setup and Play
echo ============================================================
echo  Qodora Arena 456 v1.3 - UE5 Full Project
echo  AGE EI FILE-TAI CHALAO. .uproject / Epic Launcher theke
echo  direct open korle "game module could not be found" error asbe.
echo  This finds Unreal, installs C++ tools if you say Y, compiles,
echo  imports voice/sound/characters, then opens the editor.
echo  First run can take 5-15 min (more if VS installs). Do not close.
echo ============================================================
powershell -STA -NoProfile -ExecutionPolicy Bypass -File "%~dp0Tools\Setup-And-Open.ps1"
echo.
echo Editor khulle: sobuj Play button, Enter = Red Light Green Light.
echo 1-9 = other games, Esc = menu.
pause
