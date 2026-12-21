@echo off
chcp 65001 >nul 2>&1
title Pokemon 编译（subst 英文盘符 + CMake + MinGW）

rem ==== 配置区：若 P: 被占用，改成其它空闲盘符，如 Q: R: ====
set "DRIVE=P:"
rem MinGW 安装目录（g++ 在 D:\mingw64\bin）
set "MINGW=D:\mingw64"

rem 项目根 = 本脚本所在目录(scripts)的上一级
for %%I in ("%~dp0..") do set "ROOT=%%~fI"
echo 项目根目录: %ROOT%
echo 映射盘符: %DRIVE%

subst %DRIVE% "%ROOT%" >nul 2>&1
if errorlevel 1 (echo [错误] 无法映射 %DRIVE%，可能被占用，请把脚本里 DRIVE 改成其它空闲盘符 & pause & exit /b 1)
if exist "%MINGW%\bin" set "PATH=%MINGW%\bin;%PATH%"

pushd %DRIVE%\
if not exist build (echo === 首次配置 CMake MinGW === & cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_C_COMPILER=%MINGW%/bin/gcc.exe -DCMAKE_CXX_COMPILER=%MINGW%/bin/g++.exe -DCMAKE_MAKE_PROGRAM=%MINGW%/bin/mingw32-make.exe)
echo === 编译 ===
cmake --build build
if exist build\Pokemon.exe (echo [成功] 已生成 build\Pokemon.exe，回到根目录双击 Play.bat 即可游玩) else (echo [失败] 未生成 exe，请查看上方错误)
popd

subst %DRIVE% /d >nul 2>&1
pause