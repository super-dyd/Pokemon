/*========================================================================
 *  item.cpp — 道具系统实现（已适配 Pokemon/战斗系统）
 *  宝可梦棋盘对战游戏 · 道具系统
 *========================================================================
 *  已完成适配：
 *    1. 能量瓶/生命瓶：使用 Pokemon::restoreEnergy() 和 heal()
 *    2. 属性瓶：使用新的 atkScale/defScale/spdScale 百分比系统
 *    3. 进化包：使用 setBaseHp/setBaseAtk 等基础属性接口
 *    4. 捆仙索：使用 setSealed() 技能封锁系统
 *  限制型道具规则：不可叠加 / 战斗后消失 / 耐药性（隔1场失效）
 *========================================================================
 */

#include "entity/item.h"
#include "entity/Pokemon.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

// ==================== 全局状态 ====================
namespace pokemon {
PendingStatBuff g_pendingStatBuff = { false, -1, 0.0, 99 };

// ==================== Item 基类构造 ====================
Item::Item(const string& n, const string& d, ItemType t,
           bool isLimited, int maxUses)
    : name(n), desc(d), type(t), limited(isLimited),
      maxUsesPerBattle(maxUses), currentUsesThisBattle(0) {}

// ==================== 能量瓶 ====================
EnergyBottle::EnergyBottle()
    : Item("能量瓶",
           "战斗中使用，每战限1次，不消耗回合，回复5点能量",
           ITEM_ENERGY_BOTTLE, true, 1) {}

bool EnergyBottle::use(Pokemon* target, UseScene scene) {
    if (scene != SCENE_IN_BATTLE) {
        cout << "[能量瓶] 只能在战斗中使用！" << endl; return false;
    }
    if (!canUseNow()) {
        cout << "[能量瓶] 本战已用过！" << endl; return false;
    }
    int old = target->getEnergy();
    target->restoreEnergy(5);  // 使用 Pokemon 自带的接口
    currentUsesThisBattle++;
    cout << "[能量瓶] " << target->getName()
         << " 能量 " << old << " → " << target->getEnergy() << endl;
    return true;
}

// ==================== 生命瓶 ====================
LifeBottle::LifeBottle()
    : Item("生命瓶",
           "战斗外无限次回满HP；战斗中每战限1次，不消耗回合，回复3HP",
           ITEM_LIFE_BOTTLE, false, -1) {}

bool LifeBottle::use(Pokemon* target, UseScene scene) {
    if (scene == SCENE_IN_BATTLE) {
        if (currentUsesThisBattle >= 1) {
            cout << "[生命瓶] 本战已用过！" << endl; return false;
        }
        int old = target->getHp();
        target->heal(3);  // 使用 Pokemon 自带的接口
        currentUsesThisBattle++;
        cout << "[生命瓶](战斗) " << target->getName()
             << " HP " << old << " → " << target->getHp() << endl;
    } else {
        int old = target->getHp();
        target->heal(target->getMaxHp());  // 场外回满
        cout << "[生命瓶](场外) " << target->getName()
             << " HP " << old << " → " << target->getHp() << "（回满）" << endl;
    }
    return true;
}

// ==================== 属性瓶基类 ====================
StatBottle::StatBottle(int stat, double bon, const string& itemName)
    : Item(itemName, "", ITEM_ATTACK_BOTTLE, true, -1),
      statFlag(stat), bonus(bon)
{
    static const char* labels[] = {"攻击力+10%", "防御力+10%", "速度+20%"};
    type = (stat == 0) ? ITEM_ATTACK_BOTTLE
         : (stat == 1) ? ITEM_DEFENSE_BOTTLE
         :                ITEM_SPEED_BOTTLE;
    desc = string("限制型道具，战斗外使用，下次战斗") + labels[stat]
         + "。不可叠加，战斗后消失，有耐药性。";
}

bool StatBottle::use(Pokemon* target, UseScene scene) {
    if (scene == SCENE_IN_BATTLE) {
        cout << "[" << name << "] 只能在战斗外使用！" << endl; return false;
    }
    // 检查耐药性：usedBattlesAgo=1 表示上一场用过，本场再次使用会失败
    if (g_pendingStatBuff.active) {
        cout << "[" << name << "] 已有待生效buff，不可叠加！" << endl; return false;
    }
    if (g_pendingStatBuff.usedBattlesAgo == 1) {
        cout << "[" << name << "] 上一场战斗刚用过，产生了耐药性，本次使用失败！" << endl;
        g_pendingStatBuff.usedBattlesAgo = 99;  // 失败后重置
        return false;
    }
    g_pendingStatBuff.active = true;
    g_pendingStatBuff.statFlag = statFlag;
    g_pendingStatBuff.bonus = bonus;
    g_pendingStatBuff.usedBattlesAgo = 0;
    const char* statName = (statFlag == 0) ? "攻击力" : (statFlag == 1) ? "防御力" : "速度";
    cout << "[" << name << "] 已使用！下次战斗" << statName
         << " +" << int(bonus * 100) << "%" << endl;
    return true;
}

void StatBottle::onBattleStart() {
    // 不再单独生效，统一在 battle 启动时调用 applyPending
}

void StatBottle::onBattleEnd() {
    // 战斗结束后清理buff
    clearOnBattleEnd();
    onBattleEndIncrement();
}

void StatBottle::applyPending(Pokemon* target) {
    if (!g_pendingStatBuff.active || !target) return;
    double scale = 1.0 + g_pendingStatBuff.bonus;
    switch (g_pendingStatBuff.statFlag) {
        case 0: target->setAtkScale(scale); break;
        case 1: target->setDefScale(scale); break;
        case 2: target->setSpdScale(scale); break;
    }
    const char* statName = (g_pendingStatBuff.statFlag == 0) ? "攻击力"
                         : (g_pendingStatBuff.statFlag == 1) ? "防御力" : "速度";
    cout << "[" << target->getName() << "] 属性瓶buff生效！"
         << statName << " +" << int(g_pendingStatBuff.bonus * 100) << "%" << endl;
}

void StatBottle::clearOnBattleEnd() {
    if (!g_pendingStatBuff.active) return;
    const char* statName = (g_pendingStatBuff.statFlag == 0) ? "攻击力"
                         : (g_pendingStatBuff.statFlag == 1) ? "防御力" : "速度";
    cout << "[属性瓶] buff消失（" << statName
         << " +" << int(g_pendingStatBuff.bonus * 100) << "% → 失效）" << endl;
    g_pendingStatBuff.active = false;
    g_pendingStatBuff.statFlag = -1;
    g_pendingStatBuff.bonus = 0.0;
}

void StatBottle::onBattleEndIncrement() {
    // 每次战斗结束后，递增 usedBattlesAgo
    // 0=刚用过，1=隔了一场（耐药性期），2+=可用
    if (g_pendingStatBuff.usedBattlesAgo < 99)
    {
        g_pendingStatBuff.usedBattlesAgo++;
    }
}

// ==================== 攻击瓶 ====================
AttackBottle::AttackBottle() : StatBottle(0, 0.1, "攻击瓶") {}

// ==================== 防御瓶 ====================
DefenseBottle::DefenseBottle() : StatBottle(1, 0.1, "防御瓶") {}

// ==================== 速度瓶 ====================
SpeedBottle::SpeedBottle() : StatBottle(2, 0.2, "速度瓶") {}

// ==================== 进化包 ====================
EvolutionPack::EvolutionPack()
    : Item("进化包", "随机某项基础属性上限+1", ITEM_EVOLUTION_PACK, false, -1) {}

bool EvolutionPack::use(Pokemon* target, UseScene scene) {
    if (scene == SCENE_IN_BATTLE) {
        cout << "[进化包] 只能在战斗外使用！" << endl; return false;
    }
    if (!target) {
        cout << "[进化包] 目标无效！" << endl; return false;
    }
    // 0=maxHP, 1=maxEnergy, 2=攻击, 3=防御, 4=速度
    int stat = rand() % 5;
    const char* names[] = {"最大HP", "最大能量", "攻击力", "防御力", "速度"};
    const char* label = names[stat];

    switch (stat) {
        case 0:
            target->setBaseHp(target->getBaseHp() + 1);
            target->heal(target->getMaxHp());  // 回满HP
            break;
        case 1:
            target->setBaseMaxEne(target->getBaseMaxEne() + 1);
            target->restoreEnergy(target->getMaxEnergy());  // 回满能量
            break;
        case 2:
            target->setBaseAtk(target->getBaseAtk() + 1);
            break;
        case 3:
            target->setBaseDef(target->getBaseDef() + 1);
            break;
        case 4:
            target->setBaseSpeed(target->getBaseSpeed() + 1);
            break;
    }
    cout << "[进化包] " << target->getName() << " 的" << label << " 上限 +1！" << endl;
    return true;
}

// ==================== 捆仙索 ====================
TrapRope::TrapRope()
    : Item("捆仙索", "战斗中使用，每战限1次，敌方下回合无法发动技能",
           ITEM_TRAP_ROPE, true, 1) {}

bool TrapRope::use(Pokemon* target, UseScene scene) {
    if (scene != SCENE_IN_BATTLE) {
        cout << "[捆仙索] 只能在战斗中使用！" << endl; return false;
    }
    if (!canUseNow()) {
        cout << "[捆仙索] 本战已用过！" << endl; return false;
    }
    if (!target) {
        cout << "[捆仙索] 目标无效！" << endl; return false;
    }
    target->setSealed(true);  // 标记封锁
    currentUsesThisBattle++;
    cout << "[捆仙索] " << target->getName() << " 被捆住了！下回合无法使用技能！" << endl;
    return true;
}

void TrapRope::onBattleStart() {}
void TrapRope::onBattleEnd() {
    cout << "[捆仙索] 效果消失（战斗结束）" << endl;
}
}  // namespace pokemon
