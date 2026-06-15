#include "level.h"

const int MAX_LEVEL = 100;

LevelSystem::LevelSystem(int initLv)
{
    if (initLv < 1)
        initLv = 1;
    if (initLv > MAX_LEVEL)
        initLv = MAX_LEVEL;
    level = initLv;
    exp = 0;
    calcNextExp();
}

void LevelSystem::calcNextExp()
{
    expNeed = level * 80;
}

void LevelSystem::levelUp()
{
    if (level >= MAX_LEVEL)
        return;
    level++;
    exp -= expNeed;
    calcNextExp();
}

void LevelSystem::addExp(int add)
{
    if (add <= 0)
        return;
    exp += add;
    while (level < MAX_LEVEL && exp >= expNeed)
    {
        levelUp();
    }
}

int LevelSystem::getLevel() const
{
    return level;
}

int LevelSystem::getExp() const
{
    return exp;
}

int LevelSystem::getExpNeed() const
{
    return expNeed;
}