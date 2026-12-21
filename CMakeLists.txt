cmake_minimum_required(VERSION 3.16)
project(Pokemon LANGUAGES CXX)

# ---- C++ 标准 ----
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# ---- 源文件清单（显式列出，便于维护）----
set(POKEMON_SOURCES
    # 实体：宝可梦 / 技能 / 道具 / 属性 / 等级 / 背包
    src/entity/Pokemon.cpp
    src/entity/Skill.cpp
    src/entity/skill_derived.cpp
    src/entity/monster_derived.cpp
    src/entity/item.cpp
    src/entity/Element.cpp
    src/entity/level.cpp
    src/entity/Backpack.cpp
    # 世界：地图 / 玩家 / 事件
    src/world/Map.cpp
    src/world/Player.cpp
    src/world/Event.cpp
    # 系统：战斗 / 对话 / Buff
    src/system/F_all.cpp
    src/system/Dialogue.cpp
    src/system/BuffEffect.cpp
    # 基础设施：工厂 / 骰子
    src/infra/Factory.cpp
    src/infra/Dice.cpp
    # 剧情
    src/story/plot.cpp
    # 测试
    tests/test_functions.cpp
    # 入口
    src/game/main.cpp
)

add_executable(Pokemon ${POKEMON_SOURCES})

# 头文件根目录：统一使用 <module>/Xxx.h 形式包含
target_include_directories(Pokemon PRIVATE include tests)

if(MSVC)
    # /utf-8：让 MSVC 按 UTF-8 解析源码（本项目源码含中文），避免 C4819/C2001 等编码错误
    target_compile_options(Pokemon PRIVATE /W4 /utf-8)
else()
    target_compile_options(Pokemon PRIVATE -Wall -Wextra)
    if(MINGW)
        target_link_options(Pokemon PRIVATE -static)
    endif()
endif()

set_target_properties(Pokemon PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})