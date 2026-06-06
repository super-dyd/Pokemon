#include "Pokemon.h"
#include <iostream>

Skill* Pokemon::defaultSkills[4];

void Pokemon::initDefaultSkills()
{
    defaultSkills[0] = new Skill("跳个舞", 0, "普通", 0);
    defaultSkills[1] = new Skill("讲个笑话", 0, "普通", 0);
    defaultSkills[2] = new Skill("微笑", 0, "普通", 0);
    defaultSkills[3] = new Skill("发呆", 0, "普通", 0);
}

Pokemon::Pokemon()
{
    name = "Unknown";
    level = 1;
    hp = 100;
    maxHp = 100;
    energy = 50;
    maxEnergy = 50;
    defense = 5;
    attack = 10;
    speed = 8;
    element = "Normal";
    
    attackBuff = 0;
    defenseBuff = 0;
    speedBuff = 0;
    maxHpBuff = 0;
    
    for (int i = 0; i < 4; i++)
    {
        skills[i] = defaultSkills[i];
    }
}

Pokemon::Pokemon(string name, int level, int hp, int maxHp, int energy, int maxEnergy,
                int defense, int attack, int speed, string element)
{
    this->name = name;
    this->level = level;
    this->hp = hp;
    this->maxHp = maxHp;
    this->energy = energy;
    this->maxEnergy = maxEnergy;
    this->defense = defense;
    this->attack = attack;
    this->speed = speed;
    this->element = element;
    
    this->attackBuff = 0;
    this->defenseBuff = 0;
    this->speedBuff = 0;
    this->maxHpBuff = 0;
    
    for (int i = 0; i < 4; i++)
    {
        skills[i] = defaultSkills[i];
    }
}

Pokemon::~Pokemon()
{
    for (int i = 0; i < 4; i++)
    {
        skills[i] = nullptr;
    }
}

string Pokemon::getName() const
{
    return name;
}

int Pokemon::getLevel() const
{
    return level;
}

int Pokemon::getHp() const
{
    return hp;
}

int Pokemon::getMaxHp() const
{
    return maxHp;
}

int Pokemon::getEnergy() const
{
    return energy;
}

int Pokemon::getMaxEnergy() const
{
    return maxEnergy;
}

int Pokemon::getDefense() const
{
    return defense;
}

int Pokemon::getAttack() const
{
    return attack;
}

int Pokemon::getSpeed() const
{
    return speed;
}

string Pokemon::getElement() const
{
    return element;
}

int Pokemon::getEffectiveAttack() const
{
    return attack + attackBuff;
}

int Pokemon::getEffectiveDefense() const
{
    return defense + defenseBuff;
}

int Pokemon::getEffectiveSpeed() const
{
    return speed + speedBuff;
}

int Pokemon::getEffectiveMaxHp() const
{
    return maxHp + maxHpBuff;
}

int Pokemon::getAttackBuff() const
{
    return attackBuff;
}

int Pokemon::getDefenseBuff() const
{
    return defenseBuff;
}

int Pokemon::getSpeedBuff() const
{
    return speedBuff;
}

int Pokemon::getMaxHpBuff() const
{
    return maxHpBuff;
}

void Pokemon::setName(string name)
{
    this->name = name;
}

void Pokemon::setLevel(int level)
{
    this->level = level;
}

void Pokemon::setHp(int hp)
{
    this->hp = hp;
}

void Pokemon::setMaxHp(int maxHp)
{
    this->maxHp = maxHp;
}

void Pokemon::setEnergy(int energy)
{
    this->energy = energy;
}

void Pokemon::setMaxEnergy(int maxEnergy)
{
    this->maxEnergy = maxEnergy;
}

void Pokemon::setDefense(int defense)
{
    this->defense = defense;
}

void Pokemon::setAttack(int attack)
{
    this->attack = attack;
}

void Pokemon::setSpeed(int speed)
{
    this->speed = speed;
}

void Pokemon::setElement(string element)
{
    this->element = element;
}

void Pokemon::addAttackBuff(int value)
{
    attackBuff += value;
}

void Pokemon::addDefenseBuff(int value)
{
    defenseBuff += value;
}

void Pokemon::addSpeedBuff(int value)
{
    speedBuff += value;
}

