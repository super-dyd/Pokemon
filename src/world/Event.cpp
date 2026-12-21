#include "world/Event.h"
#include "entity/monster_derived.h"
#include "entity/skill_derived.h"
#include "world/Player.h"
#include "entity/item.h"
#include "entity/Backpack.h"
#include "system/F_all.h"
#include "system/Dialogue.h"
#include "story/plot.h"
#include <iostream>
#include <string>

using namespace std;

// ===== 辅助函数：询问是否调整技能 =====
namespace pokemon {
static void askAdjustSkills(Player& player)
{
    Pokemon* poke = player.getPokemon();
    if (!poke) return;

    const vector<Skill*>& queue = poke->getSkillQueue();
    if (queue.empty()) return;  // 没有备用技能，不询问

    cout << "\n----------------------------------" << endl;
    cout << "[系统] 你目前有 " << queue.size() << " 个备用技能。" << endl;
    cout << "是否要调整出场技能？(Y/N): ";
    char choice;
    cin >> choice;
    cin.ignore();
    cout << endl;
    cout << endl;
    if (choice == 'Y' || choice == 'y')
    {
        adjustSkills(poke);
    }
    cout << "----------------------------------" << endl;
}

// ===== BaseEvent 基类实现 =====

BaseEvent::BaseEvent(int _x, int _y) : x(_x), y(_y) {}

void BaseEvent::Trigger(Player& player)
{
    cout << "(" << y << "," << x << ") 默认空白事件" << endl;
}

BaseEvent::~BaseEvent() = default;

// ===== 派生类实现 =====

ItemEvt::ItemEvt(int _x, int _y) : BaseEvent(_x, _y) {}

void ItemEvt::Trigger(Player& player)
{
    cout << "(" << x << "," << y << ") 道具事件接口（待填充逻辑）" << endl;
}

TalkEvt::TalkEvt(int _x, int _y) : BaseEvent(_x, _y) {}

void TalkEvt::Trigger(Player& player)
{
    cout << "(" << x << "," << y << ") 对话事件接口（待填充逻辑）" << endl;
}

TeleportEvt::TeleportEvt(int _x, int _y) : BaseEvent(_x, _y) {}

void TeleportEvt::Trigger(Player& player)
{
    cout << "(" << x << "," << y << ") 传送事件接口（待填充逻辑）" << endl;
}

EncounterEvt::EncounterEvt(int _x, int _y, const string& name) 
    : BaseEvent(_x, _y), pokemonName(name) {}

void EncounterEvt::Trigger(Player& player)
{
    if (pokemonName.empty())
        cout << "(" << x << "," << y << ") 遭遇事件（未设置宝可梦）" << endl;
    else
        cout << "(" << x << "," << y << ") 遭遇事件：" << pokemonName << "（待填充逻辑）" << endl;
}

BossEvt::BossEvt(int _x, int _y, const string& name) 
    : BaseEvent(_x, _y), bossName(name) {}

void BossEvt::Trigger(Player& player)
{
    if (bossName.empty())
        cout << "(" << x << "," << y << ") Boss事件（未设置Boss）" << endl;
    else
        cout << "(" << x << "," << y << ") Boss事件：" << bossName << "（待填充逻辑）" << endl;
}


// ============================================================
// ==================== 必遇宝可梦事件 ====================
// ============================================================


MustEncounterEvt::MustEncounterEvt(int _x, int _y, const string& name)
    : BaseEvent(_x, _y), pokemonName(name), triggered(false) {}

void MustEncounterEvt::Trigger(Player& player)
{
    if (triggered)
    {
        return;  // 已触发过，不再触发
    }
    
    if (pokemonName.empty())
    {
        cout << "(" << x << "," << y << ") 必遇事件（未设置宝可梦）" << endl;
        return;
    }
    
    cout << "\n★ 必遇事件触发！(" << x << "," << y << ") " << pokemonName << " 出现了！★" << endl;
    
    // TODO: 实际触发战斗
    triggered = true;
    cout << "（必遇战斗结束后继续游戏）" << endl;
}

// 检查玩家是否经过这个必遇事件（供 Map::triggerEvent 调用）
// triggerEvent 会传入玩家当前位置和原始索引来判断
bool MustEncounterEvt::checkAndTrigger(Player& player)
{
    if (triggered)
    {
        return false;  // 已触发过
    }
    
    // 玩家当前位置是否在这个事件坐标上
    int currentX = player.getX();
    int currentY = player.getY();
    
    if (currentX == x && currentY == y)
    {
        // 玩家正好站在这个必遇事件上，触发
        Trigger(player);
        return true;
    }
    
    // 检查玩家历史路径中是否经过这个位置（往前6步）
    int currentIdx = player.getIndex();
    for (int offset = 1; offset <= 6; offset++)
    {
        int checkIdx = currentIdx - offset;
        if (checkIdx < 0) break;
        
        int checkX, checkY;
        if (!player.getPosAt(checkIdx, checkX, checkY)) continue;
        
        if (checkX == x && checkY == y)
        {
            // 玩家曾经经过这个位置，触发
            Trigger(player);
            return true;
        }
    }
    
    return false;  // 玩家没经过这个必遇事件
}

// ==================== 钢甲卫 ====================
EncounterGold::EncounterGold(int x, int y)
    : MustEncounterEvt(x, y, "钢甲卫") {}

void EncounterGold::Trigger(Player& player) {
    if (triggered) return;

    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦！" << endl;
        return;
    }

