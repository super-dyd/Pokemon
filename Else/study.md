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

### dice.cpp

#### rand

```cpp
```

### dice.cpp

#### rand

```cpp
```

### dice.cpp

#### rand

```cpp
```