void Pokemon::addMaxHpBuff(int value)
{
    maxHpBuff += value;
}

void Pokemon::resetAllBuffs()
{
    attackBuff = 0;
    defenseBuff = 0;
    speedBuff = 0;
    maxHpBuff = 0;
}

void Pokemon::takeDamage(int damage)
{
    int actualDamage = damage - getEffectiveDefense();
    if (actualDamage < 0)
    {
        actualDamage = 0;
    }
    hp -= actualDamage;
    if (hp < 0)
    {
        hp = 0;
    }
}

void Pokemon::heal(int amount)
{
    hp += amount;
    if (hp > getEffectiveMaxHp())
    {
        hp = getEffectiveMaxHp();
    }
}

void Pokemon::useEnergy(int amount)
{
    energy -= amount;
    if (energy < 0)
    {
        energy = 0;
    }
}

void Pokemon::restoreEnergy(int amount)
{
    energy += amount;
    if (energy > maxEnergy)
    {
        energy = maxEnergy;
    }
}

void Pokemon::levelUp()
{
    level++;
    maxHp += 10;
    hp = maxHp;
    maxEnergy += 5;
    energy = maxEnergy;
    attack += 2;
    defense += 1;
    speed += 1;
}

bool Pokemon::isDead() const
{
    return hp <= 0;
}

void Pokemon::displayInfo() const
{
    cout << "===== " << name << " =====" << endl;
    cout << "等级: " << level << endl;
    cout << "属性: " << element << endl;
    cout << "生命值: " << hp << "/" << getEffectiveMaxHp() << endl;
    cout << "能量值: " << energy << "/" << maxEnergy << endl;
    cout << "攻击力: " << attack;
    if (attackBuff != 0)
        cout << " (" << (attackBuff > 0 ? "+" : "") << attackBuff << ")";
    cout << endl;
    cout << "防御力: " << defense;
    if (defenseBuff != 0)
        cout << " (" << (defenseBuff > 0 ? "+" : "") << defenseBuff << ")";
    cout << endl;
    cout << "速度: " << speed;
    if (speedBuff != 0)
        cout << " (" << (speedBuff > 0 ? "+" : "") << speedBuff << ")";
    cout << endl;
    cout << "技能:" << endl;
    for (int i = 0; i < 4; i++)
    {
        if (skills[i] != nullptr)
        {
            cout << "  [" << i << "] " << skills[i]->getName() 
                 << " - 威力: " << skills[i]->getDamage()
                 << " 属性: " << skills[i]->getElement()
                 << " 消耗: " << skills[i]->getCost() << " SP" << endl;
        }
        else
        {
            cout << "  [" << i << "] -" << endl;
        }
    }
}

Skill* Pokemon::getSkill(int index) const
{
    if (index >= 0 && index < 4)
    {
        return skills[index];
    }
    return nullptr;
}

void Pokemon::setSkill(int index, Skill* skill)
{
    if (index >= 0 && index < 4)
    {
        if (skill == nullptr)
        {
            skills[index] = defaultSkills[index];
        }
        else
        {
            skills[index] = skill;
        }
    }
}

void Pokemon::displaySkills() const
{
    cout << "技能列表:" << endl;
    for (int i = 0; i < 4; i += 2)
    {
        cout << " " << (i + 1) << ". ";
        if (skills[i] != nullptr)
            cout << skills[i]->getName();
        else
            cout << "-";
        
        cout << "     ";
        
        cout << (i + 2) << ". ";
        if (skills[i + 1] != nullptr)
            cout << skills[i + 1]->getName();
        else
            cout << "-";
        
        cout << endl;
    }
}

string Pokemon::getHpBar() const
{
    const int barLen = 20;
    int curHp = hp;
    int maxHpVal = getEffectiveMaxHp();
    
    if (maxHpVal <= 0)
        curHp = 0;
    
    float rate = (float)curHp / maxHpVal;
    int fill = rate * barLen;
    
    string bar = "[";
    for (int i = 0; i < fill; i++)
        bar += "█";
    for (int i = fill; i < barLen; i++)
        bar += " ";
    bar += "] " + to_string(curHp) + "/" + to_string(maxHpVal);
    
    return bar;
}