    printPlotBeforeMonster("钢甲卫");
    askAdjustSkills(player);

    Monster_Gold enemy;
    if (dialogue(*playerPoke, enemy))
    {
        cout << "\n（好感度足够，" << enemy.getName() << " 认可了你！）" << endl;
        printPlotAfterBefriend("钢甲卫");
        gainExp(*playerPoke, enemy);
    }
    else
    {
        battle(*playerPoke, enemy, player.getBackpack());
        if (playerPoke->isDead())
        {
            triggered = true;
            return;
        }
        printPlotAfterDefeat("钢甲卫");
    }

    cout << "\n" << enemy.getName() << " 想要传授你【金属爪】技能！" << endl;
    cout << "是否学习？(Y/N): ";
    char choice;
    cin >> choice;
    cin.ignore();
    cout << endl;
    if (choice == 'Y' || choice == 'y')
    {
        replaceSkill(playerPoke, new MetalClaw());
    }
    else
    {
        cout << "你拒绝了学习技能。" << endl;
    }

    triggered = true;
}

// ==================== 翠叶灵 ====================
EncounterWood::EncounterWood(int x, int y)
    : MustEncounterEvt(x, y, "翠叶灵") {}

void EncounterWood::Trigger(Player& player) {
    if (triggered) return;

    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦！" << endl;
        return;
    }

    printPlotBeforeMonster("翠叶灵");
    askAdjustSkills(player);

    Monster_Wood enemy;
    if (dialogue(*playerPoke, enemy))
    {
        cout << "\n（好感度足够，" << enemy.getName() << " 认可了你！）" << endl;
        printPlotAfterBefriend("翠叶灵");
        gainExp(*playerPoke, enemy);
    }
    else
    {
        battle(*playerPoke, enemy, player.getBackpack());
        if (playerPoke->isDead())
        {
            triggered = true;
            return;
        }
        printPlotAfterDefeat("翠叶灵");
    }

    cout << "\n" << enemy.getName() << " 想要传授你【藤鞭】技能！" << endl;
    cout << "是否学习？(Y/N): ";
    char choice;
    cin >> choice;
    cin.ignore();
    cout << endl;
    if (choice == 'Y' || choice == 'y')
    {
        replaceSkill(playerPoke, new VineWhip());
    }
    else
    {
        cout << "你拒绝了学习技能。" << endl;
    }

    triggered = true;
}

// ==================== 涟漪贝 ====================
EncounterWater::EncounterWater(int x, int y)
    : MustEncounterEvt(x, y, "涟漪贝") {}

void EncounterWater::Trigger(Player& player) {
    if (triggered) return;

    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦！" << endl;
        return;
    }

    printPlotBeforeMonster("涟漪贝");
    askAdjustSkills(player);

    Monster_Water enemy;
    if (dialogue(*playerPoke, enemy))
    {
        cout << "\n（好感度足够，" << enemy.getName() << " 认可了你！）" << endl;
        printPlotAfterBefriend("涟漪贝");
        gainExp(*playerPoke, enemy);
    }
    else
    {
        battle(*playerPoke, enemy, player.getBackpack());
        if (playerPoke->isDead())
        {
            triggered = true;
            return;
        }
        printPlotAfterDefeat("涟漪贝");
    }

    cout << "\n" << enemy.getName() << " 想要传授你【天洪】技能！" << endl;
    cout << "是否学习？(Y/N): ";
    char choice;
    cin >> choice;
    cin.ignore();
    cout << endl;
    if (choice == 'Y' || choice == 'y')
    {
        replaceSkill(playerPoke, new Flood());
    }
    else
    {
        cout << "你拒绝了学习技能。" << endl;
    }

    triggered = true;
}

