# Pokemon 宝可梦回合制游戏

## 游戏简介

这是一款基于 C++ 控制台的宝可梦回合制 RPG 游戏。玩家操控一只皮卡丘，在地图上探索、与野生宝可梦战斗、通过对话攻略宝可梦，最终挑战 Boss 混沌龙。

---

## 项目结构

```
Pokemon/
├── main.cpp              # 游戏入口，主循环逻辑
├── all_h.h               # 统一头文件引用
├── Launch Game.bat       # 一键启动批处理
├── test.bat              # 测试批处理
├── .clangd               # Clangd 配置
├── .gitignore            # Git 忽略配置
├── Note.txt              # 开发笔记
├── README.md             # 项目说明
├── class/                # 核心类目录
│   ├── Backpack.h/cpp    # 背包系统（道具堆叠管理）
│   ├── BuffEffect.h/cpp  # Buff效果抽象类（多态设计）
│   ├── Dice.h/cpp        # 骰子类（随机数生成）
│   ├── Element.h/cpp     # 属性系统（7种元素克制）
│   ├── Event.h/cpp       # 事件系统（多态设计）
│   ├── Factory.h/cpp     # 工厂模式（统一对象创建）
│   ├── Map.h/cpp         # 地图类（15×16二维数组）
│   ├── Player.h/cpp      # 玩家类（坐标、路径、背包）
│   ├── Pokemon.h/cpp     # 宝可梦核心类
│   ├── Skill.h/cpp       # 技能抽象基类
│   ├── item.h/cpp        # 道具系统
│   ├── level.h/cpp       # 等级系统（经验值管理）
│   ├── monster_derived.h/cpp  # 宝可梦派生类（7种）
│   └── skill_derived.h/cpp    # 技能派生类（21种）
├── functions/            # 功能函数目录
│   ├── Dialogue.h/cpp    # 对话系统（四轮对话+送礼）
│   ├── F_all.h/cpp       # 战斗系统（回合制战斗）
│   └── test_functions.h/cpp   # 测试函数
└── Else/                 # 文档目录
    ├── shuoming.md       # 项目说明文档
    └── study.md          # 学习笔记
```

---

## 核心类说明

### class/Pokemon.h — 宝可梦核心类

| 属性/系统 | 说明 |
|-----------|------|
| 基础属性 | 名字、等级、HP、能量、攻击、防御、速度、属性 |
| 好感度系统 | 0~10范围，支持送礼和回礼机制 |
| Buff系统 | 攻击/防御/速度/最大HP加成、增伤比例、护盾减免 |
| 属性瓶加成 | 攻击/防御/速度百分比加成 |
| 技能封锁 | 捆仙索效果 |
| 技能栏 | 4个技能槽 + 独立能量回复技能 |
| 性格系统 | 虚函数 `getPersonality()`，派生类重写实现差异化描述 |

### class/Event.h — 事件系统

| 事件类型 | 说明 |
|----------|------|
| BaseEvent | 事件基类（统一虚接口） |
| ItemEvt | 道具事件 |
| TalkEvt | NPC对话事件 |
| TeleportEvt | 传送事件 |
| EncounterEvt | 宝可梦遭遇事件 |
| BossEvt | Boss遭遇事件 |
| MustEncounterEvt | 必遇事件（强制触发+回退） |
| BuffEvent | Buff/减益事件 |

### class/item.h — 道具系统

| 道具 | 效果 |
|------|------|
| EnergyBottle | 战斗中回复5能量，每战限1次 |
| LifeBottle | 战斗外回满HP，战斗中回3HP |
| AttackBottle | 下次战斗攻击+10%（限制型） |
| DefenseBottle | 下次战斗防御+10%（限制型） |
| SpeedBottle | 下次战斗速度+20%（限制型） |
| EvolutionPack | 永久提升一项基础属性 |
| TrapRope | 敌方下回合无法使用技能 |

### class/skill_derived.h — 技能系统

| 分组 | 技能数 | 说明 |
|------|--------|------|
| 无属性辅助技能 | 3 | 能量回复、防御罩、力量增幅 |
| 野生宝可梦物理技能 | 5 | 拍打、针叶、水击、飞踢、熊爪 |
| 元素攻击技能 | 6 | 金属爪、藤鞭、天洪、火焰拳、泥巴炸弹、电光球 |
| 暗影守卫暗系技能 | 3 | 暗影拳、恶之波动、黑夜魔影 |
| 混沌龙混沌技能 | 4 | 龙息、毁灭爪击、混沌波动、龙威 |

---

## 核心玩法

### 1. 地图探索
- 15×16 二维地图，掷骰子决定移动步数
- 路径移动系统，前缀和数组记录路线
- 事件点触发：宝可梦遭遇、Buff效果、传送等
- 到达终点坐标完成游戏

### 2. 战斗系统
- 回合制战斗，玩家先行动，AI后行动
- 元素克制：金克木、木克土、土克水、水克火、火克金、土克电、电克金水
- 伤害公式：`floor(((2*Lv/5+2)*威力*攻击/防御/50)+2) × 属性克制倍率`
- Buff系统：增伤/护盾/属性瓶加成

### 3. 对话攻略
- 四轮对话 + 送礼机制
- 好感度 0~10，正确选项+2，错误-1
- 送对喜好礼物+3，送错-1
- 满好感可获得专属回礼

### 4. 成长系统
- 击败宝可梦获得经验值
- 升级提升属性（HP+2、能量+3、攻/防/速+1）
- 攻略成功可学习元素技能

---

## 宝可梦一览

