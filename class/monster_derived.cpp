/*========================================================================
 *  monster_derived.cpp — 派生宝可梦类实现
 *  宝可梦棋盘对战游戏 · 敌方宝可梦
 *========================================================================
 *  使用预定义的技能派生类，简洁配置敌方宝可梦
 *  基类自带的 energyRecoverSkill 已处理能量回复
 *========================================================================
 */

#include "monster_derived.h"
#include "skill_derived.h"
#include "Element.h"

// ======================= 野生宝可梦（5种基础属性）=======================

// 钢甲卫 (金)
Monster_Gold::Monster_Gold()
    : Pokemon("钢甲卫", 5, 0, 0, 0, 0, 0, "金")
{
    setMaxEnergy(10); setEnergy(10);
    setMaxHp(13); setHp(13);
    setAttack(5); setDefense(10); setSpeed(4);
    setElementId(GOLD);

    setSkill(0, new MetalClaw());       // 金属爪 (金,威力3,消耗4)
    setSkill(1, new Slap());           // 拍打   (普通,威力2,消耗2)
    setSkill(2, new PowerBoost());      // 力量增幅 (增伤50%,2回合,消耗1)
    setSkill(3, new DefenseShield());   // 防御罩 (减免70%,1回合,消耗1)

    setLikedGift("矿石");
    setGiftReply("铁壁强化", "防御+2,永久生效");
}

// 翠叶灵 (木)
Monster_Wood::Monster_Wood()
    : Pokemon("翠叶灵", 5, 0, 0, 0, 0, 0, "木")
{
    setMaxEnergy(10); setEnergy(10);
    setMaxHp(10); setHp(10);
    setAttack(7); setDefense(7); setSpeed(7);
    setElementId(WOOD);

    setSkill(0, new VineWhip());        // 藤鞭 (木,威力3,消耗4)
    setSkill(1, new NeedleLeaf());      // 针叶 (普通,威力2,消耗2)
    setSkill(2, new PowerBoost());      // 力量增幅
    setSkill(3, new DefenseShield());   // 防御罩

    setLikedGift("树叶");
    setGiftReply("生长催化", "攻击力+2,永久生效");
}

// 涟漪贝 (水)
Monster_Water::Monster_Water()
    : Pokemon("涟漪贝", 5, 0, 0, 0, 0, 0, "水")
{
    setMaxEnergy(10); setEnergy(10);
    setMaxHp(11); setHp(11);
    setAttack(7); setDefense(8); setSpeed(7);
    setElementId(WATER);

    setSkill(0, new Flood());           // 天洪 (水,威力3,消耗4)
    setSkill(1, new WaterStrike());     // 水击 (普通,威力2,消耗2)
    setSkill(2, new PowerBoost());      // 力量增幅
    setSkill(3, new DefenseShield());   // 防御罩

    setLikedGift("贝壳");
    setGiftReply("水流加速", "速度+2,永久生效");
}

// 炎蹄兽 (火)
Monster_Fire::Monster_Fire()
    : Pokemon("炎蹄兽", 5, 0, 0, 0, 0, 0, "火")
{
    setMaxEnergy(10); setEnergy(10);
    setMaxHp(9); setHp(9);
    setAttack(10); setDefense(4); setSpeed(9);
    setElementId(FIRE);

    setSkill(0, new FirePunch());        // 火焰拳 (火,威力3,消耗4)
    setSkill(1, new FlyingKick());       // 飞踢 (普通,威力2,消耗2)
    setSkill(2, new PowerBoost());      // 力量增幅
    setSkill(3, new DefenseShield());   // 防御罩

    setLikedGift("火焰种子");
    setGiftReply("烈焰爆发", "攻击力+3,永久生效");
}

// 岩铠熊 (土)
Monster_Earth::Monster_Earth()
    : Pokemon("岩铠熊", 5, 0, 0, 0, 0, 0, "土")
{
    setMaxEnergy(10); setEnergy(10);
    setMaxHp(12); setHp(12);
    setAttack(8); setDefense(9); setSpeed(5);
    setElementId(EARTH);

    setSkill(0, new MudBomb());          // 泥巴炸弹 (土,威力3,消耗4)
    setSkill(1, new BearClaw());        // 熊爪 (普通,威力2,消耗2)
    setSkill(2, new PowerBoost());      // 力量增幅
    setSkill(3, new DefenseShield());   // 防御罩

    setLikedGift("岩石");
    setGiftReply("土系精通", "攻击力+1,防御+1,永久生效");
}

// ======================= Boss宝可梦 ========================

// 暗影守卫 (暗) - 小Boss
Monster_Shadow::Monster_Shadow()
    : Pokemon("暗影守卫", 10, 0, 0, 0, 0, 0, "暗")
{
    setMaxEnergy(15); setEnergy(15);
    setMaxHp(35); setHp(35);
    setAttack(18); setDefense(15); setSpeed(12);
    setElementId(DARK);

    setSkill(0, new ShadowPunch());     // 暗影拳 (普通,威力3,消耗2)
    setSkill(1, new DarkWave());        // 恶之波动 (暗,威力4,消耗3)
    setSkill(2, new NightShade());      // 黑夜魔影 (暗,威力6,消耗7)
    setSkill(3, new DefenseShield());   // 防御罩

    setLikedGift("暗影碎片");
    setGiftReply("暗影庇护", "本场战斗伤害+20%");
}

// 混沌龙 (混沌) - 最终Boss
Monster_Chaos::Monster_Chaos()
    : Pokemon("混沌龙", 15, 0, 0, 0, 0, 0, "混沌")
{
    setMaxEnergy(20); setEnergy(20);
    setMaxHp(60); setHp(60);
    setAttack(25); setDefense(20); setSpeed(18);
    setElementId(CHAOS);

    setSkill(0, new DragonBreath());    // 龙息 (普通,威力3,消耗2)
    setSkill(1, new DestructiveClaw()); // 毁灭爪击 (混沌,威力5,消耗5)
    setSkill(2, new ChaosWave());       // 混沌波动 (混沌,威力6,消耗7)
    setSkill(3, new DragonMight());     // 龙威 (混沌,威力6,消耗7,清除增益)

    setLikedGift("混沌核心");
    setGiftReply("混沌之力", "全属性+2,永久生效");
}
