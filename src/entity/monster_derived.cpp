/*========================================================================
 *  monster_derived.cpp — 派生宝可梦类实现
 *  宝可梦棋盘对战游戏 · 敌方宝可梦
 *========================================================================
 *  使用预定义的技能派生类，简洁配置敌方宝可梦
 *  基类自带的 energyRecoverSkill 已处理能量回复
 *
 *  【属性计算公式】（等级成长）
 *  delta = level - 1
 *  maxEnergy = baseMaxEne + delta * 3
 *  maxHp     = baseHp     + delta * 2
 *  attack    = baseAtk    + delta * 1
 *  defense   = baseDef    + delta * 1
 *  speed     = baseSpeed  + delta * 1
 *========================================================================
 */

#include "entity/monster_derived.h"
#include "entity/skill_derived.h"
#include "entity/Element.h"
#include <string>

using namespace std;

// ======================= 野生宝可梦（5种基础属性）=======================
// 等级5：delta = 4，成长值：能量+12、HP+8、攻/防/速+4

// 钢甲卫 (金) - 高防御型
namespace pokemon {
Monster_Gold::Monster_Gold()
    : Pokemon("钢甲卫", 5, 0, 0, 0, 0, 0, "金")
{
    // 基础属性设置（等级成长后：能量10、HP13、攻5、防10、速4）
    setBaseMaxEne(-2);  // -2 + 12 = 10
    setBaseHp(5);       // 5 + 8 = 13
    setBaseAtk(1);      // 1 + 4 = 5
    setBaseDef(6);      // 6 + 4 = 10
    setBaseSpeed(0);    // 0 + 4 = 4
    setElementId(GOLD);

    setSkill(0, new MetalClaw());       // 金属爪 (金,威力3,消耗4)
    setSkill(1, new Slap());            // 拍打   (普通,威力2,消耗2)
    setSkill(2, new PowerBoost());      // 力量增幅 (增伤50%,2回合,消耗1)
    setSkill(3, new DefenseShield());   // 防御罩 (减免70%,1回合,消耗1)

    setLikedGift("磨刀石");
    setGiftReply("铁壁强化", "防御+2,永久生效");
}

// 翠叶灵 (木) - 平衡型
Monster_Wood::Monster_Wood()
    : Pokemon("翠叶灵", 5, 0, 0, 0, 0, 0, "木")
{
    // 基础属性设置（等级成长后：能量10、HP10、攻7、防7、速7）
    setBaseMaxEne(-2);  // -2 + 12 = 10
    setBaseHp(2);       // 2 + 8 = 10
    setBaseAtk(3);      // 3 + 4 = 7
    setBaseDef(3);      // 3 + 4 = 7
    setBaseSpeed(3);    // 3 + 4 = 7
    setElementId(WOOD);

    setSkill(0, new VineWhip());        // 藤鞭 (木,威力3,消耗4)
    setSkill(1, new NeedleLeaf());      // 针叶 (普通,威力2,消耗2)
    setSkill(2, new PowerBoost());      // 力量增幅
    setSkill(3, new DefenseShield());   // 防御罩

    setLikedGift("晨露瓶");
    setGiftReply("生长催化", "攻击力+2,永久生效");
}

// 涟漪贝 (水) - 防御型
Monster_Water::Monster_Water()
    : Pokemon("涟漪贝", 5, 0, 0, 0, 0, 0, "水")
{
    // 基础属性设置（等级成长后：能量10、HP11、攻7、防8、速7）
    setBaseMaxEne(-2);  // -2 + 12 = 10
    setBaseHp(3);       // 3 + 8 = 11
    setBaseAtk(3);      // 3 + 4 = 7
    setBaseDef(4);      // 4 + 4 = 8
    setBaseSpeed(3);    // 3 + 4 = 7
    setElementId(WATER);

    setSkill(0, new Flood());           // 天洪 (水,威力3,消耗4)
    setSkill(1, new WaterStrike());     // 水击 (普通,威力2,消耗2)
    setSkill(2, new PowerBoost());      // 力量增幅
    setSkill(3, new DefenseShield());   // 防御罩

    setLikedGift("彩虹贝");
    setGiftReply("水流加速", "速度+2,永久生效");
}

// 炎蹄兽 (火) - 高攻击型
Monster_Fire::Monster_Fire()
    : Pokemon("炎蹄兽", 5, 0, 0, 0, 0, 0, "火")
{
    // 基础属性设置（等级成长后：能量10、HP9、攻10、防4、速9）
    setBaseMaxEne(-2);  // -2 + 12 = 10
    setBaseHp(1);       // 1 + 8 = 9
    setBaseAtk(6);      // 6 + 4 = 10
    setBaseDef(0);      // 0 + 4 = 4
    setBaseSpeed(5);    // 5 + 4 = 9
    setElementId(FIRE);

    setSkill(0, new FirePunch());       // 火焰拳 (火,威力3,消耗4)
    setSkill(1, new FlyingKick());      // 飞踢 (普通,威力2,消耗2)
    setSkill(2, new PowerBoost());      // 力量增幅
    setSkill(3, new DefenseShield());   // 防御罩

    setLikedGift("烈焰勋章");
    setGiftReply("烈焰爆发", "攻击力+3,永久生效");
}

// 岩铠熊 (土) - 坦克型
Monster_Earth::Monster_Earth()
    : Pokemon("岩铠熊", 5, 0, 0, 0, 0, 0, "土")
{
    // 基础属性设置（等级成长后：能量10、HP12、攻8、防9、速5）
    setBaseMaxEne(-2);  // -2 + 12 = 10
    setBaseHp(4);       // 4 + 8 = 12
    setBaseAtk(4);      // 4 + 4 = 8
    setBaseDef(5);      // 5 + 4 = 9
    setBaseSpeed(1);    // 1 + 4 = 5
    setElementId(EARTH);

    setSkill(0, new MudBomb());         // 泥巴炸弹 (土,威力3,消耗4)
    setSkill(1, new BearClaw());        // 熊爪 (普通,威力2,消耗2)
    setSkill(2, new PowerBoost());      // 力量增幅
    setSkill(3, new DefenseShield());   // 防御罩

    setLikedGift("蜜糖石");
    setGiftReply("土系精通", "攻击力+1,防御+1,永久生效");
}

// ======================= Boss宝可梦 ========================
// 暗影守卫（等级10）：delta = 9，成长值：能量+27、HP+18、攻/防/速+9
// 混沌龙（等级15）：delta = 14，成长值：能量+42、HP+28、攻/防/速+14

// 暗影守卫 (暗) - 小Boss
Monster_Shadow::Monster_Shadow()
    : Pokemon("暗影守卫", 10, 0, 0, 0, 0, 0, "暗")
{
    // 基础属性设置（等级成长后：能量15、HP35、攻18、防15、速12）
    setBaseMaxEne(-12); // -12 + 27 = 15
    setBaseHp(17);      // 17 + 18 = 35
    setBaseAtk(9);      // 9 + 9 = 18
    setBaseDef(6);      // 6 + 9 = 15
    setBaseSpeed(3);    // 3 + 9 = 12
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
    // 基础属性设置（等级成长后：能量20、HP60、攻25、防20、速18）
    setBaseMaxEne(-22); // -22 + 42 = 20
    setBaseHp(32);      // 32 + 28 = 60
    setBaseAtk(11);     // 11 + 14 = 25
    setBaseDef(6);      // 6 + 14 = 20
    setBaseSpeed(4);    // 4 + 14 = 18
    setElementId(CHAOS);

    setSkill(0, new DragonBreath());    // 龙息 (普通,威力3,消耗2)
    setSkill(1, new DestructiveClaw()); // 毁灭爪击 (混沌,威力5,消耗5)
    setSkill(2, new ChaosWave());       // 混沌波动 (混沌,威力6,消耗7)
    setSkill(3, new DragonMight());     // 龙威 (混沌,威力6,消耗7,清除增益)

    setLikedGift("混沌核心");
    setGiftReply("混沌之力", "全属性+2,永久生效");
    setPersonality("性格狂暴，毁灭一切秩序。");
}

// ======================= 各派生类性格重写 ========================

string Monster_Gold::getPersonality() const {
    return "性格坚毅，坚如磐石。";
}

string Monster_Wood::getPersonality() const {
    return "性格温和，亲近自然。";
}

string Monster_Water::getPersonality() const {
    return "性格柔和，以柔克刚。";
}

string Monster_Fire::getPersonality() const {
    return "性格热血，永不言退。";
}

string Monster_Earth::getPersonality() const {
    return "性格稳重，厚积薄发。";
}

string Monster_Shadow::getPersonality() const {
    return "性格阴沉，来去如风。";
}

string Monster_Chaos::getPersonality() const {
    return "性格狂暴，毁灭一切秩序。";
}
}  // namespace pokemon
