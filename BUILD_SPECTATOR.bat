@echo off
setlocal enabledelayedexpansion

echo ========================================
echo Ping Pong Pro - Spectator System Build
echo ========================================
echo.

set UE_PATH=C:\Program Files\Epic Games\UE_5.7
set PROJECT_PATH=%~dp0
set PROJECT_NAME=PingPongPro

if not exist "%UE_PATH%\Engine\Build\BatchFiles\Build.bat" (
    echo ERROR: Unreal Engine 5.7 not found at %UE_PATH%
    echo Please install Unreal Engine 5.7 or update UE_PATH variable
    pause
    exit /b 1
)

echo Building Ping Pong Pro with Spectator System...
echo Project Path: %PROJECT_PATH%
echo UE Path: %UE_PATH%
echo.

cd /d "%PROJECT_PATH%"

REM Full build with progress
call "%UE_PATH%\Engine\Build\BatchFiles\Build.bat" ^
    %PROJECT_NAME%Editor ^
    Win64 ^
    Development ^
    -Project="%PROJECT_PATH%%PROJECT_NAME%.uproject" ^
    -Progress

if errorlevel 1 (
    echo ERROR: Build failed
    echo Check compilation_output.log for details
    pause
    exit /b 1
)

echo.
echo ========================================
echo ✅ Build Complete!
echo ========================================
echo.
echo Spectator System classes available:
echo  • APingPongOnlineManager
echo  • ASpectatorPawn
echo  • ASpectatorChatManager
echo  • ASpectatorExample
echo.
echo Next steps:
echo 1. Open PingPongPro.uproject in Unreal Editor 5.7
echo 2. Place APingPongOnlineManager in your game level
echo 3. Set Ball, Paddle1, Paddle2 references
echo 4. Test the spectator system
echo.
pause
