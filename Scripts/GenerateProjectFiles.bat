@echo off
setlocal

REM Edit this path if your UE 5.8 install lives somewhere else.
set "UE_ROOT=D:\UE_5.8"

if not exist "%UE_ROOT%\Engine\Build\BatchFiles\Build.bat" (
    echo Unreal Engine 5.8 not found at: %UE_ROOT%
    echo Install UE 5.8 from Epic Games Launcher, then update UE_ROOT in this script.
    exit /b 1
)

set "PROJECT=%~dp0..\Unreal_MMORPG.uproject"

echo Generating Visual Studio Code project files...
call "%UE_ROOT%\Engine\Build\BatchFiles\Build.bat" -projectfiles -project="%PROJECT%" -game -engine -vscode -progress

if errorlevel 1 (
    echo Project file generation failed.
    exit /b 1
)

echo Done. Open Unreal_MMORPG.code-workspace in VS Code.
