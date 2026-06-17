#ifndef EVENT_H
#define EVENT_H

#include <string>

class Player;

using namespace std;

// 事件基类
class BaseEvent
{
public:
    int x, y;
    BaseEvent(int _x, int _y);
    
    // 统一虚接口
    virtual void Trigger(Player& player);
    virtual ~BaseEvent();
};

// 道具事件（仅保留接口，后续补逻辑）
class ItemEvt : public BaseEvent
{
public:
    ItemEvt(int _x, int _y);
    void Trigger(Player& player) override;
};

// NPC对话事件
class TalkEvt : public BaseEvent
{
public:
    TalkEvt(int _x, int _y);
    void Trigger(Player& player) override;
};

// 传送事件
class TeleportEvt : public BaseEvent
{
public:
    TeleportEvt(int _x, int _y);
    void Trigger(Player& player) override;
};

// 宝可梦遭遇事件（触发对话或战斗）
class EncounterEvt : public BaseEvent
{
private:
    string pokemonName;
public:
    EncounterEvt(int _x, int _y, const string& name = "");
    void Trigger(Player& player) override;
};

// Boss遭遇事件（直接进入战斗）
class BossEvt : public BaseEvent
{
private:
    string bossName;
public:
    BossEvt(int _x, int _y, const string& name = "");
    void Trigger(Player& player) override;
};

// 必遇宝可梦事件（玩家经过就强制触发战斗，含走过后回退逻辑）
class MustEncounterEvt : public BaseEvent
{
private:
    string pokemonName;
    bool triggered;  // 是否已触发（避免重复触发）
public:
    MustEncounterEvt(int _x, int _y, const string& name = "");
    void Trigger(Player& player) override;
    
    // 特殊触发：检查玩家最近6步是否经过此事件，如有则回退并触发
    // 返回 true 表示触发了必遇事件
    bool checkAndTrigger(Player& player);
    
    bool isTriggered() const { return triggered; }
    const string& getPokemonName() const { return pokemonName; }
};

#endif