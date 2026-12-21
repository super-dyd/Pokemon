#include "system/BuffEffect.h"
#include "entity/Pokemon.h"
#include <iostream>

using namespace std;

// ==================== DamageBoostBuff ====================
namespace pokemon {
void DamageBoostBuff::onRoundStart(Pokemon* target)
{
    if (remainingRounds <= 0)
    {
        cout << " " << target->getName() << " 的增伤效果消失了。" << endl;
    }
    else
    {
        cout << " " << target->getName() << " 增伤效果剩余 " << remainingRounds << " 回合。" << endl;
        remainingRounds--;
    }
}

void DamageBoostBuff::clear(Pokemon* target)
{
    target->clearDamageBoost();
}

// ==================== ShieldBuff ====================
void ShieldBuff::onRoundStart(Pokemon* target)
{
    if (remainingRounds <= 0)
    {
        cout << " " << target->getName() << " 的护盾消失了。" << endl;
    }
    else
    {
        cout << " " << target->getName() << " 护盾效果持续中..." << endl;
        remainingRounds--;
    }
}

void ShieldBuff::clear(Pokemon* target)
{
    target->clearShield();
}
}  // namespace pokemon
