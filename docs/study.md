# 注释

## 语法

### 头文件格式

#### 开头结尾

```cpp
#ifndef DICE_H
#define DICE_H
#endif
结合最后一行 ，这一整套叫头文件保护（防重复包含），是 C++ 多文件开发的标准写法。
```

### dice.cpp

#### rand

```cpp
rand()：生成固定顺序的随机数（不加种子就每次都一样）
srand()：设置随机起点（改起点，随机数才会变）
time(0)：获取当前时间（用来当起点最完美）

1. rand () 是什么？
cpp
运行
rand();
生成一个伪随机整数
范围：0 ~ 32767
问题：每次运行程序，生成的顺序完全一样
你代码里用它来做骰子：
cpp
运行
rand() % 6 + 1;   // 1~6
2. srand () 是什么？
cpp
运行
srand( 一个数字 );
srand = seed rand → 给 rand 设置种子（起点）
种子不同 → 随机数序列就不同
种子相同 → 随机数完全一样
只需要在程序开头调用 1 次
例子：
cpp
运行
srand(100);
只要种子是 100，每次运行随机数都一样。
3. time (0) 是什么？
cpp
运行
time(0);
获取当前系统时间（从 1970 年到现在的秒数）
每一秒都不一样
类型是整数
所以它最适合当随机种子
4. 三者合在一起（最关键）
cpp
运行
srand( time(0) );
翻译成人话：
用 “当前时间” 当作随机数的起点
→ 时间永远在变
→ 起点永远不同
→ 每次运行随机数都不一样
5. 完整逻辑（一看就懂）
程序启动
srand(time(0)) 拿当前时间当起点
rand() 根据这个起点生成随机数
因为时间每秒都变 → 起点变 → 随机数真的随机
```

### 所有.cpp和.h

#### 头文件的引入声明规则

````cpp
先分两部分说：Pokemon 和 Backpack 分开看，你一眼就懂。

### 1. Backpack：现在写 `class Backpack;` 前置声明，完全没问题
```cpp
class Backpack;
void battle(..., Backpack* backpack = nullptr);
```
参数是指针 `Backpack*`，只需要知道有这个类存在，不需要完整定义，**前置声明够用，不用 #include Backpack.h**，你现在写法是规范、正确的。

### 2. Pokemon 不能只写 `class Pokemon;`，必须 #include 头文件
你函数参数是引用 `Pokemon& atk`、`Pokemon& def`，这里要区分一个关键点：
> 引用 / 对象作为函数参数，**需要类的完整定义**，不能只用前置声明

原因：
编译器要确认 `Pokemon` 是一个完整可用类型，才能生成引用相关代码。
如果你删掉 `#include "../class/Pokemon.h"`，换成 `class Pokemon;`：
```cpp
class Pokemon;
bool oneRoundPlayer(Pokemon& atk, Pokemon& def); // 这里直接编译报错
```
报错：不完整类型不能用于引用参数。

### 总结你这份头文件逻辑
```cpp
// 必须包含，因为用到 Pokemon& 引用参数，需要完整类定义
#include "../class/Pokemon.h"

// 只用到 Backpack* 指针，前置声明即可，不用引入头文件
class Backpack;

bool oneRoundPlayer(Pokemon& atk, Pokemon& def);
bool oneRoundAI(Pokemon& atk, Pokemon& def);
void battle(Pokemon& player, Pokemon& ai, Backpack* backpack = nullptr);
```
- Pokemon：引用传参 → 必须 `#include` 头文件，不能只写 `class Pokemon;`
- Backpack：指针传参 → 只用 `class Backpack;` 前置声明就够

### 补充区分口诀
1. 参数是 `类名&` / `类名`（实体对象）/ 成员变量 / 继承 / vector<类>
   → 必须 `#include` 对应头文件
2. 参数是 `类名*` 指针、只声明函数返回指针
   → 只用 `class X;` 前置声明，不用 include
````

### 设计模式

#### 工厂类

````cpp
好的，我用最通俗的语言给你讲解工厂模式：

---

## 工厂模式到底是干嘛的？

### 比喻一：餐厅点餐

**没有工厂模式的情况**：
```
顾客：我要一份宫保鸡丁！
厨师：好的，我去杀鸡、切葱、炒菜...
顾客：我要一份鱼香肉丝！
厨师：好的，我去买鱼、切姜、炒菜...
```

