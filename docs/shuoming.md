# 五行宝可梦大冒险 · 项目说明

> 本文档面向“读懂并运行本项目”，包含环境、目录、玩法、系统与数据一览。
> 设计与代码细节（面向对象、设计模式、核心代码）见 [设计详情与核心代码.md](设计详情与核心代码.md)。

---

## 一、项目简介

一款基于 **C++17** 的控制台回合制冒险游戏。玩家操控皮卡丘，通过**掷骰子**在 15×16 的网格地图上探索，
遭遇 8 种宝可梦——既可**对话攻略**（靠好感度免战收服并习得技能），也可**回合制对战**，
一路收集技能与道具，最终挑战最终 Boss **混沌龙**，恢复五行平衡。

- 全部代码位于 `namespace pokemon`；
- 源码按 `entity / world / system / infra / story` 分层，`include/`（头文件）与 `src/`（实现）严格镜像分离；
- 使用 CMake 组织构建，也可用 g++ 一键编译。

---

## 二、技术栈与运行环境

| 项目 | 内容 |
|------|------|
| 开发语言 | C++17 |
| 第三方依赖 | **无**（仅使用 C++ 标准库 STL / iostream） |
| 编译器 | MinGW-w64 g++ ≥ 11，或 MSVC 2019+ |
| 构建工具 | g++ 直接编译，或 CMake ≥ 3.16 |
| 运行平台 | Windows / Linux / macOS（控制台程序） |

---

## 三、目录结构

```
Pokemon/
├── CMakeLists.txt          # CMake 构建脚本（C++17）
├── Launch Game.bat         # 一键启动已编译的 Pokemon.exe
├── test.bat                # 一键编译（g++）并运行
├── README.md               # 项目门面说明
│
├── include/                # 头文件（按模块分层，与 src/ 镜像对应）
│   ├── all_h.h             #   聚合引用全部模块
│   ├── entity/             #   实体层：Pokemon / Skill / skill_derived / monster_derived / item / Element / level / Backpack
│   ├── world/              #   世界层：Map / Player / Event
│   ├── system/             #   系统层：F_all（战斗/背包/菜单）/ Dialogue / BuffEffect
│   ├── infra/              #   基础层：Factory（工厂）/ Dice（骰子）
│   ├── story/              #   剧情层：plot
│   └── tests/              #   测试接口：test_functions
│
├── src/                    # 源文件（与 include/ 一一对应）
│   ├── entity/  world/  system/  infra/  story/
│   └── game/main.cpp       #   程序入口
│
├── tests/                  # 测试实现
│   └── test_functions.cpp
│
├── docs/                   # 文档目录
│   ├── shuoming.md         #   本文件（项目说明）
│   ├── 设计详情与核心代码.md #   设计详情与核心代码
│   ├── study.md            #   学习笔记
│   └── Note.txt            #   开发笔记
│
└── build/                  # 构建产物目录（已被 .gitignore 忽略）
```

---

## 四、快速开始（编译与运行）

本项目无第三方依赖，装好编译器即可运行。详细环境安装见 README 的「环境依赖与从零运行」。

### 方式 A：直接用 g++（最省事）

在项目根目录执行（git-bash / Linux / macOS）：

```bash
g++ -std=c++17 -O2 -Iinclude \
    src/entity/*.cpp src/world/*.cpp src/system/*.cpp src/infra/*.cpp src/story/*.cpp \
    tests/test_functions.cpp src/game/main.cpp \
    -o Pokemon.exe
./Pokemon.exe
```

> `-Iinclude` 必须有：源码用 `#include "entity/Pokemon.h"` 这种带模块前缀的写法。

### 方式 B：CMake

```bash
cmake -S . -B build
cmake --build build
./build/Pokemon.exe
```

### 方式 C：一键脚本

- 双击 **`Launch Game.bat`**：运行根目录已编译的 `Pokemon.exe`；
- 双击 **`test.bat`**：自动执行方式 A 的编译并启动。

---

## 五、核心玩法系统

### 5.1 地图与事件（world）

