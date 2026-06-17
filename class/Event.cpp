#include "Event.h"
#include "monster_derived.h"
#include "Player.h"
#include "../functions/F_all.h"
#include <iostream>
#include <string>

using namespace std;

// ===== BaseEvent 基类实现 =====

BaseEvent::BaseEvent(int _x, int _y) : x(_x), y(_y) {}

void BaseEvent::Trigger(Player& player)
{
    cout << "(" << x << "," << y << ") 默认空白事件" << endl;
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

// ===== 必遇宝可梦事件 =====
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
    if (triggered) return;   // 已经触发过则跳过
    
    cout << "\n★ 必遇事件触发！(" << x << "," << y << ") 钢甲卫 出现了！★" << endl;
    
    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦，无法战斗！" << endl;
        return;
    }
    
    Monster_Gold enemy;
    battle(*playerPoke, enemy);
    
    triggered = true;
    cout << "（战斗结束，继续前进）" << endl;
}

// ==================== 翠叶灵 ====================
EncounterWood::EncounterWood(int x, int y)
    : MustEncounterEvt(x, y, "翠叶灵") {}

void EncounterWood::Trigger(Player& player) {
    if (triggered) return;
    
    cout << "\n★ 必遇事件触发！(" << x << "," << y << ") 翠叶灵 出现了！★" << endl;
    
    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦，无法战斗！" << endl;
        return;
    }
    
    Monster_Wood enemy;
    battle(*playerPoke, enemy);
    
    triggered = true;
    cout << "（战斗结束，继续前进）" << endl;
}

// ==================== 涟漪贝 ====================
EncounterWater::EncounterWater(int x, int y)
    : MustEncounterEvt(x, y, "涟漪贝") {}

void EncounterWater::Trigger(Player& player) {
    if (triggered) return;
    
    cout << "\n★ 必遇事件触发！(" << x << "," << y << ") 涟漪贝 出现了！★" << endl;
    
    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦，无法战斗！" << endl;
        return;
    }
    
    Monster_Water enemy;
    battle(*playerPoke, enemy);
    
    triggered = true;
    cout << "（战斗结束，继续前进）" << endl;
}

// ==================== 炎蹄兽 ====================
EncounterFire::EncounterFire(int x, int y)
    : MustEncounterEvt(x, y, "炎蹄兽") {}

void EncounterFire::Trigger(Player& player) {
    if (triggered) return;
    
    cout << "\n★ 必遇事件触发！(" << x << "," << y << ") 炎蹄兽 出现了！★" << endl;
    
    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦，无法战斗！" << endl;
        return;
    }
    
    Monster_Fire enemy;
    battle(*playerPoke, enemy);
    
    triggered = true;
    cout << "（战斗结束，继续前进）" << endl;
}

// ==================== 岩铠熊 ====================
EncounterEarth::EncounterEarth(int x, int y)
    : MustEncounterEvt(x, y, "岩铠熊") {}

void EncounterEarth::Trigger(Player& player) {
    if (triggered) return;
    
    cout << "\n★ 必遇事件触发！(" << x << "," << y << ") 岩铠熊 出现了！★" << endl;
    
    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦，无法战斗！" << endl;
        return;
    }
    
    Monster_Earth enemy;
    battle(*playerPoke, enemy);
    
    triggered = true;
    cout << "（战斗结束，继续前进）" << endl;
}

// ==================== 暗影守卫（小Boss） ====================
EncounterShadow::EncounterShadow(int x, int y)
    : MustEncounterEvt(x, y, "暗影守卫") {}

void EncounterShadow::Trigger(Player& player) {
    if (triggered) return;
    
    cout << "\n★ Boss遭遇事件触发！(" << x << "," << y << ") 暗影守卫 出现了！★" << endl;
    
    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦，无法战斗！" << endl;
        return;
    }
    
    Monster_Shadow enemy;
    battle(*playerPoke, enemy);
    
    triggered = true;
    cout << "（Boss战结束，继续前进）" << endl;
}

// ==================== 混沌龙（最终Boss） ====================
EncounterChaos::EncounterChaos(int x, int y)
    : MustEncounterEvt(x, y, "混沌龙") {}

void EncounterChaos::Trigger(Player& player) {
    if (triggered) return;
    
    cout << "\n★ 最终Boss遭遇事件触发！(" << x << "," << y << ") 混沌龙 出现了！★" << endl;
    
    Pokemon* playerPoke = player.getPokemon();
    if (!playerPoke) {
        cout << "你没有携带宝可梦，无法战斗！" << endl;
        return;
    }
    
    Monster_Chaos enemy;
    battle(*playerPoke, enemy);
    
    triggered = true;
    cout << "（最终Boss战结束，继续前进）" << endl;
}