// ==================== 炎蹄兽 ====================
EncounterFire::EncounterFire(int x, int y)
    : MustEncounterEvt(x, y, "炎蹄兽") {}

void EncounterFire::Trigger(Player& player) {
    if (triggered) return;

    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦！" << endl;
        return;
    }

    printPlotBeforeMonster("炎蹄兽");
    askAdjustSkills(player);

    Monster_Fire enemy;
    if (dialogue(*playerPoke, enemy))
    {
        cout << "\n（好感度足够，" << enemy.getName() << " 认可了你！）" << endl;
        printPlotAfterBefriend("炎蹄兽");
        gainExp(*playerPoke, enemy);
    }
    else
    {
        battle(*playerPoke, enemy, player.getBackpack());
        if (playerPoke->isDead())
        {
            triggered = true;
            return;
        }
        printPlotAfterDefeat("炎蹄兽");
    }

    cout << "\n" << enemy.getName() << " 想要传授你【火焰拳】技能！" << endl;
    cout << "是否学习？(Y/N): ";
    char choice;
    cin >> choice;
    cin.ignore();
    cout << endl;
    if (choice == 'Y' || choice == 'y')
    {
        replaceSkill(playerPoke, new FirePunch());
    }
    else
    {
        cout << "你拒绝了学习技能。" << endl;
    }

    triggered = true;
}

// ==================== 岩铠熊 ====================
EncounterEarth::EncounterEarth(int x, int y)
    : MustEncounterEvt(x, y, "岩铠熊") {}

void EncounterEarth::Trigger(Player& player) {
    if (triggered) return;

    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦！" << endl;
        return;
    }

    printPlotBeforeMonster("岩铠熊");
    askAdjustSkills(player);

    Monster_Earth enemy;
    if (dialogue(*playerPoke, enemy))
    {
        cout << "\n（好感度足够，" << enemy.getName() << " 认可了你！）" << endl;
        printPlotAfterBefriend("岩铠熊");
        gainExp(*playerPoke, enemy);
    }
    else
    {
        battle(*playerPoke, enemy, player.getBackpack());
        if (playerPoke->isDead())
        {
            triggered = true;
            return;
        }
        printPlotAfterDefeat("岩铠熊");
    }

    cout << "\n" << enemy.getName() << " 想要传授你【泥巴炸弹】技能！" << endl;
    cout << "是否学习？(Y/N): ";
    char choice;
    cin >> choice;
    cin.ignore();
    cout << endl;
    if (choice == 'Y' || choice == 'y')
    {
        replaceSkill(playerPoke, new MudBomb());
    }
    else
    {
        cout << "你拒绝了学习技能。" << endl;
    }

    triggered = true;
}

// ==================== 暗影守卫（小Boss） ====================
EncounterShadow::EncounterShadow(int x, int y)
    : MustEncounterEvt(x, y, "暗影守卫") {}

void EncounterShadow::Trigger(Player& player) {
    if (triggered) return;

    printPlotBeforeShadowGuard();
    askAdjustSkills(player);

    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦，无法战斗！" << endl;
        return;
    }

    Monster_Shadow enemy;
    battle(*playerPoke, enemy, player.getBackpack());

    if (playerPoke->isDead())
    {
        triggered = true;
        return;
    }

    gainExp(*playerPoke, enemy);
    cout << "\n（暗影守卫倒下了。你感到五行正在慢慢恢复……）" << endl;
    triggered = true;
}

// ==================== 混沌龙（最终Boss） ====================
EncounterChaos::EncounterChaos(int x, int y)
    : MustEncounterEvt(x, y, "混沌龙") {}

void EncounterChaos::Trigger(Player& player) {
    if (triggered) return;

    int choice = printPlotBeforeChaosDragon();

    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦，无法战斗！" << endl;
        return;
    }

    Monster_Chaos enemy;
    battle(*playerPoke, enemy, player.getBackpack());

    if (playerPoke->isDead())
    {
        printPlotLoseToChaosDragon();
        triggered = true;
        return;
    }

    // 混沌龙被打败，五行回归——根据对话选项决定结局
    bool isBefriended = (choice == 1);  // 选A感动了它，选B/C则强行击败
    printEndingPlot(isBefriended);
    triggered = true;
}

// ==================== BuffEvent 实现 ====================
BuffEvent::BuffEvent(int x, int y, const string& desc, BuffType type)
    : BaseEvent(x, y), description(desc), buffType(type), triggered(false) {}