**有工厂模式的情况**：
```
顾客：我要一份宫保鸡丁！
服务员（工厂）：好的，马上给您上菜！（服务员去后厨下单，不用顾客操心怎么做）
顾客：我要一份鱼香肉丝！
服务员（工厂）：好的，马上给您上菜！
```

**核心区别**：顾客（调用者）不用知道菜是怎么做的（不用写 `new`），只需告诉服务员（工厂）想要什么，服务员负责搞定一切。

---

### 比喻二：游戏里创建宝可梦

**没有工厂模式的情况**：
```cpp
// 代码里到处都是这样的 new 语句
Pokemon* enemy1 = new Monster_Gold();      // 这里要知道 Monster_Gold 类名
Pokemon* enemy2 = new Monster_Wood();      // 这里要知道 Monster_Wood 类名  
Pokemon* enemy3 = new Monster_Shadow();    // 这里要知道 Monster_Shadow 类名
```

**有工厂模式的情况**：
```cpp
// 统一通过工厂创建，不用记具体类名
Pokemon* enemy1 = PokemonFactory::createPokemonByName("钢甲卫");
Pokemon* enemy2 = PokemonFactory::createPokemonByName("翠叶灵");
Pokemon* enemy3 = PokemonFactory::createPokemonByName("暗影守卫");
```

---

## 工厂模式解决了什么问题？

| 问题 | 没有工厂模式 | 有工厂模式 |
|------|-------------|-----------|
| **创建逻辑分散** | 代码里到处写 `new Xxx()` | 所有创建逻辑集中在工厂类里 |
| **需要记住类名** | 必须知道 `Monster_Gold` 才能创建 | 只需知道名字 `"钢甲卫"` 就行 |
| **新增类型麻烦** | 要修改所有创建该对象的地方 | 只需在工厂里加一个 case 分支 |
| **修改构造方式** | 要改所有 `new Xxx(参数)` | 只需改工厂里的一处 |

---

## 对你项目的帮助

### 1. 方便扩展（新增宝可梦/技能/道具）

假设你想新增一个宝可梦"火焰鸟"：

**没有工厂模式**：
```cpp
// 你需要找到所有创建宝可梦的地方，一个个修改
// 文件1: event.cpp
Pokemon* enemy = new Monster_FireBird();

// 文件2: test.cpp  
Pokemon* testPoke = new Monster_FireBird();

// 文件3: ...
```

**有工厂模式**：
```cpp
// 只需在工厂里加一行
// Factory.cpp
case PokemonType::FIRE_BIRD: return new Monster_FireBird();

// 其他地方自动支持
Pokemon* enemy = PokemonFactory::createPokemonByName("火焰鸟");
```

### 2. 配置文件友好

以后你可以把宝可梦/技能配置写到一个文本文件里：
```
# config.txt
enemy1=钢甲卫
enemy2=翠叶灵
enemy3=暗影守卫
skill1=金属爪
skill2=藤鞭
```

工厂模式可以直接读取配置文件创建对象：
```cpp
string name = readFromConfig("enemy1");  // 读取到 "钢甲卫"
Pokemon* enemy = PokemonFactory::createPokemonByName(name);  // 直接创建
```

### 3. 避免写错类名

没有工厂模式时，你可能会写错：
```cpp
new Monstor_Gold();  // 拼写错误！Monstor 应该是 Monster
```

有工厂模式时，字符串错误只会返回 nullptr，不会编译失败，而且错误提示很清晰：
```cpp
PokemonFactory::createPokemonByName("钢甲威");  // 提示：未知宝可梦名称
```

### 4. 配合策略模式使用

工厂模式和策略模式是绝配：
```
工厂模式（创建对象）        策略模式（使用对象）
┌─────────────────┐        ┌─────────────────┐
│ SkillFactory    │ ─────> │ Map使用技能     │
│ 创建技能对象     │        │ 触发事件        │
└─────────────────┘        └─────────────────┘
```

工厂负责创建策略对象，策略模式负责使用策略对象，**创建和使用完全分离**。

---

## 一句话总结

**工厂模式就是把所有对象的创建过程统一管理，你只需要告诉工厂"我要什么"，工厂就会帮你造出来，不用你操心怎么造。**

这样你的代码会更清晰、更容易扩展，以后加新功能、改逻辑都只需要动工厂这一个地方，不会影响到其他业务代码。
````

### dice.cpp

#### rand

```cpp
```

### dice.cpp

#### rand

```cpp
```

