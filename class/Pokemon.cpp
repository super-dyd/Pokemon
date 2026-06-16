#include "Pokemon.h"
#include <iostream>
#include "Element.h"

Skill* Pokemon::defaultSkills[4];

void Pokemon::initDefaultSkills()
{
    defaultSkills[0] = new Skill("跳个舞", 0, "普通", 0);
    defaultSkills[1] = new Skill("讲个笑话", 0, "普通", 0);
    defaultSkills[2] = new Skill("微笑", 0, "普通", 0);
    defaultSkills[3] = new Skill("发呆", 0, "普通", 0);
}

Pokemon::Pokemon()
    : levelSys(1)
{
    name = "Unknown";
    baseMaxEne = 50;
    baseHp = 100;
    baseAtk = 10;
    baseDef = 5;
    baseSpeed = 8;
    element = "Normal";
    elementId = GOLD;
    
    favor = 0;
    
    attackBuff = 0;
    defenseBuff = 0;
    speedBuff = 0;
    maxHpBuff = 0;
    
    refreshAllAttributes();
    hp = maxHp;
    energy = maxEnergy;
    
    for (int i = 0; i < 4; i++)
    {
        skills[i] = defaultSkills[i];
    }
}

Pokemon::Pokemon(string name, int initLv, int baseEne, int baseHpVal, int baseAtk, int baseDef, int baseSpeed, string element)
    : levelSys(initLv)
{
    this->name = name;
    this->baseMaxEne = baseEne;
    this->baseHp = baseHpVal;
    this->baseAtk = baseAtk;
    this->baseDef = baseDef;
    this->baseSpeed = baseSpeed;
    this->element = element;
    this->elementId = GOLD;
    
    favor = 0;
    
    attackBuff = 0;
    defenseBuff = 0;
    speedBuff = 0;
    maxHpBuff = 0;
    
    refreshAllAttributes();
    hp = maxHp;
    energy = maxEnergy;
    
    for (int i = 0; i < 4; i++)
    {
        skills[i] = defaultSkills[i];
    }
}

void Pokemon::refreshAllAttributes()
{
    int lv = levelSys.getLevel();
    int delta = lv - 1;
    
    maxEnergy = baseMaxEne + delta * 3;
    maxHp     = baseHp     + delta * 2;
    attack    = baseAtk    + delta * 1;
    defense   = baseDef    + delta * 1;
    speed     = baseSpeed  + delta * 1;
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
    return levelSys.getLevel();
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

int Pokemon::getElementId() const
{
    return elementId;
}

int Pokemon::getFavor() const
{
    return favor;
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

void Pokemon::setElementId(int id)
{
    this->elementId = id;
}

void Pokemon::setFavor(int val)
{
    this->favor = val;
}

void Pokemon::addFavor(int delta)
{
    this->favor += delta;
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

void Pokemon::addExp(int add)
{
    int oldLv = levelSys.getLevel();
    levelSys.addExp(add);
    if (levelSys.getLevel() > oldLv)
    {
        refreshAllAttributes();
        energy = maxEnergy;
        hp = maxHp;
    }
}

bool Pokemon::isDead() const
{
    return hp <= 0;
}

void Pokemon::displayInfo() const
{
    cout << "===== " << name << " =====" << endl;
    levelSys.showExpBar();
    cout << "属性: " << element << endl;
    cout << "好感度: " << favor << endl;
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