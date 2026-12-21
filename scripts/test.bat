@echo off
chcp 65001 >nul 2>&1
title Pokemon 编译备选（g++ 方式，subst 英文盘符）

rem ==== 配置区：若 P: 被占用，改成其它空闲盘符 ====
set "DRIVE=P:"
set "MINGW=D:\mingw64"

for %%I in ("%~dp0..") do set "ROOT=%%~fI"

subst %DRIVE% "%ROOT%" >nul 2>&1
if errorlevel 1 (echo [错误] 无法映射 %DRIVE%，请把脚本里 DRIVE 改成其它空闲盘符 & pause & exit /b 1)
if exist "%MINGW%\bin" set "PATH=%MINGW%\bin;%PATH%"

pushd %DRIVE%\
echo === 用 g++ 直接编译（备选方式）===
g++ -std=c++17 -O2 -Iinclude src/entity/*.cpp src/world/*.cpp src/system/*.cpp src/infra/*.cpp src/story/*.cpp tests/test_functions.cpp src/game/main.cpp -o Pokemon.exe
if exist Pokemon.exe (echo [成功] 已生成 Pokemon.exe) else (echo [失败] 编译失败，请查看上方错误)
popd

subst %DRIVE% /d >nul 2>&1
pause