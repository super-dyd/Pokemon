#ifndef POKEMON_H
#define POKEMON_H

#include <string>

using namespace std;

class Pokemon
{
private:
    string name;
    int level;
    int hp;
    int maxHp;
    int energy;
    int maxEnergy;
    int defense;
    int attack;
    int speed;
    string element;
    
    int attackBuff;
    int defenseBuff;
    int speedBuff;
    int maxHpBuff;

public:
    Pokemon();
    Pokemon(string name, int level, int hp, int maxHp, int energy, int maxEnergy,
            int defense, int attack, int speed, string element);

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
    
    int getEffectiveAttack() const;
    int getEffectiveDefense() const;
    int getEffectiveSpeed() const;
    int getEffectiveMaxHp() const;
    
    int getAttackBuff() const;
    int getDefenseBuff() const;
    int getSpeedBuff() const;
    int getMaxHpBuff() const;

    void setName(string name);
    void setLevel(int level);
    void setHp(int hp);
    void setMaxHp(int maxHp);
    void setEnergy(int energy);
    void setMaxEnergy(int maxEnergy);
    void setDefense(int defense);
    void setAttack(int attack);
    void setSpeed(int speed);
    void setElement(string element);
    
    void addAttackBuff(int value);
    void addDefenseBuff(int value);
    void addSpeedBuff(int value);
    void addMaxHpBuff(int value);
    
    void resetAllBuffs();

    void takeDamage(int damage);
    void heal(int amount);
    void useEnergy(int amount);
    void restoreEnergy(int amount);
    void levelUp();
    void displayInfo() const;
};

#endif