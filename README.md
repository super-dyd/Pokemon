# 宝可梦大冒险项目说明

欢迎来到宝可梦大冒险项目！这是一个结合了地图探索和宝可梦对战的C++控制台游戏。

## 📁 项目结构

### 根目录
- [main.cpp](file:///c:/Users/17790/Desktop/Pokemon/main.cpp) - 游戏入口文件，包含主游戏逻辑和宝可梦对战测试
- [all_h.h](file:///c:/Users/17790/Desktop/Pokemon/all_h.h) - 统一头文件引用，包含所有类和函数的声明
- [Launch Game.bat](file:///c:/Users/17790/Desktop/Pokemon/Launch%20Game.bat) - 一键启动游戏的批处理文件
- [test.bat](file:///c:/Users/17790/Desktop/Pokemon/test.bat) - 测试用批处理文件

### class/ - 核心类目录
包含游戏的所有核心类定义和实现：

- [Skill.h](file:///c:/Users/17790/Desktop/Pokemon/class/Skill.h) / [Skill.cpp](file:///c:/Users/17790/Desktop/Pokemon/class/Skill.cpp) - **技能类**
  - 定义技能名称、威力、属性、消耗
  - 支持属性克制计算

- [Pokemon.h](file:///c:/Users/17790/Desktop/Pokemon/class/Pokemon.h) / [Pokemon.cpp](file:///c:/Users/17790/Desktop/Pokemon/class/Pokemon.cpp) - **宝可梦类**
  - 管理宝可梦属性：名字、等级、生命、攻防等
  - 技能管理（最多4个技能）
  - Buff系统：攻击、防御、速度、生命上限
  - **好感度系统**：0~10范围，支持送礼和回礼机制
  - 显示ASCII血条和技能列表

- [Player.h](file:///c:/Users/17790/Desktop/Pokemon/class/Player.h) / [Player.cpp](file:///c:/Users/17790/Desktop/Pokemon/class/Player.cpp) - **玩家类**
  - 管理玩家当前坐标和起点坐标
  - 路径移动系统
  - 前缀和数组实现路线记录

- [Map.h](file:///c:/Users/17790/Desktop/Pokemon/class/Map.h) / [Map.cpp](file:///c:/Users/17790/Desktop/Pokemon/class/Map.cpp) - **地图类**
  - 二维数组地图（15×16）
  - 四种格子类型：通路(0)、玩家(1)、事件(2)、空格(3)
  - 地图打印和更新功能

- [Dice.h](file:///c:/Users/17790/Desktop/Pokemon/class/Dice.h) / [Dice.cpp](file:///c:/Users/17790/Desktop/Pokemon/class/Dice.cpp) - **骰子类**
  - 随机数生成器
  - 掷骰子功能

- [Element.h](file:///c:/Users/17790/Desktop/Pokemon/class/Element.h) / [Element.cpp](file:///c:/Users/17790/Desktop/Pokemon/class/Element.cpp) - **属性系统**
  - 7种元素：普通、金、木、水、火、土、电
  - 属性克制计算

- [level.h](file:///c:/Users/17790/Desktop/Pokemon/class/level.h) / [level.cpp](file:///c:/Users/17790/Desktop/Pokemon/class/level.cpp) - **等级系统**
  - 经验值管理和升级机制

### functions/ - 游戏功能函数目录
包含游戏的各个功能模块：

- [F_all.h](file:///c:/Users/17790/Desktop/Pokemon/functions/F_all.h) / [F_all.cpp](file:///c:/Users/17790/Desktop/Pokemon/functions/F_all.cpp) - **战斗系统**
  - `oneRoundPlayer()` - 玩家回合（手动选择技能）
  - `oneRoundAI()` - AI回合（随机选择技能）
  - `battle()` - 完整战斗流程

- [Dialogue.h](file:///c:/Users/17790/Desktop/Pokemon/functions/Dialogue.h) / [Dialogue.cpp](file:///c:/Users/17790/Desktop/Pokemon/functions/Dialogue.cpp) - **对话系统**
  - `dialogue()` - 完整对话流程（四轮对话+送礼）
  - `encounterIntro()` - 出场剧情展示
  - `bossIntro()` - Boss出场剧情
  - 暗线线索系统、好感度判定、满好感回礼

### Else/ - 其他文档
- [shuoming.md](file:///c:/Users/17790/Desktop/Pokemon/Else/shuoming.md) - 项目说明文档
- [study.md](file:///c:/Users/17790/Desktop/Pokemon/Else/study.md) - 学习笔记

### version_zip/ - 版本归档
- [Pokemon_0.0.1.zip](file:///c:/Users/17790/Desktop/Pokemon/version_zip/Pokemon_0.0.1.zip) - 历史版本存档

## 🎮 游戏玩法

1. **地图探索** - 玩家在地图上移动，探索不同格子
2. **事件触发** - 走到事件格子触发对话或战斗
3. **对话系统** - 通过四轮对话和送礼提升好感度，成功攻略可习得技能
4. **宝可梦对战** - 与野生宝可梦进行回合制战斗

## 💬 对话系统

- **出场剧情**：展示敌方宝可梦描述，让玩家猜测元素属性
- **暗线线索**：提供三条线索帮助玩家判断属性
- **四轮对话**：每轮选择A/B/C选项（D选项可获取追加线索）
  - 正确选项：好感度+2
  - 中性选项：好感度不变
  - 错误选项：好感度-1
- **好感度提示**：好感度≥5时显示喜好提示
- **送礼阶段**：送对喜好礼物好感度+3，送错-1
- **满好感回礼**：好感度≥10可获得专属回礼

## ⚔️ 战斗系统

- **回合制**：玩家先行动，AI后行动
- **技能选择**：从4个技能中选择1个使用
- **伤害计算**：基础伤害 = floor(((2*Lv/5+2)*威力*攻击/防御/50)+2) × 属性克制倍率
- **属性克制**：金克木、木克土、土克水、水克火、火克金、土克电、电克金水
- **默认技能**：空技能槽会显示"跳个舞"、"讲个笑话"、"微笑"、"发呆"

## 🚀 快速开始

1. 双击 `Launch Game.bat` 启动游戏
2. 或直接编译运行 `main.cpp`

## 📝 开发说明

- 所有头文件通过 `all_h.h` 统一引用
- 战斗逻辑在 `functions/F_all.cpp` 中
- 新增功能建议先规划类结构，再逐步实现
