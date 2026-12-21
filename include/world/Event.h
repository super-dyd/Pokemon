#ifndef EVENT_H
#define EVENT_H

#include <string>

namespace pokemon {
class Player;

using namespace std;

// ==================== Buff事件效果类型 ====================
enum BuffType {
    BUFF_HEAL_FULL,       // 治愈温泉：生命回满
    BUFF_DAMAGE_BOOST,    // 力量果实：增伤20%
    BUFF_SPEED_UP,        // 疾风羽毛：增速20%
    BUFF_DEFENSE_UP,      // 铁壁护符：增防20%
    BUFF_MAXHP_UP,        // 生命之种：最大HP+2
    BUFF_HP_DOWN,         // 荆棘丛：-2生命值
    BUFF_ATK_DOWN,        // 毒雾沼泽：-2攻击力
    BUFF_SPEED_DOWN,      // 催眠花粉：-3速度
    BUFF_DEFENSE_DOWN,    // 岩石陷阱：-4防御
    BUFF_MAXHP_DOWN       // 诅咒娃娃：-1最大HP
};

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
protected:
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

// 钢甲卫遭遇事件
class EncounterGold : public MustEncounterEvt {
public:
    EncounterGold(int x, int y);
    void Trigger(Player& player) override;
};

// 翠叶灵遭遇事件
class EncounterWood : public MustEncounterEvt {
public:
    EncounterWood(int x, int y);
    void Trigger(Player& player) override;
};

// 涟漪贝遭遇事件
class EncounterWater : public MustEncounterEvt {
public:
    EncounterWater(int x, int y);
    void Trigger(Player& player) override;
};

// 炎蹄兽遭遇事件
class EncounterFire : public MustEncounterEvt {
public:
    EncounterFire(int x, int y);
    void Trigger(Player& player) override;
};

// 岩铠熊遭遇事件
class EncounterEarth : public MustEncounterEvt {
public:
    EncounterEarth(int x, int y);
    void Trigger(Player& player) override;
};

// 暗影守卫（小Boss）遭遇事件
class EncounterShadow : public MustEncounterEvt {
public:
    EncounterShadow(int x, int y);
    void Trigger(Player& player) override;
};

// 混沌龙（最终Boss）遭遇事件
class EncounterChaos : public MustEncounterEvt {
public:
    EncounterChaos(int x, int y);
    void Trigger(Player& player) override;
};

// ==================== Buff/减益事件（通用一次性事件）====================
class BuffEvent : public BaseEvent {
private:
    string description;
    BuffType buffType;
    bool triggered;
public:
    BuffEvent(int x, int y, const string& desc, BuffType type);
    void Trigger(Player& player) override;
};

// ==================== 道具捡起事件 ====================

// 能量瓶捡起事件
class PickupEnergyBottle : public BaseEvent {
public:
    PickupEnergyBottle(int x, int y);
    void Trigger(Player& player) override;
};

// 生命瓶捡起事件
class PickupLifeBottle : public BaseEvent {
public:
    PickupLifeBottle(int x, int y);
    void Trigger(Player& player) override;
};

// 攻击瓶捡起事件
class PickupAttackBottle : public BaseEvent {
public:
    PickupAttackBottle(int x, int y);
    void Trigger(Player& player) override;
};

// 防御瓶捡起事件
class PickupDefenseBottle : public BaseEvent {
public:
    PickupDefenseBottle(int x, int y);
    void Trigger(Player& player) override;
};

// 速度瓶捡起事件
class PickupSpeedBottle : public BaseEvent {
public:
    PickupSpeedBottle(int x, int y);
    void Trigger(Player& player) override;
};

// 进化包捡起事件
class PickupEvolutionPack : public BaseEvent {
public:
    PickupEvolutionPack(int x, int y);
    void Trigger(Player& player) override;
};

// 捆仙索捡起事件
class PickupTrapRope : public BaseEvent {
public:
    PickupTrapRope(int x, int y);
    void Trigger(Player& player) override;
};

}  // namespace pokemon

#endif