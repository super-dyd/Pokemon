#include "Player.h"

// 构造函数
Player::Player() : pos(0)
{
}

// 获取玩家位置
int Player::getPos() const
{
    return pos;
}

// 玩家移动
void Player::move(int step, int totalGrid)
{
    pos = (pos + step) % totalGrid;
}