#include "Player.h"

int Player::preX[MAX_STEPS] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11,
    11, 11, 11, 11,
    10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0,
    0, 0
};

int Player::preY[MAX_STEPS] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    1, 2, 3, 4,
    4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
    3, 2
};

Player::Player(int x, int y) : curX(x), curY(y), startX(x), startY(y), index(-1)
{
}

int Player::getX() const
{
    return curX;
}

int Player::getY() const
{
    return curY;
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
