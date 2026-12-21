#ifndef FACTORY_H
#define FACTORY_H

/**
 * ========================================================================
 * 工厂模式（Factory Pattern）实现
 * ========================================================================
 * 核心思想：将各类对象的实例化创建逻辑统一封装到工厂类中，
 *          对外隐藏底层new创建细节，外部无需关心对象具体的构造过程。
 *
 * 适用场景：项目中存在大量种类、创建逻辑差异化的对象，
 *          需要集中统一管理实例生成，减少代码中零散的new语句。
 *
 * 本项目应用：
 *   - SkillFactory：技能工厂，统一创建21种技能
 *   - ItemFactory：道具工厂，统一创建7种道具
 *   - PokemonFactory：宝可梦工厂，统一创建7种宝可梦
 *   - EventFactory：事件工厂，统一创建10+种事件
 *
 * 优势：
 *   1. 创建逻辑集中管理，修改构造规则只需改动工厂
 *   2. 外部只需传入类型标识，无需手动new各类子类
 *   3. 配合策略模式使用：工厂生产策略子类实例，上下文直接调用
 *   4. 符合开闭原则：新增类型只需在工厂中添加case分支
 * ========================================================================
 */

#include <string>
#include <vector>
#include <map>
#include "entity/Skill.h"
#include "entity/item.h"
#include "entity/Pokemon.h"
#include "world/Event.h"

using namespace std;

// ==================== 技能类型枚举 ====================
namespace pokemon {
enum class SkillType {
    // 无属性辅助技能
    ENERGY_RECOVER,     // 能量回复
    DEFENSE_SHIELD,     // 防御罩
    POWER_BOOST,        // 力量增幅

    // 野生宝可梦物理技能
    SLAP,               // 拍打
    NEEDLE_LEAF,        // 针叶
    WATER_STRIKE,       // 水击
    FLYING_KICK,        // 飞踢
    BEAR_CLAW,          // 熊爪

    // 元素攻击技能
    METAL_CLAW,         // 金属爪（金）
    VINE_WHIP,          // 藤鞭（木）
    FLOOD,              // 天洪（水）
    FIRE_PUNCH,         // 火焰拳（火）
    MUD_BOMB,           // 泥巴炸弹（土）
    THUNDER_BALL,       // 电光球（电）

    // 暗影守卫暗系技能
    SHADOW_PUNCH,       // 暗影拳
    DARK_WAVE,          // 恶之波动
    NIGHT_SHADE,        // 黑夜魔影

    // 混沌龙混沌技能
    DRAGON_BREATH,      // 龙息
    DESTRUCTIVE_CLAW,   // 毁灭爪击
    CHAOS_WAVE,         // 混沌波动
    DRAGON_MIGHT        // 龙威
};

// ==================== 道具类型枚举 ====================
// 使用 FactoryItemType 避免与 item.h 中的 ItemType 冲突
enum class FactoryItemType {
    ENERGY_BOTTLE,      // 能量瓶
    LIFE_BOTTLE,        // 生命瓶
    ATTACK_BOTTLE,      // 攻击瓶
    DEFENSE_BOTTLE,     // 防御瓶
    SPEED_BOTTLE,       // 速度瓶
    EVOLUTION_PACK,     // 进化包
    TRAP_ROPE           // 捆仙索
};

// ==================== 宝可梦类型枚举 ====================
enum class PokemonType {
    PIKACHU,            // 皮卡丘（玩家初始）
    GOLD,               // 钢甲卫（金）
    WOOD,               // 翠叶灵（木）
    WATER,              // 涟漪贝（水）
    FIRE,               // 炎蹄兽（火）
    EARTH,              // 岩铠熊（土）
    SHADOW,             // 暗影守卫（小Boss）
    CHAOS               // 混沌龙（最终Boss）
};

// ==================== 事件类型枚举 ====================
enum class EventType {
    ITEM,               // 道具事件
    TALK,               // 对话事件
    TELEPORT,           // 传送事件
    ENCOUNTER,          // 普通遭遇事件
    BOSS,               // Boss事件

