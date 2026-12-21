/**
 * ========================================================================
 * Factory.cpp — 工厂模式实现
 * ========================================================================
 * 统一管理所有技能、道具、宝可梦、事件的创建逻辑
 * 外部只需传入类型标识，工厂自动生成对应对象
 * ========================================================================
 */

#include "infra/Factory.h"
#include "entity/skill_derived.h"
#include "entity/monster_derived.h"
#include <iostream>

using namespace std;

// ==================== 技能工厂实现 ====================

namespace pokemon {
Skill* SkillFactory::createSkill(SkillType type) {
    switch (type) {
        // 无属性辅助技能
        case SkillType::ENERGY_RECOVER:   return new EnergyRecover();
        case SkillType::DEFENSE_SHIELD:   return new DefenseShield();
        case SkillType::POWER_BOOST:      return new PowerBoost();

        // 野生宝可梦物理技能
        case SkillType::SLAP:             return new Slap();
        case SkillType::NEEDLE_LEAF:      return new NeedleLeaf();
        case SkillType::WATER_STRIKE:     return new WaterStrike();
        case SkillType::FLYING_KICK:      return new FlyingKick();
        case SkillType::BEAR_CLAW:        return new BearClaw();

        // 元素攻击技能
        case SkillType::METAL_CLAW:       return new MetalClaw();
        case SkillType::VINE_WHIP:        return new VineWhip();
        case SkillType::FLOOD:            return new Flood();
        case SkillType::FIRE_PUNCH:       return new FirePunch();
        case SkillType::MUD_BOMB:         return new MudBomb();
        case SkillType::THUNDER_BALL:     return new ElectroBall();

        // 暗影守卫暗系技能
        case SkillType::SHADOW_PUNCH:     return new ShadowPunch();
        case SkillType::DARK_WAVE:        return new DarkWave();
        case SkillType::NIGHT_SHADE:      return new NightShade();

        // 混沌龙混沌技能
        case SkillType::DRAGON_BREATH:    return new DragonBreath();
        case SkillType::DESTRUCTIVE_CLAW: return new DestructiveClaw();
        case SkillType::CHAOS_WAVE:       return new ChaosWave();
        case SkillType::DRAGON_MIGHT:     return new DragonMight();

        default:
            cerr << "[SkillFactory] 未知技能类型！" << endl;
            return nullptr;
    }
}

Skill* SkillFactory::createSkillByName(const string& name) {
    // 无属性辅助技能
    if (name == "能量回复")   return createSkill(SkillType::ENERGY_RECOVER);
    if (name == "防御罩")     return createSkill(SkillType::DEFENSE_SHIELD);
    if (name == "力量增幅")   return createSkill(SkillType::POWER_BOOST);

    // 野生宝可梦物理技能
    if (name == "拍打")       return createSkill(SkillType::SLAP);
    if (name == "针叶")       return createSkill(SkillType::NEEDLE_LEAF);
    if (name == "水击")       return createSkill(SkillType::WATER_STRIKE);
    if (name == "飞踢")       return createSkill(SkillType::FLYING_KICK);
    if (name == "熊爪")       return createSkill(SkillType::BEAR_CLAW);

    // 元素攻击技能
    if (name == "金属爪")     return createSkill(SkillType::METAL_CLAW);
    if (name == "藤鞭")       return createSkill(SkillType::VINE_WHIP);
    if (name == "天洪")       return createSkill(SkillType::FLOOD);
    if (name == "火焰拳")     return createSkill(SkillType::FIRE_PUNCH);
    if (name == "泥巴炸弹")   return createSkill(SkillType::MUD_BOMB);
    if (name == "电光球")     return createSkill(SkillType::THUNDER_BALL);

    // 暗影守卫暗系技能
    if (name == "暗影拳")     return createSkill(SkillType::SHADOW_PUNCH);
    if (name == "恶之波动")   return createSkill(SkillType::DARK_WAVE);
    if (name == "黑夜魔影")   return createSkill(SkillType::NIGHT_SHADE);

    // 混沌龙混沌技能
    if (name == "龙息")       return createSkill(SkillType::DRAGON_BREATH);
    if (name == "毁灭爪击")   return createSkill(SkillType::DESTRUCTIVE_CLAW);
    if (name == "混沌波动")   return createSkill(SkillType::CHAOS_WAVE);
    if (name == "龙威")       return createSkill(SkillType::DRAGON_MIGHT);

    cerr << "[SkillFactory] 未知技能名称：" << name << endl;
    return nullptr;
}

vector<string> SkillFactory::getAllSkillNames() {
    return {
        "能量回复", "防御罩", "力量增幅",
        "拍打", "针叶", "水击", "飞踢", "熊爪",
        "金属爪", "藤鞭", "天洪", "火焰拳", "泥巴炸弹", "电光球",
        "暗影拳", "恶之波动", "黑夜魔影",
        "龙息", "毁灭爪击", "混沌波动", "龙威"
    };
}


// ==================== 道具工厂实现 ====================

Item* ItemFactory::createItem(FactoryItemType type) {
    switch (type) {
        case FactoryItemType::ENERGY_BOTTLE:   return new EnergyBottle();
        case FactoryItemType::LIFE_BOTTLE:     return new LifeBottle();
        case FactoryItemType::ATTACK_BOTTLE:   return new AttackBottle();
        case FactoryItemType::DEFENSE_BOTTLE:  return new DefenseBottle();
        case FactoryItemType::SPEED_BOTTLE:    return new SpeedBottle();
        case FactoryItemType::EVOLUTION_PACK:  return new EvolutionPack();
        case FactoryItemType::TRAP_ROPE:       return new TrapRope();

        default:
            cerr << "[ItemFactory] 未知道具类型！" << endl;
            return nullptr;
    }
}

Item* ItemFactory::createItemByName(const string& name) {
    if (name == "能量瓶")   return createItem(FactoryItemType::ENERGY_BOTTLE);
    if (name == "生命瓶")   return createItem(FactoryItemType::LIFE_BOTTLE);
    if (name == "攻击瓶")   return createItem(FactoryItemType::ATTACK_BOTTLE);
    if (name == "防御瓶")   return createItem(FactoryItemType::DEFENSE_BOTTLE);
    if (name == "速度瓶")   return createItem(FactoryItemType::SPEED_BOTTLE);
    if (name == "进化包")   return createItem(FactoryItemType::EVOLUTION_PACK);
    if (name == "捆仙索")   return createItem(FactoryItemType::TRAP_ROPE);

    cerr << "[ItemFactory] 未知道具名称：" << name << endl;
    return nullptr;
}

vector<string> ItemFactory::getAllItemNames() {
    return {
        "能量瓶", "生命瓶", "攻击瓶", "防御瓶", "速度瓶", "进化包", "捆仙索"
    };
}


// ==================== 宝可梦工厂实现 ====================

Pokemon* PokemonFactory::createPokemon(PokemonType type) {
    switch (type) {
        case PokemonType::PIKACHU:  return new Pokemon("皮卡丘", 1, 50, 30, 10, 8, 12, "电");
        case PokemonType::GOLD:     return new Monster_Gold();
        case PokemonType::WOOD:     return new Monster_Wood();
        case PokemonType::WATER:    return new Monster_Water();
        case PokemonType::FIRE:     return new Monster_Fire();
        case PokemonType::EARTH:    return new Monster_Earth();
        case PokemonType::SHADOW:   return new Monster_Shadow();
        case PokemonType::CHAOS:    return new Monster_Chaos();

        default:
            cerr << "[PokemonFactory] 未知宝可梦类型！" << endl;
            return nullptr;
    }
}

Pokemon* PokemonFactory::createPokemonByName(const string& name) {
    if (name == "皮卡丘")     return createPokemon(PokemonType::PIKACHU);
    if (name == "钢甲卫")     return createPokemon(PokemonType::GOLD);
    if (name == "翠叶灵")     return createPokemon(PokemonType::WOOD);
    if (name == "涟漪贝")     return createPokemon(PokemonType::WATER);
    if (name == "炎蹄兽")     return createPokemon(PokemonType::FIRE);
    if (name == "岩铠熊")     return createPokemon(PokemonType::EARTH);
    if (name == "暗影守卫")   return createPokemon(PokemonType::SHADOW);
    if (name == "混沌龙")     return createPokemon(PokemonType::CHAOS);

    cerr << "[PokemonFactory] 未知宝可梦名称：" << name << endl;
    return nullptr;
}

vector<string> PokemonFactory::getAllPokemonNames() {
    return {
        "皮卡丘", "钢甲卫", "翠叶灵", "涟漪贝", "炎蹄兽", "岩铠熊", "暗影守卫", "混沌龙"
    };
}


// ==================== 事件工厂实现 ====================

BaseEvent* EventFactory::createEvent(EventType type, int x, int y) {
    switch (type) {
        case EventType::ITEM:             return new ItemEvt(x, y);
        case EventType::TALK:             return new TalkEvt(x, y);
        case EventType::TELEPORT:         return new TeleportEvt(x, y);
        case EventType::ENCOUNTER:        return new EncounterEvt(x, y);
        case EventType::BOSS:             return new BossEvt(x, y);

        // 必遇宝可梦事件
        case EventType::ENCOUNTER_GOLD:   return new EncounterGold(x, y);
        case EventType::ENCOUNTER_WOOD:   return new EncounterWood(x, y);
        case EventType::ENCOUNTER_WATER:  return new EncounterWater(x, y);
        case EventType::ENCOUNTER_FIRE:   return new EncounterFire(x, y);
        case EventType::ENCOUNTER_EARTH:  return new EncounterEarth(x, y);
        case EventType::ENCOUNTER_SHADOW: return new EncounterShadow(x, y);
        case EventType::ENCOUNTER_CHAOS:  return new EncounterChaos(x, y);

        // Buff事件
        case EventType::BUFF_HEAL_FULL:    return new BuffEvent(x, y, "治愈温泉", BUFF_HEAL_FULL);
        case EventType::BUFF_DAMAGE_BOOST: return new BuffEvent(x, y, "力量果实", BUFF_DAMAGE_BOOST);
        case EventType::BUFF_SPEED_UP:     return new BuffEvent(x, y, "疾风羽毛", BUFF_SPEED_UP);
        case EventType::BUFF_DEFENSE_UP:   return new BuffEvent(x, y, "铁壁护符", BUFF_DEFENSE_UP);
        case EventType::BUFF_MAXHP_UP:     return new BuffEvent(x, y, "生命之种", BUFF_MAXHP_UP);
        case EventType::BUFF_HP_DOWN:      return new BuffEvent(x, y, "荆棘丛", BUFF_HP_DOWN);
        case EventType::BUFF_ATK_DOWN:     return new BuffEvent(x, y, "毒雾沼泽", BUFF_ATK_DOWN);
        case EventType::BUFF_SPEED_DOWN:   return new BuffEvent(x, y, "催眠花粉", BUFF_SPEED_DOWN);
        case EventType::BUFF_DEFENSE_DOWN: return new BuffEvent(x, y, "岩石陷阱", BUFF_DEFENSE_DOWN);
        case EventType::BUFF_MAXHP_DOWN:   return new BuffEvent(x, y, "诅咒娃娃", BUFF_MAXHP_DOWN);

        // 道具捡起事件
        case EventType::PICKUP_ENERGY_BOTTLE:      return new PickupEnergyBottle(x, y);
        case EventType::PICKUP_LIFE_BOTTLE:        return new PickupLifeBottle(x, y);
        case EventType::PICKUP_ATTACK_BOTTLE:      return new PickupAttackBottle(x, y);
        case EventType::PICKUP_DEFENSE_BOTTLE:     return new PickupDefenseBottle(x, y);
        case EventType::PICKUP_SPEED_BOTTLE:       return new PickupSpeedBottle(x, y);
        case EventType::PICKUP_EVOLUTION_PACK:     return new PickupEvolutionPack(x, y);
        case EventType::PICKUP_TRAP_ROPE:          return new PickupTrapRope(x, y);

        default:
            cerr << "[EventFactory] 未知事件类型！" << endl;
            return nullptr;
    }
}

BaseEvent* EventFactory::createEventByName(const string& name, int x, int y) {
    if (name == "道具事件")     return createEvent(EventType::ITEM, x, y);
    if (name == "对话事件")     return createEvent(EventType::TALK, x, y);
    if (name == "传送事件")     return createEvent(EventType::TELEPORT, x, y);
    if (name == "遭遇事件")     return createEvent(EventType::ENCOUNTER, x, y);
    if (name == "Boss事件")     return createEvent(EventType::BOSS, x, y);

    // 必遇宝可梦事件
    if (name == "钢甲卫遭遇")   return createEvent(EventType::ENCOUNTER_GOLD, x, y);
    if (name == "翠叶灵遭遇")   return createEvent(EventType::ENCOUNTER_WOOD, x, y);
    if (name == "涟漪贝遭遇")   return createEvent(EventType::ENCOUNTER_WATER, x, y);
    if (name == "炎蹄兽遭遇")   return createEvent(EventType::ENCOUNTER_FIRE, x, y);
    if (name == "岩铠熊遭遇")   return createEvent(EventType::ENCOUNTER_EARTH, x, y);
    if (name == "暗影守卫遭遇") return createEvent(EventType::ENCOUNTER_SHADOW, x, y);
    if (name == "混沌龙遭遇")   return createEvent(EventType::ENCOUNTER_CHAOS, x, y);

    // Buff事件
    if (name == "治愈温泉")     return createEvent(EventType::BUFF_HEAL_FULL, x, y);
    if (name == "力量果实")     return createEvent(EventType::BUFF_DAMAGE_BOOST, x, y);
    if (name == "疾风羽毛")     return createEvent(EventType::BUFF_SPEED_UP, x, y);
    if (name == "铁壁护符")     return createEvent(EventType::BUFF_DEFENSE_UP, x, y);
    if (name == "生命之种")     return createEvent(EventType::BUFF_MAXHP_UP, x, y);
    if (name == "荆棘丛")       return createEvent(EventType::BUFF_HP_DOWN, x, y);
    if (name == "毒雾沼泽")     return createEvent(EventType::BUFF_ATK_DOWN, x, y);
    if (name == "催眠花粉")     return createEvent(EventType::BUFF_SPEED_DOWN, x, y);
    if (name == "岩石陷阱")     return createEvent(EventType::BUFF_DEFENSE_DOWN, x, y);
    if (name == "诅咒娃娃")     return createEvent(EventType::BUFF_MAXHP_DOWN, x, y);

    // 道具捡起事件
    if (name == "能量瓶")       return createEvent(EventType::PICKUP_ENERGY_BOTTLE, x, y);
    if (name == "生命瓶")       return createEvent(EventType::PICKUP_LIFE_BOTTLE, x, y);
    if (name == "攻击瓶")       return createEvent(EventType::PICKUP_ATTACK_BOTTLE, x, y);
    if (name == "防御瓶")       return createEvent(EventType::PICKUP_DEFENSE_BOTTLE, x, y);
    if (name == "速度瓶")       return createEvent(EventType::PICKUP_SPEED_BOTTLE, x, y);
    if (name == "进化包")       return createEvent(EventType::PICKUP_EVOLUTION_PACK, x, y);
    if (name == "捆仙索")       return createEvent(EventType::PICKUP_TRAP_ROPE, x, y);

    cerr << "[EventFactory] 未知事件名称：" << name << endl;
    return nullptr;
}
}  // namespace pokemon
