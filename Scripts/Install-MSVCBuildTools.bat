@echo off
setlocal
title Install C++ Build Tools for Unreal

echo ============================================================
echo  C++ Build Tools for Unreal Engine (works with VS Code)
echo ============================================================
echo.
echo Right-click this file and choose "Run as administrator"
echo if Windows does not prompt you automatically.
echo.
pause

set "SCRIPT_DIR=%~dp0"
set "INSTALLER=%SCRIPT_DIR%vs_BuildTools.exe"
set "CONFIG=%SCRIPT_DIR%vs-cpp-buildtools.vsconfig"

if not exist "%INSTALLER%" (
    echo Downloading installer...
    powershell -NoProfile -Command "Invoke-WebRequest -Uri 'https://aka.ms/vs/17/release/vs_BuildTools.exe' -OutFile '%INSTALLER%'"
)

if not exist "%INSTALLER%" (
    echo Failed to download installer.
    echo Open in browser: https://visualstudio.microsoft.com/visual-cpp-build-tools/
    pause
    exit /b 1
)

echo Starting Visual Studio Build Tools installer...
echo This installs the C++ compiler only (not the full Visual Studio IDE).
echo.

"%INSTALLER%" --passive --wait --config "%CONFIG%"

if errorlevel 1 (
    echo.
    echo Installer exited with an error. Try running this file as Administrator.
    pause
    exit /b 1
)

echo.
echo ============================================================
echo  Install finished!
echo ============================================================
echo   1. Restart your PC
echo   2. Run: Scripts\GenerateProjectFiles.bat
echo   3. Open Unreal_MMORPG.code-workspace in VS Code
echo   4. Press F5
echo.
pause
