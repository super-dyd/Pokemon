# 五行宝可梦大冒险 · Pokemon

一款基于 **C++17** 的控制台回合制冒险游戏。玩家操控皮卡丘，通过掷骰子在网格地图上探索，
遭遇野生宝可梦——既可以**对话攻略**（靠好感度免战收服），也可以**回合制对战**；
一路收集技能与道具，最终挑战最终 Boss **混沌龙**，恢复五行平衡。

项目采用 CMake 组织构建，代码按 `entity / world / system / infra / story` 分层，全部位于 `pokemon` 命名空间下。

---

## 🎮 游戏特色

- **掷骰子探索**：15 × 16 的网格地图，掷骰子决定前进步数，落脚点触发事件。
- **五行克制**：金、木、水、火、土 + 电、暗、混沌，共 9 种属性，包含相生相克关系。
- **对话攻略**：四轮对话 + 送礼，累积好感度；攻略成功可**免战并习得技能**。
- **技能队列**：最多 4 个出场技能，可从已学技能队列自由替换、组建流派。
- **丰富事件**：全图共 **67 个事件点**，涵盖增益温泉、减益陷阱、道具捡取与必遇宝可梦。
- **面向对象 + 设计模式**：抽象基类（技能/道具/事件/Buff）+ 策略模式 + 工厂模式，易扩展。

---

## 🚀 怎么玩（最快上手）

| 你想做什么 | 双击哪个 | 说明 |
|-----------|---------|------|
| **玩游戏** | 根目录 **`Play.bat`** | 直接运行已编译好的游戏，**不需要重新编译** |
| **第一次 / 改了代码后编译** | `scripts\build.bat` | 自动完成配置 + 编译，生成 `build\Pokemon.exe` |

> 核心结论：**编译只做一次**。编译好之后平时双击 `Play.bat` 就能玩；
> 只有当你修改了 `.cpp` / `.h` 源码后，才需要重新双击 `scripts\build.bat` 编一次。

---

## 📁 目录结构

```
Pokemon/
├── CMakeLists.txt          # CMake 构建脚本（C++17）
├── Play.bat                # ⭐游玩入口：运行已编译好的游戏（平时只需双击它）
├── README.md               # 本文件
│
├── scripts/                # 构建脚本目录（所有“编译相关”的 bat 都收在这里）
│   ├── build.bat           #   ⭐主构建：subst 英文盘符 + CMake + MinGW（首次/改代码后双击）
│   └── test.bat            #   备选构建：g++ 直接编译（不依赖 CMake）
│
├── include/                # 头文件目录（按模块分层）
│   ├── all_h.h             #   统一头文件引用（聚合全部模块）
│   ├── entity/             #   实体层：宝可梦 / 技能 / 道具 / 属性 / 等级 / 背包
│   │   ├── Pokemon.h  Skill.h  skill_derived.h  monster_derived.h
│   │   ├── item.h     Element.h  level.h  Backpack.h
│   ├── world/              #   世界层：地图 / 玩家 / 事件
│   │   ├── Map.h  Player.h  Event.h
│   ├── system/             #   系统层：战斗 / 对话 / Buff 效果
│   │   ├── F_all.h  Dialogue.h  BuffEffect.h
│   ├── infra/              #   基础设施层：工厂 / 骰子
│   │   ├── Factory.h  Dice.h
│   ├── story/              #   剧情层：主线叙事
│   │   └── plot.h
│   └── tests/              #   测试接口
│       └── test_functions.h
│
├── src/                    # 源文件目录（与 include/ 一一对应）
│   ├── entity/             #   Pokemon/Skill/item/Element/level/Backpack 等 .cpp
│   ├── world/              #   Map/Player/Event .cpp
│   ├── system/             #   F_all/Dialogue/BuffEffect .cpp
│   ├── infra/              #   Factory/Dice .cpp
│   ├── story/              #   plot .cpp
│   └── game/               #   main.cpp（程序入口）
│
├── tests/                  # 测试代码
│   └── test_functions.cpp
│
├── docs/                   # 文档目录
│   ├── shuoming.md         #   完整项目说明（玩法 + 面向对象详解）
│   ├── 设计详情与核心代码.md #   设计详情、设计模式与核心代码展示
│   ├── study.md            #   学习笔记
│   └── Note.txt            #   开发笔记
│
└── build/                  # 构建产物目录（含 Pokemon.exe，已被 .gitignore 忽略）
```

> 说明：`include/` 与 `src/` 严格镜像对应，头文件通过 `<module>/Xxx.h` 形式包含
> （例如 `#include "entity/Pokemon.h"`，由 `-Iinclude` 提供头文件根目录）。

---

## 🛠️ 环境依赖与从零运行（Requirements）

