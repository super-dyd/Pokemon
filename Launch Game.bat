@echo off
chcp 65001 >nul 2>&1
title Game Launcher
cd /d "%~dp0"

if not exist "Pokemon.exe" (
    echo [错误] 未找到 Pokemon.exe
    echo 请先编译：双击 test.bat，或执行 cmake --build build
    pause
    exit /b 1
)

echo 启动游戏...
.\Pokemon.exe
pause