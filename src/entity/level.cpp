#include "entity/level.h"

namespace pokemon {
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

void LevelSystem::showExpBar(int barWidth) const
{
    std::cout << "当前等级：" << level << std::endl;
    
    if (level >= 100)
    {
        std::cout << "【已满级，无需积累经验】" << std::endl;
        return;
    }

    double rate = static_cast<double>(exp) / expNeed;
    int fillNum = static_cast<int>(barWidth * rate);

    std::string bar;
    for (int i = 0; i < fillNum; i++) bar += "■";
    for (int i = 0; i < barWidth - fillNum; i++) bar += "□";

    std::cout << "经验：" << bar << "  "
              << exp << "/" << expNeed
              << " (" << std::fixed << std::setprecision(1) << rate * 100 << "%)"
              << std::endl;
}
}  // namespace pokemon
