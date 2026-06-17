#include "Event.h"
#include "Player.h"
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