@echo off
chcp 65001 >nul 2>&1
title 编译并运行游戏

echo ==============================
echo 正在编译...
echo g++ *.cpp class/*.cpp functions/*.cpp -o main -std=c++17 -Wall -static
echo ==============================

g++ *.cpp class/*.cpp functions/*.cpp -o main -std=c++17 -Wall -static

if %errorlevel% equ 0 (
    echo ✅ 编译成功！
    echo 🎮 启动游戏...
    echo ==============================
    main.exe
) else (
    echo ❌ 编译失败！请检查代码
)

echo ==============================
pause