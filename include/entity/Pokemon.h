#ifndef POKEMON_H
#define POKEMON_H

#include <string>
#include <set>
#include <vector>
#include "entity/Skill.h"
#include "entity/level.h"
#include "entity/Element.h"
#include "system/BuffEffect.h"

using namespace std;

namespace pokemon {
class Pokemon
{
private:
    string name;
    LevelSystem levelSys;
    int hp;
    int maxHp;
    int energy;
    int maxEnergy;
    int defense;
    int attack;
    int speed;
    string element;
    int elementId;
    
    int favorability;
    bool triggered;
    string likedGift;
    string giftReply;
    string giftReplyDesc;
    string personality;  // 性格描述
    
    int baseMaxEne;
    int baseHp;
    int baseAtk;
    int baseDef;
    int baseSpeed;
    
    int attackBuff;
    int defenseBuff;
    int speedBuff;
    int maxHpBuff;
    
    // === 比例Buff系统 ===
    int damageBoost;      // 增伤比例（百分比，如50表示+50%）
    int shieldReduction;   // 护盾减免比例（百分比，如70表示-70%）

    // Buff效果抽象类指针（多态管理）
    BuffEffect* damageBoostBuff;  // 增伤Buff效果
    BuffEffect* shieldBuff;       // 护盾Buff效果
    
    // === 属性瓶百分比加成（StatBottle）===
    double atkScale;        // 攻击百分比加成（1.0=无加成）
    double defScale;        // 防御百分比加成
    double spdScale;        // 速度百分比加成
    
    // === 技能封锁（捆仙索）===
    bool skillSealed;       // 是否被封锁，无法使用技能
    
    Skill* skills[4];
    static Skill* defaultSkills[4];
    
    Skill* energyRecoverSkill;  // 独立能量回复技能（不占技能栏）
    
    // 使用set实现已解锁技能集合，自动去重并有序存储
    set<string> unlockedSkills;
    
    // === 技能队列（所有学过的技能，包括被替换下来的）===
    vector<Skill*> skillQueue;  // 技能队列，存储所有获得的技能

public:
    void refreshAllAttributes();

    static void initDefaultSkills();
    Pokemon();
    Pokemon(string name, int initLv, int baseEne, int baseHp, int baseAtk, int baseDef, int baseSpeed, string element);
    virtual ~Pokemon();  // 虚析构函数，支持多态删除

    string getName() const;
    int getLevel() const;
    int getHp() const;
    int getMaxHp() const;
    int getEnergy() const;
    int getMaxEnergy() const;
    int getDefense() const;
    int getAttack() const;
    int getSpeed() const;
    string getElement() const;
    int getElementId() const;
    
    int getFavorability() const;
    bool isTriggered() const;
    string getLikedGift() const;
    string getGiftReply() const;
    string getGiftReplyDesc() const;
    void showExpBar(int barWidth = 20) const;
    
    int getEffectiveAttack() const;
    int getEffectiveDefense() const;
    int getEffectiveSpeed() const;
    int getEffectiveMaxHp() const;
    
    int getAttackBuff() const;
    int getDefenseBuff() const;
    int getSpeedBuff() const;
    int getMaxHpBuff() const;
    
    Skill* getSkill(int index) const;
    virtual string getPersonality() const;  // 虚函数，派生类重写

    void setName(string name);
    void setHp(int hp);
    void setMaxHp(int maxHp);
    void setEnergy(int energy);
    void setMaxEnergy(int maxEnergy);
    void setDefense(int defense);
    void setAttack(int attack);
    void setSpeed(int speed);
    void setElement(string element);
    void setElementId(int id);
    
    void setFavorability(int val);
    void addFavorability(int delta);
    void setTriggered(bool val);
    void setLikedGift(const string& gift);
    void setGiftReply(const string& reply, const string& desc);
    void setPersonality(const string& p);  // 设置性格描述

    void setSkill(int index, Skill* skill);
    
    void addAttackBuff(int value);
    void addDefenseBuff(int value);
    void addSpeedBuff(int value);
    void addMaxHpBuff(int value);
    
    void resetAllBuffs();

    // ==================== 比例Buff系统 ====================
    int getDamageBoost() const;
    int getDamageBoostLeft() const;
    int getShieldReduction() const;
    int getShieldLeft() const;
    
    void setDamageBoost(int value);
    void addDamageBoost(int value);
    void setShieldReduction(int value);
    
    void clearDamageBoost();
    void clearShield();
    void clearAllPercentageBuffs();  // 龙威效果：清除所有百分比buff
    
    void onRoundStart();  // 回合开始：减少buff回合、触发效果
    
    // ==================== 技能解锁系统 ====================
    void unlockSkill(const string& skillName);      // 解锁技能
    bool isSkillUnlocked(const string& skillName) const;  // 检查技能是否已解锁
    void displayUnlockedSkills() const;            // 显示已解锁技能
    
    // ==================== 技能队列系统 ====================
    void addSkillToQueue(Skill* skill);            // 添加技能到队列
    void removeSkillFromQueue(int index);          // 从队列移除技能
    void replaceSkillInSlot(int slotIndex, Skill* newSkill);  // 替换出场技能（兼容旧逻辑）
    bool swapSkill(int slotIndex, int queueIndex); // 用队列技能替换出场技能
    const vector<Skill*>& getSkillQueue() const;   // 获取技能队列
    void clearSkillQueue();                        // 清空技能队列（析构时调用）

    // ==================== 属性瓶百分比加成 ====================
    double getAtkScale() const;
    double getDefScale() const;
    double getSpdScale() const;
    void setAtkScale(double val);
    void setDefScale(double val);
    void setSpdScale(double val);
    void clearAllScales();
    
    // ==================== 技能封锁（捆仙索）====================
    bool isSealed() const;
    void setSealed(bool val);
    void unseal();
    
    // ==================== 基础属性修改（进化包）====================
    void setBaseHp(int val);
    void setBaseAtk(int val);
    void setBaseDef(int val);
    void setBaseSpeed(int val);
    void setBaseMaxEne(int val);
    int getBaseHp() const;
    int getBaseAtk() const;
    int getBaseDef() const;
    int getBaseSpeed() const;
    int getBaseMaxEne() const;

    // ==================== 技能释放 ====================
    bool useSkill(int idx);
    bool useEnergyRecover();

    // ==================== 伤害计算 ====================
    void takeDamageFrom(Pokemon* attacker, int skillIdx);

    void takeDamage(int damage);
    void heal(int amount);
    void useEnergy(int amount);
    void restoreEnergy(int amount);
    void addExp(int add);
    bool isDead() const;
    void displayInfo() const;
    void displaySkills() const;
    string getHpBar() const;
};

}  // namespace pokemon

#endif