- 15（宽 `Map::WIDTH`）× 16（高 `Map::HEIGHT`）网格，玩家最多记录 135 步轨迹（`Player::MAX_STEPS`）。
- 事件以基类指针数组 `BaseEvent* eventGrid[HEIGHT][WIDTH]` 存储，`Trigger()` 多态分发。
- 已触发事件用 `unordered_set<string>` 记录（键为 `"x,y"`），`O(1)` 去重，避免重复触发。
- 全图共 **67 个事件点**，包含：Buff 增益（治愈温泉、力量果实…）、Buff 减益（荆棘丛、毒雾沼泽…）、
  道具捡取（能量瓶/生命瓶/攻击瓶/防御瓶/速度瓶/进化包/捆仙索）以及 7 只必遇宝可梦。
- 必遇宝可梦事件（`MustEncounterEvt`）会在玩家经过后**回退坐标强制触发**。

### 5.2 对话攻略（system/Dialogue）

- **出场剧情**：模糊描述敌方外观，让玩家猜测属性并调整技能栏。
- **四轮对话**：每轮 A/B/C 选项（D 选项可取追加线索）。
  - 正确选项：好感度 +2；中性：不变；错误：−1。
- **送礼阶段**：送对喜好礼物好感度 +3，送错 −1。
- **结果判定**：好感度 **≥ 8 → 攻略成功**（免战并习得技能）；否则进入战斗。满好感（10）可获得专属回礼。

### 5.3 战斗系统（system/F_all）

- 回合制，玩家先手、AI 后手；AI 随机选择技能。
- 战斗开始应用属性瓶的待生效加成，结束时清理比例 buff、解除技能封锁、重置道具每战次数。
- **伤害公式**（详见 `Pokemon::takeDamageFrom`）：

  ```
  基础伤害 = floor( ((2*Lv/5 + 2) * 威力 * 攻击 / 防御 / 50) + 2 )
  最终伤害 = floor( 基础伤害 × 属性克制倍率 × (1 + 增伤%) × (1 − 护盾%) )，保底 1 点
  ```

- **Buff**：增伤、护盾通过抽象类 `BuffEffect`（`DamageBoostBuff` / `ShieldBuff`）多态管理；
  另有属性瓶百分比加成、技能封锁（捆仙索）等。
- 战斗日志用 `queue` 按序记录，战斗结束一次性输出。

### 5.4 技能队列（entity/Pokemon）

- 4 个出场技能槽 + 独立能量回复技能（不占技能栏）。
- 所有已学技能进入 `skillQueue`，可在 `s` 界面自由替换出场技能；已解锁技能用 `set` 去重有序保存。

### 5.5 背包与道具（entity/Backpack · item）

- `map<string, Slot>` 实现同名道具堆叠，`vector<string> itemOrder` 维护添加顺序以支持按索引访问。
- 道具分普通型与**限制型**（如攻/防/速属性瓶，含“不可叠加、每战失效、耐药性”规则）。

### 5.6 成长系统（entity/level）

- 击败宝可梦获得经验：`总经验 = (敌等级×100 + 平均基础属性) × Boss倍率`，Boss（等级 ≥ 10）倍率 2.0。
- 升级提升属性（HP +2、能量 +3、攻/防/速 +1）。

### 5.7 剧情（story/plot）

- `printOpeningQuote / printOpeningPlot`：开篇名句与长老叙事。
- `printPlotBeforeMonster / AfterBefriend / AfterDefeat`：每只宝可梦遭遇前/攻略成功/攻略失败后的剧情。
- `printPlotBeforeShadowGuard / BeforeChaosDragon / LoseToChaosDragon / EndingPlot`：小 Boss 与最终 Boss 的分支结局（感化 / 击败）。

---

## 六、宝可梦一览

| 名称 | 属性 | 身份 |
|------|------|------|
| 皮卡丘 | 电 | 玩家初始宝可梦 |
| 钢甲卫 | 金 | 野生宝可梦 |
| 翠叶灵 | 木 | 野生宝可梦 |
| 涟漪贝 | 水 | 野生宝可梦 |
| 炎蹄兽 | 火 | 野生宝可梦 |
| 岩铠熊 | 土 | 野生宝可梦 |
| 暗影守卫 | 暗 | 小 Boss |
| 混沌龙 | 混沌 | 最终 Boss |

