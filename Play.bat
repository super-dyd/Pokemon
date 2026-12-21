@echo off
chcp 65001 >nul 2>&1
title Pokemon 开始游戏
cd /d "%~dp0"

rem 优先运行最新编译产物 build\Pokemon.exe，其次根目录 Pokemon.exe
set "EXE=build\Pokemon.exe"
if not exist "%EXE%" set "EXE=Pokemon.exe"
if not exist "%EXE%" set "EXE="

if defined EXE (echo 启动游戏... & %EXE%) else (echo [提示] 还没有编译过游戏，请先双击 scripts\build.bat 编译一次，再运行 Play.bat。 & pause)