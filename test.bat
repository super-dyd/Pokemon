@echo off
chcp 65001 >nul 2>&1
title 编译并运行游戏

echo ==============================
echo 正在编译...
echo g++ *.cpp class/*.cpp functions/*.cpp -o main -std=c++17 -Wall
echo ==============================

::【只改这一行，全目录一次性编译全部cpp】
g++ *.cpp class/*.cpp functions/*.cpp -o main -std=c++17 -Wall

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