本项目**没有任何第三方库依赖**，只使用 C++ 标准库（STL、iostream），
因此不需要 pip / npm / vcpkg 之类的包管理器——**装好编译器就能跑**。

### 依赖清单（相当于 requirements）

| 依赖 | 版本要求 | 是否必需 | 说明 |
|------|----------|----------|------|
| C++ 编译器 | 支持 **C++17**（推荐 MinGW-w64 g++ ≥ 11，或 MSVC 2019+） | ✅ 必需 | 仅依赖 C++ 标准库，无第三方包 |
| CMake | ≥ 3.16 | 可选 | 用 `scripts\build.bat` 构建时需要 |

> 已验证环境：Windows 11 + MinGW-w64 **g++ 15.1.0** + CMake 4.4.4。

### 第 1 步：安装编译器（Windows 推荐 MinGW-w64）

1. 安装 MSYS2，或直接下载 **w64devkit / MinGW-w64** 便携版；
2. 将 `...\mingw64\bin` 目录加入系统环境变量 `PATH`；
3. 新开终端验证：

   ```bash
   g++ --version        # 应输出 g++ (x86_64...) 且版本 ≥ 11
   ```

> Linux：`sudo apt install build-essential`；macOS：`xcode-select --install`。

### 第 2 步：编译（第一次、或改了源码后）

**推荐：双击 `scripts\build.bat`** —— 它会自动用 `subst` 映射英文盘符、再用 CMake + MinGW 编译，
全程无需手动敲命令，最后生成 `build\Pokemon.exe`。

> 若脚本里默认的 `MINGW=D:\mingw64` 或盘符 `P:` 与你的环境不符，打开 `scripts\build.bat` 改一下顶部两行即可。

也可以手动用命令行（**须在纯英文路径下**，中文路径请用上面的脚本）：

```bash
# 方式 A：直接用 g++（无需 CMake）
g++ -std=c++17 -O2 -Iinclude \
    src/entity/*.cpp src/world/*.cpp src/system/*.cpp src/infra/*.cpp src/story/*.cpp \
    tests/test_functions.cpp src/game/main.cpp -o Pokemon.exe

# 方式 B：CMake
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build          # 产物：build/Pokemon.exe
```

### 第 3 步：运行 / 游玩

**双击根目录 `Play.bat`** 即可（它会自动优先运行最新的 `build\Pokemon.exe`）。

也可命令行直接运行：

```bash
build\Pokemon.exe       # CMake 构建的产物（scripts\build.bat 生成）
Pokemon.exe             # g++ 方式 A 生成的产物
```

### Windows 中文路径提示（重要）