| 名称 | 属性 | 类型 |
|------|------|------|
| 皮卡丘 | 电 | 玩家初始宝可梦 |
| 钢甲卫 | 金 | 野生宝可梦 |
| 翠叶灵 | 木 | 野生宝可梦 |
| 涟漪贝 | 水 | 野生宝可梦 |
| 炎蹄兽 | 火 | 野生宝可梦 |
| 岩铠熊 | 土 | 野生宝可梦 |
| 暗影守卫 | 暗 | 小Boss |
| 混沌龙 | 混沌 | 最终Boss |

---

## 操作说明

- `r` + 回车 - 掷骰子移动
- `b` + 回车 - 打开背包
- `c` + 回车 - 查看宝可梦
- `q` + 回车 - 退出游戏
- 数字键 - 选择技能/菜单选项
- `Y/N` - 确认/取消

---

## 运行方式

双击 `Launch Game.bat` 启动游戏（无需安装 MinGW）

---

## 一、基础核心

### ◈ 类与对象：万物皆对象

项目将游戏中的所有实体抽象为独立对象，每个对象封装了自身的属性和行为：

| 对象类型 | 所属文件 | 核心属性 | 核心方法 |
|----------|----------|----------|----------|
| **Pokemon** | [Pokemon.h](file:///C:/Users/17790/Desktop/Pokemon/class/Pokemon.h) | 名字、等级、HP、能量、攻击、防御、速度、属性、好感度、Buff状态、性格 | `useSkill()`、`takeDamage()`、`heal()`、`addExp()`、`displayInfo()`、`getPersonality()` |
| **Player** | [Player.h](file:///C:/Users/17790/Desktop/Pokemon/class/Player.h) | 坐标、路径记录、背包、宝可梦 | `move()`、`getPosAt()`、`setPokemon()` |
| **Map** | [Map.h](file:///C:/Users/17790/Desktop/Pokemon/class/Map.h) | 二维网格、事件网格 | `print()`、`update()`、`triggerEvent()` |
| **Skill** | [Skill.h](file:///C:/Users/17790/Desktop/Pokemon/class/Skill.h) | 名字、威力、属性、消耗、Buff类型 | `getDamage()`、`getName()` |
| **Item** | [item.h](file:///C:/Users/17790/Desktop/Pokemon/class/item.h) | 名字、描述、类型、使用限制 | `use()`、`canUseNow()` |
| **Backpack** | [Backpack.h](file:///C:/Users/17790/Desktop/Pokemon/class/Backpack.h) | 道具映射、添加顺序 | `addItem()`、`useItem()`、`display()` |

**生命周期管理示例**：
- 对象创建：`Pokemon* myPoke = new Pokemon("皮卡丘", 10, ...)`（[main.cpp:23](file:///C:/Users/17790/Desktop/Pokemon/main.cpp#L23)）
- 对象使用：通过 `myPoke->useSkill(0)` 调用技能、`myPoke->displayInfo()` 展示信息
- 对象销毁：`delete myPoke`（[main.cpp:146](file:///C:/Users/17790/Desktop/Pokemon/main.cpp#L146)），析构函数自动释放技能资源

---

### ◈ 封装：数据隐藏与访问控制

项目严格遵循封装原则，将数据设为私有（private），通过公共接口（public）提供受控访问：

**Pokemon类封装示例**（[Pokemon.h](file:///C:/Users/17790/Desktop/Pokemon/class/Pokemon.h)）：

```cpp
class Pokemon {
private:
    string name;       // 私有数据成员
    int hp;
    int maxHp;
    int energy;
    int attack;
    int defense;
    int speed;
    int favorability;
    Skill* skills[4];
    
public:
    // Getter方法：只读访问
    string getName() const { return name; }
    int getHp() const { return hp; }
    int getAttack() const { return attack; }
    
    // Setter方法：受控修改，带边界检查
    void setFavorability(int val) {
        favorability = val;
        if (favorability < 0) favorability = 0;   // 下限保护
        if (favorability > 10) favorability = 10; // 上限保护
    }
    
    // 业务方法：封装复杂逻辑
    void takeDamage(int damage) {
        int actualDamage = damage - getEffectiveDefense();
        if (actualDamage < 0) actualDamage = 0;
        hp -= actualDamage;
        if (hp < 0) hp = 0;  // HP保底
    }
};
```

**Backpack类封装示例**（[Backpack.h](file:///C:/Users/17790/Desktop/Pokemon/class/Backpack.h)）：

```cpp
class Backpack {
private:
    struct Slot {           // 私有内部结构体，外部不可见
        Item* item;
        int count;
    };
    map<string, Slot> itemsMap;  // 私有数据，实现堆叠逻辑
    vector<string> itemOrder;
    
public:
    void addItem(Item* item);    // 公共接口，自动处理堆叠
    bool useItem(int index, Pokemon* target, UseScene scene);
    void display() const;        // 公共接口，格式化输出
};
```

**封装的优势**：
- **数据安全**：外部无法直接修改私有成员，避免非法操作（如HP设为负数）
- **接口稳定**：内部实现可自由修改，不影响外部调用
- **逻辑内聚**：相关数据和操作集中在同一类中

---

### ◈ 继承：代码复用与层级扩展

项目构建了多层次的继承体系，最大化代码复用：

#### 1. 技能继承体系（[skill_derived.h](file:///C:/Users/17790/Desktop/Pokemon/class/skill_derived.h)）

```
Skill（基类）
├── EnergyRecover    // 能量回复
├── DefenseShield    // 防御罩
├── PowerBoost       // 力量增幅
├── Slap             // 拍打
├── NeedleLeaf       // 针叶
├── ...（共21种派生技能）
```

**派生技能示例**：

```cpp
class PowerBoost : public Skill {
public:
    PowerBoost() : Skill("力量增幅", 1, "-", 0, "下回合增伤50%", 1, 2) {}
};

class MetalClaw : public Skill {
public:
    MetalClaw() : Skill("金属爪", 4, "金", 3) {}
};
```

#### 2. 宝可梦继承体系（[monster_derived.h](file:///C:/Users/17790/Desktop/Pokemon/class/monster_derived.h)）

```
Pokemon（基类）
├── Monster_Gold     // 钢甲卫（金属性）
├── Monster_Wood     // 翠叶灵（木属性）
├── Monster_Water    // 涟漪贝（水属性）
├── Monster_Fire     // 炎蹄兽（火属性）
├── Monster_Earth    // 岩铠熊（土属性）
├── Monster_Shadow   // 暗影守卫（小Boss）
└── Monster_Chaos    // 混沌龙（最终Boss）
```

**派生宝可梦示例**（[monster_derived.cpp](file:///C:/Users/17790/Desktop/Pokemon/class/monster_derived.cpp)）：

```cpp
class Monster_Gold : public Pokemon {
public:
    Monster_Gold() : Pokemon("钢甲卫", 10, 40, 120, 8, 15, 6, "金") {
        setElementId(GOLD);
        setSkill(0, new Slap());
        setSkill(1, new MetalClaw());
        setSkill(2, new DefenseShield());
        setSkill(3, new Skill("发呆", 0, "普通", NORMAL, 0, 0));
        setLikedGift("金属护符");
        setGiftReply("钢甲卫的鳞片", "防御力永久+2");
        setPersonality("性格坚毅，坚如磐石。");
    }
    string getPersonality() const override { return "性格坚毅，坚如磐石。"; }
};
```

**性格虚函数重写示例**（体现多态）：

| 宝可梦 | 性格描述 |
|--------|----------|
| 钢甲卫 | 性格坚毅，坚如磐石。 |
| 翠叶灵 | 性格温和，亲近自然。 |
| 涟漪贝 | 性格柔和，以柔克刚。 |
| 炎蹄兽 | 性格热血，永不言退。 |
| 岩铠熊 | 性格稳重，厚积薄发。 |
| 暗影守卫 | 性格阴沉，来去如风。 |
| 混沌龙 | 性格狂暴，毁灭一切秩序。 |

#### 3. 道具继承体系（[item.h](file:///C:/Users/17790/Desktop/Pokemon/class/item.h)）

```
Item（基类，纯虚函数use()）
├── EnergyBottle     // 能量瓶
├── LifeBottle       // 生命瓶
├── AttackBottle     // 攻击瓶
├── DefenseBottle    // 防御瓶
├── SpeedBottle      // 速度瓶
├── EvolutionPack    // 进化包
└── TrapRope         // 捆仙索
```

#### 4. 事件继承体系（[Event.h](file:///C:/Users/17790/Desktop/Pokemon/class/Event.h)）

```
BaseEvent（基类，虚函数Trigger()）
├── ItemEvt               // 道具事件
├── TalkEvt               // 对话事件
├── TeleportEvt           // 传送事件
├── EncounterEvt          // 遭遇事件
├── BossEvt               // Boss事件
├── MustEncounterEvt      // 必遇事件（二级基类）
│   ├── EncounterGold     // 钢甲卫遭遇
│   ├── EncounterWood     // 翠叶灵遭遇
│   ├── EncounterWater    // 涟漪贝遭遇
│   ├── EncounterFire     // 炎蹄兽遭遇
│   ├── EncounterEarth    // 岩铠熊遭遇
│   ├── EncounterShadow   // 暗影守卫遭遇
│   └── EncounterChaos    // 混沌龙遭遇
└── BuffEvent             // Buff/减益事件
```

**继承的优势**：
- **代码复用**：基类的通用逻辑（如属性管理、技能使用）在所有派生类中共享
- **层级清晰**：从通用到具体，类之间的关系一目了然
- **扩展便捷**：新增宝可梦/技能/道具只需继承基类，实现差异化部分

---

### ◈ 多态：动态行为与接口回调

项目充分利用多态机制，通过虚函数实现灵活的动态行为：

#### 1. 事件多态（核心体现）

**基类定义**（[Event.h:25-34](file:///C:/Users/17790/Desktop/Pokemon/class/Event.h#L25-L34)）：

```cpp
class BaseEvent {
public:
    int x, y;
    BaseEvent(int _x, int _y);
    virtual void Trigger(Player& player);  // 虚函数，派生类重写
    virtual ~BaseEvent() = default;        // 虚析构函数
};
```

**派生类重写**（[Event.cpp:142-185](file:///C:/Users/17790/Desktop/Pokemon/class/Event.cpp#L142-L185)）：

```cpp
void EncounterGold::Trigger(Player& player) {
    if (triggered) return;
    
    Pokemon* playerPoke = player.getPokemon();
    Monster_Gold enemy;
    
    if (dialogue(*playerPoke, enemy)) {
        cout << "（好感度足够，" << enemy.getName() << " 认可了你！）" << endl;
        gainExp(*playerPoke, enemy);
    } else {
        battle(*playerPoke, enemy, player.getBackpack());
    }
    
    // 学习技能
    replaceSkill(playerPoke, new MetalClaw());
    triggered = true;
}
```

**多态调用**（[Map.cpp](file:///C:/Users/17790/Desktop/Pokemon/class/Map.cpp)）：

```cpp
class Map {
private:
    BaseEvent* eventGrid[HEIGHT][WIDTH];  // 基类指针数组
    
public:
    void triggerEvent(Player& player, int startIdx) {
        int x = player.getX();
        int y = player.getY();
        BaseEvent* evt = eventGrid[y][x];
        
        if (evt != nullptr) {
            evt->Trigger(player);  // 动态绑定：根据实际类型调用对应Trigger()
        }
    }
};
```

#### 2. 道具多态

**基类定义**（[item.h:56](file:///C:/Users/17790/Desktop/Pokemon/class/item.h#L56)）：

```cpp
class Item {
public:
    virtual bool use(Pokemon* target, UseScene scene) = 0;  // 纯虚函数
};
```

**派生类实现**（[item.cpp](file:///C:/Users/17790/Desktop/Pokemon/class/item.cpp)）：

```cpp
bool EnergyBottle::use(Pokemon* target, UseScene scene) {
    if (scene == SCENE_IN_BATTLE && !canUseNow()) {
        cout << "本战斗已使用过能量瓶！" << endl;
        return false;
    }
    target->restoreEnergy(5);
    currentUsesThisBattle++;
    return true;
}

bool EvolutionPack::use(Pokemon* target, UseScene scene) {
    if (scene != SCENE_OUTSIDE_BATTLE) {
        cout << "进化包只能在战斗外使用！" << endl;
        return false;
    }
    // 随机提升一项基础属性
    int stat = rand() % 5;
    switch(stat) {
        case 0: target->setBaseHp(target->getBaseHp() + 1); break;
        case 1: target->setBaseMaxEne(target->getBaseMaxEne() + 1); break;
        // ...
    }
    return true;
}
```

#### 3. 技能多态（抽象类设计）

**抽象基类定义**（[Skill.h:8-45](file:///C:/Users/17790/Desktop/Pokemon/class/Skill.h#L8-L45)）：

```cpp
class Skill {
public:
    virtual int getDamage() const = 0;   // 纯虚函数：抽象类标志
    virtual ~Skill() = default;          // 虚析构函数，支持多态删除
};

// DefaultSkill — 提供getDamage()的默认实现
class DefaultSkill : public Skill {
public:
    DefaultSkill(string name, int pow, string elem, int elemId, int spCost, int eCost)
        : Skill(name, pow, elem, elemId, spCost, eCost) {}
    int getDamage() const override { return power; }  // 默认返回power
};
```

**派生类继承**（[skill_derived.h](file:///C:/Users/17790/Desktop/Pokemon/class/skill_derived.h)）：

```cpp
class PowerBoost : public DefaultSkill {
public:
    PowerBoost() : DefaultSkill("力量增幅", 1, "-", 0, "增伤50%", 1, 2) {}
};

class MetalClaw : public DefaultSkill {
public:
    MetalClaw() : DefaultSkill("金属爪", 4, "金", 3, "金属性元素攻击") {}
};
```

**多态调用**（[Pokemon.cpp](file:///C:/Users/17790/Desktop/Pokemon/class/Pokemon.cpp)）：

```cpp
bool Pokemon::useSkill(int idx) {
    Skill* sk = getSkill(idx);        // 基类指针
    if (!sk) return false;
    
    int damage = sk->getDamage();     // 动态绑定：根据实际类型调用对应getDamage()
    energy -= sk->getEnergyCost();    // 统一调用基类接口
    
    int buffType = sk->getBuffType();
    switch (buffType) {
        case 1: addDamageBoost(50); break;
        case 3: setShieldReduction(70); break;
        // ...
    }
    return true;
}
```

#### 4. Buff效果多态（抽象类设计）

**抽象基类定义**（[BuffEffect.h:8-27](file:///C:/Users/17790/Desktop/Pokemon/class/BuffEffect.h#L8-L27)）：

```cpp
class BuffEffect {
public:
    virtual ~BuffEffect() = default;
    virtual void onRoundStart(Pokemon* target) = 0;   // 纯虚函数
    virtual string getName() const = 0;               // 纯虚函数
    virtual bool isExpired() const = 0;               // 纯虚函数
    virtual void clear(Pokemon* target) = 0;          // 纯虚函数
};
```

**派生类实现**（[BuffEffect.h:29-61](file:///C:/Users/17790/Desktop/Pokemon/class/BuffEffect.h#L29-L61)）：

```cpp
class DamageBoostBuff : public BuffEffect {
    int boostValue;
    int remainingRounds;
public:
    DamageBoostBuff(int value, int rounds)
        : boostValue(value), remainingRounds(rounds) {}
    void onRoundStart(Pokemon* target) override;
    string getName() const override { return "力量增幅"; }
    bool isExpired() const override { return remainingRounds <= 0; }
    void clear(Pokemon* target) override;
};

class ShieldBuff : public BuffEffect {
    int reductionValue;
    int remainingRounds;
public:
    ShieldBuff(int value, int rounds)
        : reductionValue(value), remainingRounds(rounds) {}
    void onRoundStart(Pokemon* target) override;
    string getName() const override { return "防御罩"; }
    bool isExpired() const override { return remainingRounds <= 0; }
    void clear(Pokemon* target) override;
};
```

**多态调用**（[Pokemon.cpp:524-547](file:///C:/Users/17790/Desktop/Pokemon/class/Pokemon.cpp#L524-L547)）：

```cpp
void Pokemon::onRoundStart() {
    // 使用BuffEffect多态管理：增伤buff
    if (damageBoostBuff != nullptr) {
        damageBoostBuff->onRoundStart(this);  // 动态绑定
        if (damageBoostBuff->isExpired()) {
            delete damageBoostBuff;
            damageBoostBuff = nullptr;
        }
    }

    // 使用BuffEffect多态管理：护盾buff
    if (shieldBuff != nullptr) {
        shieldBuff->onRoundStart(this);  // 动态绑定
        if (shieldBuff->isExpired()) {
            delete shieldBuff;
            shieldBuff = nullptr;
        }
    }
}
```

**多态的优势**：
- **接口统一**：`eventGrid[y][x]->Trigger(player)` 无需关心具体事件类型
- **扩展性强**：新增事件类型只需继承BaseEvent并重写Trigger()，无需修改Map类
- **动态绑定**：运行时根据对象实际类型决定调用哪个函数
- **开闭原则**：对扩展开放，对修改关闭

---

## 二、进阶技术

### ◈ 抽象类与接口：定义系统顶层规范

**解决了什么问题**：
- 游戏系统中存在大量相似但有差异的实体（技能、Buff、事件），如果不抽象，每个地方都要写大量重复代码
- 不同类型的宝可梦需要统一接口，但各自实现不同行为
- 新增功能必须修改已有代码，维护成本高

**提升了什么**：
- **解耦**：定义统一接口，业务逻辑与具体实现分离
- **扩展性**：新增功能只需继承接口，无需修改已有代码（开闭原则）
- **代码复用**：抽象层代码可被所有派生类共享

#### 1. 技能抽象类（[Skill.h](file:///C:/Users/17790/Desktop/Pokemon/class/Skill.h)）

**设计说明**：技能是游戏中最常见的行为集合。通过抽象基类，定义统一的技能接口，所有具体技能只需继承并实现差异化逻辑。

```cpp
class Skill {
public:
    virtual int getDamage() const = 0;   // 纯虚函数：抽象类标志
    virtual ~Skill() = default;          // 虚析构函数，支持多态删除
};

// DefaultSkill — 提供getDamage()的默认实现
class DefaultSkill : public Skill {
public:
    DefaultSkill(string name, int pow, string elem, int elemId, int spCost, int eCost)
        : Skill(name, pow, elem, elemId, spCost, eCost) {}
    int getDamage() const override { return power; }  // 默认返回power
};
```

**派生类示例**：

```cpp
class PowerBoost : public DefaultSkill {
public:
    PowerBoost() : DefaultSkill("力量增幅", 1, "-", 0, "增伤50%", 1, 2) {}
};

class MetalClaw : public DefaultSkill {
public:
    MetalClaw() : DefaultSkill("金属爪", 4, "金", 3, "金属性元素攻击") {}
};
```

#### 2. Buff效果抽象类（[BuffEffect.h](file:///C:/Users/17790/Desktop/Pokemon/class/BuffEffect.h)）

**设计说明**：Buff效果有多种类型（增伤、护盾、属性加成等），但都有相同的生命周期管理需求。通过抽象类定义统一接口。

```cpp
class BuffEffect {
public:
    virtual ~BuffEffect() = default;
    virtual void onRoundStart(Pokemon* target) = 0;   // 回合开始时调用
    virtual string getName() const = 0;               // 获取名称
    virtual bool isExpired() const = 0;               // 判断是否过期
    virtual void clear(Pokemon* target) = 0;          // 清除效果
};

// 增伤Buff实现
class DamageBoostBuff : public BuffEffect {
    int boostValue;
    int remainingRounds;
public:
    DamageBoostBuff(int value, int rounds)
        : boostValue(value), remainingRounds(rounds) {}
    void onRoundStart(Pokemon* target) override;
    string getName() const override { return "力量增幅"; }
    bool isExpired() const override { return remainingRounds <= 0; }
    void clear(Pokemon* target) override;
};

// 护盾Buff实现
class ShieldBuff : public BuffEffect {
    int reductionValue;
    int remainingRounds;
public:
    ShieldBuff(int value, int rounds)
        : reductionValue(value), remainingRounds(rounds) {}
    void onRoundStart(Pokemon* target) override;
    string getName() const override { return "防御罩"; }
    bool isExpired() const override { return remainingRounds <= 0; }
    void clear(Pokemon* target) override;
};
```

#### 3. 事件抽象类（[Event.h](file:///C:/Users/17790/Desktop/Pokemon/class/Event.h)）

**设计说明**：地图上有多种类型事件（道具、对话、传送、遭遇等），通过抽象基类定义统一的触发接口。

```cpp
class BaseEvent {
public:
    int x, y;
    BaseEvent(int _x, int _y);
    virtual void Trigger(Player& player) = 0;  // 纯虚函数：触发事件
    virtual ~BaseEvent() = default;            // 虚析构函数
};

// 派生类：宝可梦遭遇事件
class EncounterGold : public BaseEvent {
    bool triggered = false;
public:
    EncounterGold(int x, int y) : BaseEvent(x, y) {}
    void Trigger(Player& player) override;
};
```

#### 4. 道具抽象类（[item.h](file:///C:/Users/17790/Desktop/Pokemon/class/item.h)）

```cpp
class Item {
public:
    virtual bool use(Pokemon* target, UseScene scene) = 0;  // 纯虚函数
};
```

**抽象类/接口的优势总结**：

| 抽象类 | 纯虚函数 | 派生类数量 | 解决的问题 |
|--------|----------|------------|-------------|
| Skill | `getDamage()` | 21种 | 统一技能接口，派生类只需实现差异化伤害 |
| BuffEffect | `onRoundStart()`, `getName()`, `isExpired()`, `clear()` | 2种+ | 统一Buff生命周期管理 |
| BaseEvent | `Trigger()` | 10+种 | 统一事件触发逻辑 |
| Item | `use()` | 7种 | 统一道具使用接口 |

---

### ◈ 异常处理：捕获并处理运行时错误

**解决了什么问题**：
- 索引越界导致程序崩溃（技能索引、背包访问）
- 除零错误导致计算异常（防御值为0）
- 未知错误导致游戏中断

**提升了什么**：
- **稳定性**：程序遇到错误不会崩溃，优雅退出
- **可追溯性**：异常信息包含详细上下文（对象名、索引值、合法范围）
- **容错性**：战斗系统关键操作都有try-catch保护

#### 1. 技能索引越界检查

**抛出异常**（[Pokemon.cpp:788-795](file:///C:/Users/17790/Desktop/Pokemon/class/Pokemon.cpp#L788-L795)）：

```cpp
Skill* Pokemon::getSkill(int index) const
{
    // 异常处理：索引越界检查
    if (index < 0 || index >= 4) {
        throw std::out_of_range("技能索引越界！索引：" + std::to_string(index) + "，有效范围：0-3");
    }
    return skills[index];
}
```

#### 2. 背包访问越界检查

**抛出异常**（[Backpack.cpp:113-121](file:///C:/Users/17790/Desktop/Pokemon/class/Backpack.cpp#L113-L121)）：

```cpp
Item* Backpack::getItem(int index) const
{
    // 异常处理：索引越界检查
    if (index < 0 || index >= (int)itemOrder.size()) {
        throw std::out_of_range("背包索引越界！索引：" + std::to_string(index)
            + "，有效范围：0-" + std::to_string(itemOrder.size() - 1));
    }
    return itemsMap.at(itemOrder[index]).item;
}
```

#### 3. 伤害计算除零保护

**抛出异常**（[Pokemon.cpp:653-657](file:///C:/Users/17790/Desktop/Pokemon/class/Pokemon.cpp#L653-L657)）：

```cpp
// 异常处理：防御值为0时抛出运行时错误（避免除零）
if (def <= 0) {
    throw std::runtime_error("防御值异常：" + this->name +
        " 防御=" + std::to_string(def) + "，防御值必须大于0");
}
```

#### 4. 顶层异常处理架构

**多层级捕获**（[main.cpp:157-188](file:///C:/Users/17790/Desktop/Pokemon/main.cpp#L157-L188)）：

```cpp
try {
    // 游戏主循环...
} catch (const std::out_of_range& e) {
    // 越界异常：索引越界、坐标越界等
    handleException(e);
    cerr << "建议：检查数组/容器访问是否越界" << endl;
} catch (const std::invalid_argument& e) {
    // 无效参数异常：非法输入参数
    handleException(e);
} catch (const std::runtime_error& e) {
    // 运行时异常：除零错误、内存错误等
    handleException(e);
} catch (const std::bad_alloc& e) {
    // 内存分配失败
    cerr << "内存分配失败！" << endl;
} catch (const std::exception& e) {
    // 其他标准异常
    handleException(e);
} catch (...) {
    // 未知异常（所有异常的兜底捕获）
    cerr << "发生了未知的严重错误！" << endl;
}
```

**异常处理应用总结**：

| 异常类型 | 抛出位置 | 捕获位置 | 处理方式 |
|----------|----------|----------|----------|
| `out_of_range` | Pokemon.cpp, Backpack.cpp | main.cpp | 提示索引越界 |
| `runtime_error` | Pokemon.cpp | main.cpp | 提示除零错误 |
| `bad_alloc` | main.cpp | main.cpp | 提示内存分配失败 |
| `...` | 任意位置 | main.cpp | 兜底处理 |

---

### ◈ 集合框架：熟练掌握List、Map、Set等容器，高效管理复杂数据

**解决了什么问题**：
- 数据存储混乱，访问效率低
- 相同数据重复存储，浪费内存
- 查找操作时间复杂度高

**提升了什么**：
- **选择合适容器**：时间复杂度从 O(n) 降到 O(1) 或 O(log n)
- **自动去重排序**：减少冗余数据
- **代码简洁**：STL容器封装了复杂操作

#### 1. vector — 背包顺序管理

**应用场景**（[Backpack.h:20](file:///C:/Users/17790/Desktop/Pokemon/class/Backpack.h#L20)）：

```cpp
vector<string> itemOrder;  // 道具添加顺序，用于索引访问
```

**用途**：按添加顺序存储道具名称，支持按索引快速访问。

#### 2. map — 背包堆叠管理

**应用场景**（[Backpack.h:19](file:///C:/Users/17790/Desktop/Pokemon/class/Backpack.h#L19)）：

```cpp
map<string, Slot> itemsMap;  // 名称 -> (道具指针, 数量)
```

**用途**：实现道具堆叠功能，同一道具合并存储，节省空间。

#### 3. unordered_set — 事件去重记录

**应用场景**（[Map.h:24](file:///C:/Users/17790/Desktop/Pokemon/class/Map.h#L24)）：

```cpp
unordered_set<string> triggeredEvents;  // 已触发的事件ID集合
```

**核心方法**（[Map.cpp:175-185](file:///C:/Users/17790/Desktop/Pokemon/class/Map.cpp#L175-L185)）：

```cpp
bool Map::isEventTriggered(int x, int y) const
{
    string key = to_string(x) + "," + to_string(y);
    return triggeredEvents.find(key) != triggeredEvents.end();
}

void Map::markEventTriggered(int x, int y)
{
    string key = to_string(x) + "," + to_string(y);
    triggeredEvents.insert(key);
}
```

**用途**：记录已触发的事件坐标，避免重复触发同一事件。`O(1)` 平均查找时间。

#### 4. unordered_map — 属性克制表

**应用场景**（[Element.cpp:6-16](file:///C:/Users/17790/Desktop/Pokemon/class/Element.cpp#L6-L16)）：

```cpp
static std::unordered_map<int, std::unordered_map<int, double>> elemTable = {
    {NORMAL,   {{NORMAL, 1.0}, {GOLD, 1.0}, {WOOD, 1.0}, ...}},
    {GOLD,     {{NORMAL, 1.0}, {GOLD, 1.0}, {WOOD, 1.2}, ...}},
    // ... 9种属性的克制关系
};
```

**核心方法**：

```cpp
double getEleRate(int atkEle, int defEle)
{
    auto atkIter = elemTable.find(atkEle);
    if (atkIter == elemTable.end()) return 1.0;
    auto defIter = atkIter->second.find(defEle);
    return (defIter != atkIter->second.end()) ? defIter->second : 1.0;
}
```

**用途**：替代二维数组，实现 `O(1)` 时间复杂度的属性克制查询。

#### 5. queue — 战斗日志队列

**应用场景**（[F_all.cpp:13](file:///C:/Users/17790/Desktop/Pokemon/functions/F_all.cpp#L13)）：

```cpp
queue<string> battleLogQueue;  // 战斗日志队列
```

**核心方法**：

```cpp
void addBattleLog(const string& log) {
    battleLogQueue.push(log);
}

void printBattleLogs() {
    while (!battleLogQueue.empty()) {
        cout << "[" << battleLogQueue.size() << "] " << battleLogQueue.front() << endl;
        battleLogQueue.pop();
    }
}
```

**用途**：按顺序记录战斗过程中的关键事件，战斗结束后一次性输出。

#### 6. set — 已解锁技能集合

**应用场景**（[Pokemon.h:68](file:///C:/Users/17790/Desktop/Pokemon/class/Pokemon.h#L68)）：

```cpp
set<string> unlockedSkills;  // 已解锁技能集合，自动去重并有序存储
```

**核心方法**（[Pokemon.cpp:557-584](file:///C:/Users/17790/Desktop/Pokemon/class/Pokemon.cpp#L557-L584)）：

```cpp
void Pokemon::unlockSkill(const string& skillName)
{
    unlockedSkills.insert(skillName);
}

bool Pokemon::isSkillUnlocked(const string& skillName) const
{
    return unlockedSkills.find(skillName) != unlockedSkills.end();
}

void Pokemon::displayUnlockedSkills() const
{
    for (const string& skill : unlockedSkills)
    {
        cout << skill << endl;
    }
}
```

**用途**：记录宝可梦已解锁的技能，自动去重并按字典序排列。

---

**集合框架应用总结**：

| 容器 | 用途 | 文件 | 时间复杂度 |
|------|------|------|-----------|
| `vector` | 背包顺序管理 | Backpack.h | 访问O(1) |
| `map` | 背包堆叠管理 | Backpack.h | 查找O(log n) |
| `unordered_set` | 事件去重 | Map.h | 查找O(1) |
| `unordered_map` | 属性克制表 | Element.cpp | 查找O(1) |
| `queue` | 战斗日志 | F_all.cpp | 入队/出队O(1) |
| `set` | 技能解锁 | Pokemon.h | 插入/查找O(log n) |

---

## 三、设计思想

### ◈ 经典设计模式应用

项目综合运用了多种经典设计模式，解决特定场景下的架构问题，展现了对代码解耦、扩展性和可维护性的深刻理解。

---

#### 1. 策略模式（Strategy Pattern）⭐⭐⭐

**核心思想**：定义算法族，封装起来，使它们可以互相替换。

**解决了什么问题**：
- 游戏系统中存在大量相似但有差异的行为（技能、事件、道具、Buff）
- 不同类型需要统一接口，但各自实现不同逻辑
- 新增类型时需要修改多处代码

**提升了什么**：
- **解耦**：上下文类只依赖抽象接口，不依赖具体实现
- **扩展性强**：新增策略只需添加派生类，无需修改已有代码
- **运行时灵活切换**：可以动态替换策略对象

**项目应用**：

| 系统 | 抽象策略 | 具体策略数量 | 上下文类 |
|------|----------|-------------|----------|
| 事件系统 | BaseEvent | 10+种 | Map |
| 技能系统 | Skill | 21种 | Pokemon |
| 道具系统 | Item | 7种 | Backpack |
| Buff效果 | BuffEffect | 2种+ | Pokemon |

**代码示例**（[Event.h](file:///C:/Users/17790/Desktop/Pokemon/class/Event.h)）：

```cpp
// 抽象策略：定义统一接口
class BaseEvent {
public:
    virtual void Trigger(Player& player);  // 纯虚函数
};

// 具体策略：金属性遭遇事件
class EncounterGold : public BaseEvent {
    void Trigger(Player& player) override {
        // 触发钢甲卫遭遇逻辑
        Monster_Gold enemy;
        battle(*playerPoke, enemy, player.getBackpack());
    }
};

// 具体策略：Buff效果事件
class BuffEvent : public BaseEvent {
    void Trigger(Player& player) override {
        // 触发Buff效果逻辑
        player.getPokemon()->heal(maxHp);
    }
};

// 上下文：持有策略指针，多态调用
class Map {
private:
    BaseEvent* eventGrid[HEIGHT][WIDTH];  // 基类指针数组

public:
    void triggerEvent(Player& player) {
        BaseEvent* evt = eventGrid[y][x];
        if (evt != nullptr) {
            evt->Trigger(player);  // 动态绑定：运行时决定调用哪个Trigger
        }
    }
};
```

**策略模式的优势**：

| 维度 | 没有策略模式 | 使用策略模式 |
|------|-------------|-------------|
| 新增事件 | 修改Map类，添加if-else判断 | 只需新增一个派生类 |
| 代码耦合 | Map类依赖所有事件类型 | Map类只依赖BaseEvent接口 |
| 维护成本 | 修改一处影响全局 | 局部修改，互不影响 |
| 扩展性 | 差，每次新增都要改核心逻辑 | 强，符合开闭原则 |

---

#### 2. 工厂模式（Factory Pattern）⭐⭐⭐

**核心思想**：将各类对象的实例化创建逻辑统一封装到工厂类中，对外隐藏底层new创建细节。

**解决了什么问题**：
- 项目中有大量种类的对象（21种技能、7种道具、8种宝可梦、10+种事件）
- 创建逻辑分散在代码各处，维护困难
- 新增类型时需要修改多处new语句

**提升了什么**：
- **创建逻辑集中管理**：所有对象创建逻辑收拢在一处
- **易于扩展**：新增类型只需在工厂中添加case分支
- **配合策略模式**：工厂生产策略子类实例，创建与业务算法完全分离

**项目应用**（[Factory.h](file:///C:/Users/17790/Desktop/Pokemon/class/Factory.h)）：

```cpp
// ==================== 技能工厂 ====================
class SkillFactory {
public:
    // 根据枚举创建技能
    static Skill* createSkill(SkillType type);

    // 根据名称创建技能（方便配置文件读取）
    static Skill* createSkillByName(const string& name);
};

// ==================== 道具工厂 ====================
class ItemFactory {
public:
    static Item* createItem(FactoryItemType type);
    static Item* createItemByName(const string& name);
};

// ==================== 宝可梦工厂 ====================
class PokemonFactory {
public:
    static Pokemon* createPokemon(PokemonType type);
    static Pokemon* createPokemonByName(const string& name);
};

// ==================== 事件工厂 ====================
class EventFactory {
public:
    static BaseEvent* createEvent(EventType type, int x, int y);
    static BaseEvent* createEventByName(const string& name, int x, int y);
};
```

**使用示例**（[Factory.cpp](file:///C:/Users/17790/Desktop/Pokemon/class/Factory.cpp)）：

```cpp
// 之前：代码中到处散落 new MetalClaw()
Skill* skill = new MetalClaw();

// 现在：统一调用工厂
Skill* skill = SkillFactory::createSkill(SkillType::METAL_CLAW);
// 或通过名称创建
Skill* skill = SkillFactory::createSkillByName("金属爪");

// 创建道具
Item* item = ItemFactory::createItemByName("能量瓶");

// 创建宝可梦
Pokemon* enemy = PokemonFactory::createPokemonByName("钢甲卫");

// 创建事件
BaseEvent* evt = EventFactory::createEvent(EventType::ENCOUNTER_GOLD, 5, 3);
```

**工厂模式的优势**：

| 维度 | 没有工厂模式 | 使用工厂模式 |
|------|-------------|-------------|
| 创建对象 | 代码中到处散落 `new MetalClaw()` | 统一调用 `SkillFactory::createSkill()` |
| 新增类型 | 修改所有创建该对象的地方 | 只需在工厂中添加case分支 |
| 创建逻辑 | 分散在业务代码中 | 集中在工厂类中 |
| 可维护性 | 低，修改影响面大 | 高，修改局部化 |

---

#### 策略模式 + 工厂模式 = 完美组合

两种模式配合使用，实现**创建与使用分离**：

```
┌─────────────────────────────────────────────────────────────┐
│                    设计模式协作架构                          │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│   工厂模式（负责创建）          策略模式（负责使用）          │
│   ┌─────────────────┐         ┌─────────────────┐          │
│   │ SkillFactory    │ ──────> │ Pokemon         │          │
│   │ createSkill()   │         │ useSkill()      │          │
│   └─────────────────┘         └─────────────────┘          │
│                                                             │
│   ItemFactory              ──────>  Backpack.useItem()      │
│   PokemonFactory           ──────>  battle()                │
│   EventFactory             ──────>  Map.triggerEvent()      │
│                                                             │
│   优势：                                                    │
│   1. 创建逻辑集中管理（工厂）                               │
│   2. 使用逻辑统一接口（策略）                               │
│   3. 新增类型只需：工厂加case + 策略加派生类               │
│   4. 完全符合开闭原则                                       │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

---

**设计模式应用总结**：

| 设计模式 | 应用位置 | 解决的问题 | 重要程度 |
|----------|----------|-----------|----------|
| **策略模式** | 事件/技能/道具/Buff系统 | 统一接口，动态切换行为 | ⭐⭐⭐ |
| **工厂模式** | Factory.h/cpp | 统一管理对象创建，隐藏new细节 | ⭐⭐⭐ |

---

## 四、创新点

### ◈ 技术创新

| 创新点 | 说明 |
|--------|------|
| **策略+工厂模式组合** | 两种设计模式协同工作，工厂负责创建对象，策略模式负责使用对象，实现"创建与使用分离" |
| **Buff效果多态管理** | 使用抽象类管理Buff生命周期，新增Buff类型只需添加派生类 |
| **事件去重机制** | 使用 `unordered_set` 存储已触发事件坐标，O(1)时间复杂度查找 |
| **背包堆叠系统** | `map + vector` 组合，同名道具自动堆叠，支持按索引访问和按名称查找 |

### ◈ 游戏设计创新

| 创新点 | 说明 |
|--------|------|
| **对话攻略系统** | 四轮对话选择 + 送礼机制 + 好感度判定，攻略成功可避免战斗直接学习技能 |
| **元素克制系统** | 五行相克（金→木→土→水→火→金）+ 电属性 + 暗属性 + 混沌属性 |
| **性格系统** | 每个宝可梦有独特性格描述，通过虚函数重写实现差异化 |

### ◈ 对话攻略系统详解

```
┌─────────────────────────────────────────────────────────────┐
│                    对话攻略流程                              │
├─────────────────────────────────────────────────────────────┤
│  1. 出场剧情：模棱两可的描述，不让玩家轻易猜出属性           │
│  2. 暗线线索：提供属性提示，帮助玩家推理                     │
│  3. 四轮对话：正确选项+2好感度，错误选项-1                   │
│  4. 送礼阶段：送对喜好礼物+3，送错-1                         │
│  5. 结果判定：好感度≥8 → 攻略成功；好感度<8 → 进入战斗      │
└─────────────────────────────────────────────────────────────┘
```

---

## 开发说明

- 所有头文件通过 `all_h.h` 统一引用
- 事件系统采用多态设计，新增事件只需继承 BaseEvent
- 道具系统支持堆叠和战斗限制
- 战斗逻辑在 `functions/F_all.cpp` 中

***

开发语言：C++17
编译器：MinGW-w64