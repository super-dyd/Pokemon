#ifndef LEVEL_H
#define LEVEL_H

#include <iostream>
#include <iomanip>

namespace pokemon {
class LevelSystem
{
private:
    int level;      // 当前等级
    int exp;        // 当前经验值
    int expNeed;    // 升级所需经验值
    void calcNextExp();

public:
    LevelSystem(int initLv = 1);
    void levelUp();
    void addExp(int add);
    int getLevel()    const;
    int getExp()      const;
    int getExpNeed()  const;
    void showExpBar(int barWidth = 20) const;
};

}  // namespace pokemon

#endif