---

## 七、技能一览（共 21 种，`entity/skill_derived.h`）

| 分组 | 数量 | 技能 |
|------|------|------|
| 一、无属性辅助 | 3 | 能量回复、防御罩、力量增幅 |
| 二、野生物理 | 5 | 拍打、针叶、水击、飞踢、熊爪 |
| 三、元素攻击 | 6 | 金属爪（金）、藤鞭（木）、天洪（水）、火焰拳（火）、泥巴炸弹（土）、电光球（电） |
| 四、暗影守卫·暗系 | 3 | 暗影拳、恶之波动、黑夜魔影 |
| 五、混沌龙·混沌系 | 4 | 龙息、毁灭爪击、混沌波动、龙威 |

---

## 八、道具一览（共 7 种，`entity/item.h`）

| 道具 | 效果 |
|------|------|
| 能量瓶 | 战斗中回复 5 点能量，每战限 1 次 |
| 生命瓶 | 战斗外回满 HP；战斗中回 3 HP |
| 攻击瓶 / 防御瓶 / 速度瓶 | 限制型：下次战斗对应属性加成（攻/防 +10%、速度 +20%），不可叠加、有耐药性 |
| 进化包 | 永久随机提升一项基础属性 |
| 捆仙索 | 战斗中使用，敌方下回合无法使用技能 |

---

## 九、属性克制（`entity/Element.cpp` 真实倍率）

9 种属性：普通、金、木、水、火、土、电、暗、混沌。克制关系以**倍率矩阵**实现（不是简单的“克制/抵抗”），
`×1.2` 为克制、`×0.8` 为被抗、`×1.0` 为常规。仅列出非 1.0 项：

| 攻击方属性 | 克制（×1.2） | 被抗（×0.8） |
|-----------|--------------|--------------|
| 金属性 | 木 | 火 |
| 木属性 | 水、土 | — |
| 水属性 | 火 | 木、土、电 |
| 火属性 | 金 | 水 |
| 土属性 | 水、电 | 木 |
| 电属性 | 金、水 | 土 |
| 暗属性 | 木、水 | 金、火、电 |
| 混沌 | 普通/金/木/水/火/土/电/暗（除混沌外全部 ×1.2） | — |
| 普通 | — | — |

> 查询由 `getEleRate(攻方属性, 守方属性)` 通过 `unordered_map` 两级查找完成，`O(1)`。

---

## 十、操作说明

| 按键 | 作用 |
|------|------|
| `r` + 回车 | 掷骰子并向前移动 |
| `b` + 回车 | 打开背包 |
| `c` + 回车 | 查看宝可梦信息 |
| `s` + 回车 | 调整出场技能（技能队列） |
| `q` + 回车 | 退出游戏 |
| 数字键 | 选择技能 / 菜单选项 |
| `Y` / `N` | 确认 / 取消 |

地图图例：`○` 玩家位置 · `■` 普通格子 · `!` 事件点。

---

## 十一、代码地图（按模块定位）

| 想了解 | 去看 |
|--------|------|
| 游戏主循环、地图初始化、事件布局 | `src/game/main.cpp` |
| 宝可梦属性 / 技能 / Buff / 伤害计算 | `src/entity/Pokemon.cpp`、`include/entity/Pokemon.h` |
| 技能定义（21 种） | `src/entity/skill_derived.cpp`、`include/entity/skill_derived.h` |
| 宝可梦派生（8 种） | `src/entity/monster_derived.cpp` |
| 道具（7 种） | `src/entity/item.cpp` |
| 属性克制倍率表 | `src/entity/Element.cpp` |
| 战斗 / 背包 / 菜单 | `src/system/F_all.cpp` |
| 对话攻略 | `src/system/Dialogue.cpp` |
| 地图 / 事件触发 | `src/world/Map.cpp`、`src/world/Event.cpp` |
| 工厂模式 | `src/infra/Factory.cpp`、`include/infra/Factory.h` |
| 剧情叙事 | `src/story/plot.cpp` |