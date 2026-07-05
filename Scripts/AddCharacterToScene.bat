@echo off
setlocal
title Add AAO character to scene

set "UE_ROOT=D:\UE_5.8"
set "PROJECT=D:\UnrealMMORPG\Unreal_MMORPG\Unreal_MMORPG.uproject"
set "SCRIPT=D:\UnrealMMORPG\Unreal_MMORPG\Scripts\AddCharacterToScene.py"

echo.
echo Close Unreal Editor first, then this script places the character in your map.
echo.
pause

"%UE_ROOT%\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "%PROJECT%" -ExecutePythonScript="%SCRIPT%" -stdout -unattended -nosplash

echo.
echo Finished. Re-open Unreal_MMORPG.uproject and open AAO_DevSandbox.
pause
