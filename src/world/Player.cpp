#include "world/Player.h"
#include "entity/Pokemon.h"
#include "entity/Backpack.h"

namespace pokemon {
int Player::preX[MAX_STEPS] = {
    // 1. Y=0 右走 X0~X14 (0~14, 15个)
    0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,
    // 2. X=14 下走 Y1~Y15 (15~29, 15个，走到16行最底Y=15)
    14,14,14,14,14,14,14,14,14,14,14,14,14,14,14,
    // 3. Y=15 左走 X13~X0 (30~43,14个)
    13,12,11,10,9,8,7,6,5,4,3,2,1,0,
    // 4. X=0 上走 Y14~Y2 (44~56,13个)
    0,0,0,0,0,0,0,0,0,0,0,0,0,
    // 5. Y=2 右走 X1~X12 (57~68,12个)
    1,2,3,4,5,6,7,8,9,10,11,12,
    // 6. X=12 下走 Y3~Y13 (69~79,11个)
    12,12,12,12,12,12,12,12,12,12,12,
    // 7. Y=13 左走 X11~X2 (80~89,10个)
    11,10,9,8,7,6,5,4,3,2,
    // 8. X=2 上走 Y12~Y4 (90~98,9个)
    2,2,2,2,2,2,2,2,2,
    // 9. Y=4 右走 X3~X10 (99~106,8个)
    3,4,5,6,7,8,9,10,
    //10. X=10 下走 Y5~Y11 (107~113,7个)
    10,10,10,10,10,10,10,
    //11. Y=11 左走 X9~X4 (114~119,6个)
    9,8,7,6,5,4,
    //12. X=4 上走 Y10~Y6 (120~124,5个)
    4,4,4,4,4,
    //13. Y=6 右走 X5~X8 (125~128,4个)
    5,6,7,8,
    //14. X=8 下走 Y7~Y9 (129~131,3个)
    8,8,8,
    //15. Y=9 左走 X7,X6,X6,X6 (132~134,3个)
    7,6,6
};

int Player::preY[MAX_STEPS] = {
    // 1. Y=0 顶行
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    // 2. X=14 竖线下到最底Y=15
    1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,
    // 3. Y=15 底行左走
    15,15,15,15,15,15,15,15,15,15,15,15,15,15,
    // 4. X=0 左竖线上到Y=2
    14,13,12,11,10,9,8,7,6,5,4,3,2,
    // 5. Y=2 横排右走
    2,2,2,2,2,2,2,2,2,2,2,2,
    // 6. X=12 竖线下到Y=13
    3,4,5,6,7,8,9,10,11,12,13,
    // 7. Y=13 横排左走
    13,13,13,13,13,13,13,13,13,13,
    // 8. X=2 竖线上到Y=4
    12,11,10,9,8,7,6,5,4,
    // 9. Y=4 横排右走
    4,4,4,4,4,4,4,4,
    //10. X=10 竖线下到Y=11
    5,6,7,8,9,10,11,
    //11. Y=11 横排左走
    11,11,11,11,11,11,
    //12. X=4 竖线上到Y=6
    10,9,8,7,6,
    //13. Y=6 横排右走
    6,6,6,6,
    //14. X=8 竖线下到Y=9
    7,8,9,
    //15. Y=9 横排左走
    9,9,8
};

Player::Player(int x, int y) : curX(x), curY(y), startX(x), startY(y), index(0), pokemon(nullptr), backpack(nullptr)
{
}

Player::~Player()
{
    pokemon = nullptr;
    // 注意：backpack 由外部管理，这里不释放
}

int Player::getX() const
{
    return curX;
}

int Player::getY() const
{
    return curY;
}

int Player::getIndex() const
{
    return index;
}

void Player::setIndex(int idx)
{
    if (idx < 0)
    {
        index = 0;
        curX = startX;
        curY = startY;
    }
    else if (idx >= MAX_STEPS)
    {
        index = MAX_STEPS - 1;
    }
    else
    {
        index = idx;
    }
    
    if (index >= 0 && index < MAX_STEPS)
    {
        curX = startX + preX[index];
        curY = startY + preY[index];
    }
}

bool Player::getPosAt(int idx, int& outX, int& outY) const
{
    if (idx < 0 || idx >= MAX_STEPS)
    {
        return false;
    }
    outX = startX + preX[idx];
    outY = startY + preY[idx];
    return true;
}

void Player::move(int step)
{
    index += step;
    if (index < 0)
    {
        index = -1;
        curX = startX;
        curY = startY;
    }
    else if (index >= MAX_STEPS)
    {
        index = MAX_STEPS - 1;
    }

    if (index >= 0 && index < MAX_STEPS)
    {
        curX = startX + preX[index];
        curY = startY + preY[index];
    }
}

bool Player::isFinished() const
{
    return index >= MAX_STEPS - 1;
}

Pokemon* Player::getPokemon() const
{
    return pokemon;
}

void Player::setPokemon(Pokemon* poke)
{
    pokemon = poke;
}

Backpack* Player::getBackpack() const
{
    return backpack;
}

void Player::setBackpack(Backpack* bp)
{
    backpack = bp;
}
}  // namespace pokemon
