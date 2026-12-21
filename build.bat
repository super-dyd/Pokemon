@echo off
chcp 65001 >nul 2>&1
title Pokemon 一键构建（subst 英文盘符，绕开中文路径）

rem ==== 配置区：若 P: 被占用，改成其它空闲盘符，如 Q: R: ====
set "DRIVE=P:"
rem MinGW 安装目录（你的 g++ 在 D:\mingw64\bin）
set "MINGW=D:\mingw64"

for %%I in ("%~dp0.") do set "PROJ=%%~fI"
echo 项目目录: %PROJ%
echo 映射盘符: %DRIVE%

subst %DRIVE% "%PROJ%" >nul 2>&1
if errorlevel 1 (echo [错误] 无法映射 %DRIVE%，可能被占用，请把脚本里 DRIVE 改成其它空闲盘符 & pause & exit /b 1)
if exist "%MINGW%\bin" set "PATH=%MINGW%\bin;%PATH%"

pushd %DRIVE%\
if not exist build (echo === 首次配置 CMake MinGW === & cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_C_COMPILER=%MINGW%/bin/gcc.exe -DCMAKE_CXX_COMPILER=%MINGW%/bin/g++.exe -DCMAKE_MAKE_PROGRAM=%MINGW%/bin/mingw32-make.exe)
echo === 编译 ===
cmake --build build
if exist build\Pokemon.exe (echo === 启动游戏 === & build\Pokemon.exe) else (echo [失败] 未生成 build\Pokemon.exe，请查看上方错误)
popd

subst %DRIVE% /d >nul 2>&1
echo 已取消 %DRIVE% 映射
pause