@echo off
setlocal

set "UE_ROOT=D:\UE_5.8"

if not exist "%UE_ROOT%\Engine\Build\BatchFiles\Build.bat" (
    echo Unreal Engine 5.8 not found at: %UE_ROOT%
    exit /b 1
)

set "PROJECT=%~dp0..\Unreal_MMORPG.uproject"

echo Building Unreal_MMORPGEditor (Development)...
call "%UE_ROOT%\Engine\Build\BatchFiles\Build.bat" Unreal_MMORPGEditor Win64 Development -Project="%PROJECT%" -WaitMutex

exit /b %ERRORLEVEL%
