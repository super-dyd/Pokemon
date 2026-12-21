#ifndef ITEM_H
#define ITEM_H

#include <string>
namespace pokemon {
class Pokemon;  // 前向声明

// ==================== 枚举 ====================
enum UseScene  { SCENE_OUTSIDE_BATTLE, SCENE_IN_BATTLE };
enum ItemType  {
    ITEM_ENERGY_BOTTLE,   // 能量瓶
    ITEM_LIFE_BOTTLE,     // 生命瓶
    ITEM_ATTACK_BOTTLE,   // 攻击瓶（限制型）
    ITEM_SPEED_BOTTLE,    // 速度瓶（限制型）
    ITEM_DEFENSE_BOTTLE,  // 防御瓶（限制型）
    ITEM_EVOLUTION_PACK,  // 进化包
    ITEM_TRAP_ROPE        // 捆仙索
};

// ==================== 属性瓶状态结构体 ====================
// 限制型道具不可叠加：所有属性瓶共用同一个pending状态
// 耐药性：战斗结束后递增，第二次战斗前使用会失败
struct PendingStatBuff {
    bool   active;          // 是否有待生效的属性加成
    int    statFlag;        // 0=攻击, 1=防御, 2=速度
    double bonus;           // 加成比例
    int    usedBattlesAgo;  // 距上次使用的战斗数（耐药性：0=刚用，1=隔一场，2=可再用）
};

extern PendingStatBuff g_pendingStatBuff;

// ==================== 道具基类 ====================
class Item {
protected:
    std::string name;
    std::string desc;
    ItemType    type;
    bool        limited;              // 是否限制型道具
    int         maxUsesPerBattle;     // 每战最大使用次数，-1=无限
    int         currentUsesThisBattle;

public:
    Item(const std::string& n, const std::string& d, ItemType t,
         bool isLimited = false, int maxUses = -1);
    virtual ~Item() {}

    const std::string& getName()  const { return name; }
    const std::string& getDesc()  const { return desc; }
    ItemType           getType()  const { return type; }
    bool               isLimited()const { return limited; }

    void resetBattleUses() { currentUsesThisBattle = 0; }
    bool canUseNow() const {
        return maxUsesPerBattle == -1 || currentUsesThisBattle < maxUsesPerBattle;
    }

    virtual bool use(Pokemon* target, UseScene scene) = 0;

    // 限制型道具回调（默认空实现）
    virtual void onBattleStart() {}
    virtual void onBattleEnd()   {}
};

// ==================== 能量瓶 ====================
// 战斗中使用，每战限1次，不消耗回合，回复5点能量
class EnergyBottle : public Item {
public:
    EnergyBottle();
    bool use(Pokemon* target, UseScene scene) override;
};

// ==================== 生命瓶 ====================
// 战斗外：无限次，回满HP；战斗中：每战限1次，不消耗回合，回复3HP
class LifeBottle : public Item {
public:
    LifeBottle();
    bool use(Pokemon* target, UseScene scene) override;
};

// ==================== 属性瓶（攻击/防御/速度）====================
// 战斗外使用，下次战斗对应属性加成，限制型（不可叠加、战斗后消失、耐药性）
// statFlag: 0=攻击+10%, 1=防御+10%, 2=速度+20%
class StatBottle : public Item {
protected:
    int    statFlag;
    double bonus;
public:
    StatBottle(int stat, double bon, const std::string& itemName);
    bool use(Pokemon* target, UseScene scene) override;
    void onBattleStart() override;
    void onBattleEnd()   override;

    // 应用pending buff到目标
    static void applyPending(Pokemon* target);
    // 战斗结束清理（逃跑也调用）
    static void clearOnBattleEnd();
    // 战斗结束递增耐药性
    static void onBattleEndIncrement();
};

// ==================== 攻击瓶 ====================
class AttackBottle : public StatBottle {
public:
    AttackBottle();
};

// ==================== 防御瓶 ====================
class DefenseBottle : public StatBottle {
public:
    DefenseBottle();
};

// ==================== 速度瓶 ====================
class SpeedBottle : public StatBottle {
public:
    SpeedBottle();
};

// ==================== 进化包 ====================
// 战斗外使用，随机某项基础属性上限+1
// 0=maxHP, 1=maxEnergy, 2=攻击, 3=防御, 4=速度
class EvolutionPack : public Item {
public:
    EvolutionPack();
    bool use(Pokemon* target, UseScene scene) override;
};

// ==================== 捆仙索 ====================
// 战斗中使用，每战限1次，敌方下回合无法发动技能
class TrapRope : public Item {
public:
    TrapRope();
    bool use(Pokemon* target, UseScene scene) override;
    void onBattleStart() override;
    void onBattleEnd()   override;
};

}  // namespace pokemon

#endif