若项目放在**含中文或 `C++` 等特殊字符**的路径下（例如 `D:\桌面\...\C++\Pokemon`），
MSVC 与 mingw32-make 会因编码问题构建失败（报 `MSB4018` 或 `Illegal byte sequence`）。
`scripts\build.bat` 已内置 `subst` 英文盘符方案自动规避此问题；
如要手动处理：`subst P: "你的项目路径"`，之后统一用 `P:\` 路径构建，用完 `subst P: /d` 取消。

---

## ⌨️ 操作说明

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

## 🧩 核心系统概览

### 1. 地图与事件（world）
- 15（宽）× 16（高）网格，玩家最多记录 135 步轨迹（`Player::MAX_STEPS`）。
- 事件通过基类指针数组 `BaseEvent* eventGrid[HEIGHT][WIDTH]` 存储，`Trigger()` 多态分发。
- 已触发事件用 `unordered_set` 记录，`O(1)` 去重，避免重复触发。
- 必遇宝可梦事件（`MustEncounterEvt`）会在玩家经过后回退坐标强制触发。

### 2. 对话攻略（system/Dialogue）
- **出场剧情**：模糊描述敌方外观，让玩家猜测属性并调整技能。
- **四轮对话**：每轮 A/B/C 选项（D 可取追加线索）。
  - 正确选项：好感度 +2；中性：不变；错误：−1。
- **送礼阶段**：送对喜好礼物 +3，送错 −1。
- **结果判定**：好感度 **≥ 8 → 攻略成功**（免战并习得技能）；否则进入战斗。满好感（10）可获得专属回礼。

### 3. 战斗系统（system/F_all）
- 回合制，玩家先手、AI 后手；AI 随机选择技能。
- **伤害公式**：`floor(((2*Lv/5 + 2) * 威力 * 攻击 / 防御 / 50) + 2) × 属性克制倍率`。
- **属性克制**：金→木、木→土、土→水、水→火、火→金；土克电、电克金/水；暗与混沌无克制关系。
- **Buff**：增伤、护盾通过抽象类 `BuffEffect` 多态管理；另有属性瓶百分比加成、技能封锁（捆仙索）等。
- 战斗日志使用 `queue` 按序记录，战后一次性输出。

### 4. 技能队列（entity/Pokemon）
- 4 个出场技能槽 + 独立能量回复技能（不占技能栏）。
- 所有已学技能进入 `skillQueue`，可在 `s` 界面自由替换出场技能；已解锁技能用 `set` 去重有序保存。

### 5. 背包与道具（entity/Backpack · item）
- `map` 实现同名道具堆叠，`vector` 维护添加顺序以支持按索引访问。
- 道具分普通型与**限制型**（如属性瓶，含耐药性、每战限次等规则）。

### 6. 成长系统（entity/level）
- 击败宝可梦获得经验，升级提升属性（HP +2、能量 +3、攻/防/速 +1）。

---

## 🐲 宝可梦一览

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

## ⚔️ 技能一览（共 21 种）

| 分组 | 数量 | 技能 |
|------|------|------|
| 无属性辅助 | 3 | 能量回复、防御罩、力量增幅 |
| 野生物理 | 5 | 拍打、针叶、水击、飞踢、熊爪 |
| 元素攻击 | 6 | 金属爪（金）、藤鞭（木）、天洪（水）、火焰拳（火）、泥巴炸弹（土）、电光球（电） |
| 暗影守卫·暗系 | 3 | 暗影拳、恶之波动、黑夜魔影 |
| 混沌龙·混沌系 | 4 | 龙息、毁灭爪击、混沌波动、龙威 |

---

## 🎒 道具一览（共 7 种）

| 道具 | 效果 |
|------|------|
| 能量瓶 | 战斗中回复 5 点能量，每战限 1 次 |
| 生命瓶 | 战斗外回满 HP；战斗中回 3 HP |
| 攻击瓶 / 防御瓶 / 速度瓶 | 限制型：下次战斗对应属性加成（攻/防 +10%、速度 +20%），不可叠加、有耐药性 |
| 进化包 | 永久随机提升一项基础属性 |
| 捆仙索 | 战斗中使用，敌方下回合无法使用技能 |

---

## 🏗️ 技术架构

- **语言 / 命名空间**：C++17，所有类型位于 `namespace pokemon`。
- **分层模块化**：`entity / world / system / infra / story` 各司其职，`include/` 与 `src/` 镜像分离。
- **面向对象三大特性**：
  - 封装：私有数据 + 受控接口（如 `setFavorability` 边界保护、`takeDamage` 保底）。
  - 继承：`Skill / Item / BaseEvent / BuffEffect / Pokemon` 均有派生体系。
  - 多态：抽象基类 + 虚函数，事件、技能、道具、Buff 统一接口、动态绑定。
- **设计模式**：
  - **策略模式**：`BaseEvent / Skill / Item / BuffEffect` 定义算法族，运行时可替换。
  - **工厂模式**：`SkillFactory / ItemFactory / PokemonFactory / EventFactory` 统一对象创建，
    支持按枚举或按名称创建，与策略模式配合实现「创建与使用分离」。
- **容器运用**：`map` + `vector`（背包）、`unordered_set`（事件去重）、`unordered_map`（属性克制表）、
  `queue`（战斗日志）、`set`（技能解锁）。
- **异常处理**：索引越界抛 `std::out_of_range`、除零抛 `std::runtime_error`，
  由 `main` 顶层 `try-catch` 分级捕获，保证程序优雅退出。

---

## 📚 文档索引

| 文档 | 内容 |
|------|------|
| [docs/shuoming.md](docs/shuoming.md) | 完整项目说明：玩法、类结构、面向对象四大特性详解 |
| [docs/设计详情与核心代码.md](docs/设计详情与核心代码.md) | 设计详情、设计模式应用与核心代码展示 |
| [docs/地图与事件多态原理.md](docs/地图与事件多态原理.md) | 地图 / 事件机制与多态原理详解（通俗版） |
| [docs/study.md](docs/study.md) | 学习笔记（语法、工厂模式等） |
| [docs/Note.txt](docs/Note.txt) | 开发过程中的随手笔记 |

---

## 📝 开发说明

- 统一通过 `include/all_h.h` 聚合引用各模块头文件；新增源文件时在 `CMakeLists.txt` 的 `POKEMON_SOURCES` 中登记。
- 新增宝可梦 / 技能 / 道具 / 事件：继承对应基类，并在相应工厂中添加分支即可，无需改动调用方。
- 测试接口见 `include/tests/test_functions.h`（如 `testDerivedMonsters()`、`testItemSystem()`），
  默认在 `main.cpp` 中被注释，需要时可手动启用。
- **构建脚本**：`scripts\build.bat`（主，CMake+MinGW）、`scripts\test.bat`（备选，g++）；
  **游玩脚本**：根目录 `Play.bat`。
- 开发语言：C++17 · 编译器：MinGW-w64 / MSVC。
