#ifndef SKILL_DERIVED_H
#define SKILL_DERIVED_H

/*========================================================================
 *  skill_derived.h — 全部技能派生类声明
 *  宝可梦棋盘对战游戏 · 技能系统
 *  编译器: Dev-C++ 5.11 (MinGW GCC)
 *========================================================================
 *  技能总数: 21
 *  分组:
 *    一、无属性辅助技能 ×3
 *    二、野生宝可梦物理技能 ×5
 *    三、元素攻击技能 ×6
 *    四、暗影守卫暗系技能 ×3
 *    五、混沌龙混沌技能 ×4
 *========================================================================
 */

#include "entity/Skill.h"

/*==================================================================
 *  一、无属性辅助技能
 *     属性:"-"  伤害:0  buff参数见各技能注释
 *==================================================================*/

// 1. 能量回复: 消耗0 回复5能量 buffType=4(回能) 持续1回合
namespace pokemon {
class EnergyRecover : public DefaultSkill {
public:
    EnergyRecover();
};

// 2. 防御罩: 消耗1 本回合减免70%伤害 buffType=3(护盾) 持续1回合
class DefenseShield : public DefaultSkill {
public:
    DefenseShield();
};

// 3. 力量增幅: 消耗1 下回合增伤50% buffType=1(增伤) 持续1回合
class PowerBoost : public DefaultSkill {
public:
    PowerBoost();
};


/*==================================================================
 *  二、野生宝可梦专属普通物理技能
 *     统一: 消耗2 属性"物理" 基础伤害2 buff无
 *==================================================================*/

class Slap : public DefaultSkill {          // 4. 拍打 — 钢甲卫
public:
    Slap();
};

class NeedleLeaf : public DefaultSkill {    // 5. 针叶 — 翠叶灵
public:
    NeedleLeaf();
};

class WaterStrike : public DefaultSkill {   // 6. 水击 — 涟漪贝
public:
    WaterStrike();
};

class FlyingKick : public DefaultSkill {    // 7. 飞踢 — 炎蹄兽
public:
    FlyingKick();
};

class BearClaw : public DefaultSkill {      // 8. 熊爪 — 岩铠熊
public:
    BearClaw();
};


/*==================================================================
 *  三、元素攻击技能
 *     统一: 消耗4 对应五行/电属性 基础伤害3 buff无
 *==================================================================*/

class MetalClaw : public DefaultSkill {     //  9. 金属爪 — 金属性
public:
    MetalClaw();
};

class VineWhip : public DefaultSkill {      // 10. 藤鞭 — 木属性
public:
    VineWhip();
};

class Flood : public DefaultSkill {         // 11. 天洪 — 水属性
public:
    Flood();
};

class FirePunch : public DefaultSkill {     // 12. 火焰拳 — 火属性
public:
    FirePunch();
};

class MudBomb : public DefaultSkill {       // 13. 泥巴炸弹 — 土属性
public:
    MudBomb();
};

class ElectroBall : public DefaultSkill {   // 14. 电光球 — 电属性
public:
    ElectroBall();
};


/*==================================================================
 *  四、小Boss暗影守卫暗系技能
 *     暗属性无克制/被克制关系
 *==================================================================*/

class ShadowPunch : public DefaultSkill {   // 15. 暗影拳: 消耗2 物理 伤害3
public:
    ShadowPunch();
};

class DarkWave : public DefaultSkill {      // 16. 恶之波动: 消耗3 暗 伤害4
public:
    DarkWave();
};

class NightShade : public DefaultSkill {    // 17. 黑夜魔影: 消耗7 暗 伤害6
public:
    NightShade();
};


/*==================================================================
 *  五、最终Boss混沌龙混沌技能
 *     混沌属性无克制/被克制关系
 *==================================================================*/

class DragonBreath : public DefaultSkill {     // 18. 龙息: 消耗2 物理 伤害3
public:
    DragonBreath();
};

class DestructiveClaw : public DefaultSkill {  // 19. 毁灭爪击: 消耗5 混沌 伤害5
public:
    DestructiveClaw();
};

class ChaosWave : public DefaultSkill {        // 20. 混沌波动: 消耗7 混沌 伤害6
public:
    ChaosWave();
};

// 21. 龙威: 消耗7 混沌 伤害6
//     效果: 清空玩家全部临时百分比增益 buffType=6(敌方减益) 持续2回合
class DragonMight : public DefaultSkill {
public:
    DragonMight();
};

}  // namespace pokemon

#endif // SKILL_DERIVED_H