    // 必遇宝可梦事件
    ENCOUNTER_GOLD,     // 钢甲卫遭遇
    ENCOUNTER_WOOD,     // 翠叶灵遭遇
    ENCOUNTER_WATER,    // 涟漪贝遭遇
    ENCOUNTER_FIRE,     // 炎蹄兽遭遇
    ENCOUNTER_EARTH,    // 岩铠熊遭遇
    ENCOUNTER_SHADOW,   // 暗影守卫遭遇
    ENCOUNTER_CHAOS,    // 混沌龙遭遇

    // Buff事件
    BUFF_HEAL_FULL,     // 治愈温泉
    BUFF_DAMAGE_BOOST,  // 力量果实
    BUFF_SPEED_UP,      // 疾风羽毛
    BUFF_DEFENSE_UP,    // 铁壁护符
    BUFF_MAXHP_UP,      // 生命之种
    BUFF_HP_DOWN,       // 荆棘丛
    BUFF_ATK_DOWN,      // 毒雾沼泽
    BUFF_SPEED_DOWN,    // 催眠花粉
    BUFF_DEFENSE_DOWN,  // 岩石陷阱
    BUFF_MAXHP_DOWN,    // 诅咒娃娃

    // 道具捡起事件
    PICKUP_ENERGY_BOTTLE,      // 能量瓶
    PICKUP_LIFE_BOTTLE,        // 生命瓶
    PICKUP_ATTACK_BOTTLE,      // 攻击瓶
    PICKUP_DEFENSE_BOTTLE,     // 防御瓶
    PICKUP_SPEED_BOTTLE,       // 速度瓶
    PICKUP_EVOLUTION_PACK,     // 进化包
    PICKUP_TRAP_ROPE           // 捆仙索
};


// ==================== 技能工厂类 ====================
class SkillFactory {
public:
    /**
     * 根据技能类型创建技能实例
     * @param type 技能类型枚举
     * @return 技能对象指针（调用者负责释放）
     */
    static Skill* createSkill(SkillType type);

    /**
     * 根据技能名称创建技能实例（字符串重载，方便配置文件读取）
     * @param name 技能名称
     * @return 技能对象指针（调用者负责释放）
     */
    static Skill* createSkillByName(const string& name);

    /**
     * 获取所有可用技能名称列表
     */
    static vector<string> getAllSkillNames();
};


// ==================== 道具工厂类 ====================
class ItemFactory {
public:
    /**
     * 根据道具类型创建道具实例
     * @param type 道具类型枚举
     * @return 道具对象指针（调用者负责释放）
     */
    static Item* createItem(FactoryItemType type);

    /**
     * 根据道具名称创建道具实例
     * @param name 道具名称
     * @return 道具对象指针（调用者负责释放）
     */
    static Item* createItemByName(const string& name);

    /**
     * 获取所有可用道具名称列表
     */
    static vector<string> getAllItemNames();
};


// ==================== 宝可梦工厂类 ====================
class PokemonFactory {
public:
    /**
     * 根据宝可梦类型创建宝可梦实例
     * @param type 宝可梦类型枚举
     * @return 宝可梦对象指针（调用者负责释放）
     */
    static Pokemon* createPokemon(PokemonType type);

    /**
     * 根据宝可梦名称创建宝可梦实例
     * @param name 宝可梦名称
     * @return 宝可梦对象指针（调用者负责释放）
     */
    static Pokemon* createPokemonByName(const string& name);

    /**
     * 获取所有可用宝可梦名称列表
     */
    static vector<string> getAllPokemonNames();
};


// ==================== 事件工厂类 ====================
class EventFactory {
public:
    /**
     * 根据事件类型创建事件实例
     * @param type 事件类型枚举
     * @param x 事件坐标X
     * @param y 事件坐标Y
     * @return 事件对象指针（调用者负责释放）
     */
    static BaseEvent* createEvent(EventType type, int x, int y);

    /**
     * 根据事件名称创建事件实例
     * @param name 事件名称
     * @param x 事件坐标X
     * @param y 事件坐标Y
     * @return 事件对象指针（调用者负责释放）
     */
    static BaseEvent* createEventByName(const string& name, int x, int y);
};


}  // namespace pokemon

#endif // FACTORY_H
