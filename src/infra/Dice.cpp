// 包含 Dice 类的头文件
#include "infra/Dice.h"

// 包含标准库函数 rand() 所需的头文件
#include <cstdlib>

// Dice 类的成员函数 roll() 的实现
// 功能：模拟掷骰子，生成 1~6 之间的随机整数
// 返回值：int 类型，掷出的骰子点数
namespace pokemon {
int Dice::roll()
{
    // 生成 0~5 的随机数，再 +1 得到 1~6 的骰子点数
    return rand() % 6 + 1;
}
}  // namespace pokemon
