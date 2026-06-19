#include "BuffEffect.h"
#include "Pokemon.h"
#include <iostream>

using namespace std;

// ==================== DamageBoostBuff ====================
void DamageBoostBuff::onRoundStart(Pokemon* target)
{
    remainingRounds--;
    if (remainingRounds == 0)
    {
        target->clearDamageBoost();
        cout << " " << target->getName() << " 的增伤效果消失了。" << endl;
    }
    else
    {
        cout << " " << target->getName() << " 增伤效果剩余 " << remainingRounds << " 回合。" << endl;
    }
}

void DamageBoostBuff::clear(Pokemon* target)
{
    target->clearDamageBoost();
}

// ==================== ShieldBuff ====================
void ShieldBuff::onRoundStart(Pokemon* target)
{
    remainingRounds--;
    if (remainingRounds == 0)
    {
        target->clearShield();
        cout << " " << target->getName() << " 的护盾消失了。" << endl;
    }
    else
    {
        cout << " " << target->getName() << " 护盾剩余 " << remainingRounds << " 回合。" << endl;
    }
}

void ShieldBuff::clear(Pokemon* target)
{
    target->clearShield();
}
