@echo off
chcp 65001 >nul 2>&1
title 编译并运行游戏
cd /d "%~dp0"

echo ==============================
echo 编译中（C++17，include/src 结构）...
echo ==============================

g++ -std=c++17 -O2 -Iinclude ^
    src/entity/*.cpp src/world/*.cpp src/system/*.cpp src/infra/*.cpp src/story/*.cpp ^
    tests/test_functions.cpp src/game/main.cpp ^
    -o Pokemon.exe

if %errorlevel% equ 0 (
    echo 编译成功，启动游戏...
    .\Pokemon.exe
) else (
    echo 编译失败，请检查上方错误信息
)
pause