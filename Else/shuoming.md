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

## 面向对象四大特性体现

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

### ◈ 异常处理：捕获并处理运行时错误

项目实现了完整的异常处理体系，保证程序的稳定性与容错性：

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

**异常处理的优势**：
- **稳定性**：程序遇到错误不会崩溃，而是优雅地输出错误信息
- **可追溯性**：异常信息包含详细上下文（对象名、索引值、合法范围）
- **分级处理**：不同类型异常有针对性处理策略
- **容错性**：战斗系统中的技能使用和伤害计算都有try-catch保护

---

### ◈ 集合框架：熟练掌握List、Map、Set等容器，高效管理复杂数据

项目充分运用了多种STL容器，实现高效的数据管理：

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

| 容器 | 用途 | 文件 | 复杂度 |
|------|------|------|--------|
| `vector` | 背包顺序管理 | Backpack.h | 访问O(1) |
| `map` | 背包堆叠管理 | Backpack.h | 查找O(log n) |
| `unordered_set` | 事件去重 | Map.h | 查找O(1) |
| `unordered_map` | 属性克制表 | Element.cpp | 查找O(1) |
| `queue` | 战斗日志 | F_all.cpp | 入队/出队O(1) |
| `set` | 技能解锁 | Pokemon.h | 插入/查找O(log n) |

---

## 开发说明

- 所有头文件通过 `all_h.h` 统一引用
- 事件系统采用多态设计，新增事件只需继承 BaseEvent
- 道具系统支持堆叠和战斗限制
- 战斗逻辑在 `functions/F_all.cpp` 中

***

开发语言：C++17
编译器：MinGW-w64