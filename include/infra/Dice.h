
#ifndef DICE_H
#define DICE_H

// 骰子类
// 用于模拟一个骰子，并提供掷骰子的行为
namespace pokemon {
class Dice
{
public:
    // 成员函数：掷骰子
    // 功能：随机生成一个骰子点数（通常为 1~6 之间的整数）
    // 返回值：int 类型，表示掷出的骰子点数
    int roll();
};

}  // namespace pokemon

#endif

