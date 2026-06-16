#ifndef POKEMON_H
#define POKEMON_H

#include <string>
#include "Skill.h"
#include "level.h"
#include "Element.h"

using namespace std;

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
    
    int baseMaxEne;
    int baseHp;
    int baseAtk;
    int baseDef;
    int baseSpeed;
    
    int attackBuff;
    int defenseBuff;
    int speedBuff;
    int maxHpBuff;
    
    Skill* skills[4];
    static Skill* defaultSkills[4];

    void refreshAllAttributes();

public:
    static void initDefaultSkills();
    Pokemon();
    Pokemon(string name, int initLv, int baseEne, int baseHp, int baseAtk, int baseDef, int baseSpeed, string element);
    ~Pokemon();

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
    
    int getEffectiveAttack() const;
    int getEffectiveDefense() const;
    int getEffectiveSpeed() const;
    int getEffectiveMaxHp() const;
    
    int getAttackBuff() const;
    int getDefenseBuff() const;
    int getSpeedBuff() const;
    int getMaxHpBuff() const;
    
    Skill* getSkill(int index) const;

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
    
    void setSkill(int index, Skill* skill);
    
    void addAttackBuff(int value);
    void addDefenseBuff(int value);
    void addSpeedBuff(int value);
    void addMaxHpBuff(int value);
    
    void resetAllBuffs();

    // ==================== 技能释放 ====================
    bool useSkill(int idx);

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

#endif