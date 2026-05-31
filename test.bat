@echo off
chcp 65001 >nul 2>&1
title 编译并运行游戏

echo ==============================
echo 正在编译...
echo g++ main.cpp class/*.cpp -o main -std=c++17 -Wall
echo ==============================

:: 编译命令（自动包含class下所有cpp）
g++ main.cpp class/*.cpp -o main -std=c++17 -Wall

:: 判断编译结果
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