void BuffEvent::Trigger(Player& player) {
    if (triggered) return;

    Pokemon* poke = player.getPokemon();
    if (!poke) {
        cout << "\n[" << description << "]" << endl;
        cout << "你没有携带宝可梦，效果无法生效！" << endl;
        triggered = true;
        return;
    }

    cout << "\n========================================" << endl;
    cout << description << endl;
    cout << "========================================" << endl;

    switch (buffType) {
        // === 增益 ===
        case BUFF_HEAL_FULL:
            poke->heal(poke->getMaxHp());
            cout << "  " << poke->getName() << " 的HP回满了！" << endl;
            break;
        case BUFF_DAMAGE_BOOST:
            poke->addDamageBoost(20);
            cout << "  " << poke->getName() << " 的伤害提升20%！" << endl;
            break;
        case BUFF_SPEED_UP:
            poke->addSpeedBuff(20);
            cout << "  " << poke->getName() << " 的速度提升了20%！" << endl;
            break;
        case BUFF_DEFENSE_UP:
            poke->addDefenseBuff(20);
            cout << "  " << poke->getName() << " 的防御提升了20%！" << endl;
            break;
        case BUFF_MAXHP_UP:
            poke->setBaseHp(poke->getBaseHp() + 2);
            poke->heal(2);
            cout << "  " << poke->getName() << " 的最大HP +2！" << endl;
            break;
        // === 减益 ===
        case BUFF_HP_DOWN:
            poke->takeDamage(2);
            cout << "  " << poke->getName() << " 损失了2点HP！" << endl;
            break;
        case BUFF_ATK_DOWN:
            poke->setBaseAtk(poke->getBaseAtk() - 2);
            cout << "  " << poke->getName() << " 的攻击力永久-2！" << endl;
            break;
        case BUFF_SPEED_DOWN:
            poke->setBaseSpeed(poke->getBaseSpeed() - 3);
            cout << "  " << poke->getName() << " 的速度永久-3！" << endl;
            break;
        case BUFF_DEFENSE_DOWN:
            poke->setBaseDef(poke->getBaseDef() - 4);
            cout << "  " << poke->getName() << " 的防御永久-4！" << endl;
            break;
        case BUFF_MAXHP_DOWN:
            poke->setBaseHp(poke->getBaseHp() - 1);
            cout << "  " << poke->getName() << " 的最大HP永久-1！" << endl;
            break;
    }

    triggered = true;
    cout << endl;
}

// ==================== 道具捡起事件实现 ====================

PickupEnergyBottle::PickupEnergyBottle(int x, int y) : BaseEvent(x, y) {}

void PickupEnergyBottle::Trigger(Player& player) {
    player.getBackpack()->addItem(new EnergyBottle());
    cout << "\n[道具捡起] 你捡到了一个【能量瓶】！" << endl;
}

PickupLifeBottle::PickupLifeBottle(int x, int y) : BaseEvent(x, y) {}

void PickupLifeBottle::Trigger(Player& player) {
    player.getBackpack()->addItem(new LifeBottle());
    cout << "\n[道具捡起] 你捡到了一个【生命瓶】！" << endl;
}

PickupAttackBottle::PickupAttackBottle(int x, int y) : BaseEvent(x, y) {}

void PickupAttackBottle::Trigger(Player& player) {
    player.getBackpack()->addItem(new AttackBottle());
    cout << "\n[道具捡起] 你捡到了一个【攻击瓶】！" << endl;
}

PickupDefenseBottle::PickupDefenseBottle(int x, int y) : BaseEvent(x, y) {}

void PickupDefenseBottle::Trigger(Player& player) {
    player.getBackpack()->addItem(new DefenseBottle());
    cout << "\n[道具捡起] 你捡到了一个【防御瓶】！" << endl;
}

PickupSpeedBottle::PickupSpeedBottle(int x, int y) : BaseEvent(x, y) {}

void PickupSpeedBottle::Trigger(Player& player) {
    player.getBackpack()->addItem(new SpeedBottle());
    cout << "\n[道具捡起] 你捡到了一个【速度瓶】！" << endl;
}

PickupEvolutionPack::PickupEvolutionPack(int x, int y) : BaseEvent(x, y) {}

void PickupEvolutionPack::Trigger(Player& player) {
    player.getBackpack()->addItem(new EvolutionPack());
    cout << "\n[道具捡起] 你捡到了一个【进化包】！" << endl;
}

PickupTrapRope::PickupTrapRope(int x, int y) : BaseEvent(x, y) {}

void PickupTrapRope::Trigger(Player& player) {
    player.getBackpack()->addItem(new TrapRope());
    cout << "\n[道具捡起] 你捡到了一个【捆仙索】！" << endl;
}
}  // namespace pokemon
