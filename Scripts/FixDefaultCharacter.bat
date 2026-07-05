@echo off
setlocal
title Fix default mannequin character (D: project)

set "UE=D:\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe"
set "PROJECT=D:\UnrealMMORPG\Unreal_MMORPG\Unreal_MMORPG.uproject"
set "SCRIPT=D:\UnrealMMORPG\Unreal_MMORPG\Scripts\FixDefaultCharacter.py"

echo.
echo Project: %PROJECT%
echo Close Unreal Editor first.
echo.
pause

"%UE%" "%PROJECT%" -ExecutePythonScript="%SCRIPT%" -stdout -unattended -nosplash

echo.
echo Done. Open: D:\UnrealMMORPG\Unreal_MMORPG\Scripts\OpenProject.bat
pause
