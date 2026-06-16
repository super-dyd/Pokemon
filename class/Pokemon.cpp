#include "Pokemon.h"
#include <iostream>
#include <cmath>
#include "Element.h"

Skill* Pokemon::defaultSkills[4];

void Pokemon::initDefaultSkills()
{
    defaultSkills[0] = new Skill("跳个舞", 0, "普通", NORMAL, 0, 0);
    defaultSkills[1] = new Skill("讲个笑话", 0, "普通", NORMAL, 0, 0);
    defaultSkills[2] = new Skill("微笑", 0, "普通", NORMAL, 0, 0);
    defaultSkills[3] = new Skill("发呆", 0, "普通", NORMAL, 0, 0);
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
    elementId = NORMAL;
    
    favorability = 0;
    triggered = false;
    likedGift = "";
    giftReply = "";
    giftReplyDesc = "";
    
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
    this->elementId = NORMAL;
    
    this->favorability = 0;
    this->triggered = false;
    this->likedGift = "";
    this->giftReply = "";
    this->giftReplyDesc = "";
    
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

int Pokemon::getFavorability() const
{
    return favorability;
}

bool Pokemon::isTriggered() const
{
    return triggered;
}

string Pokemon::getLikedGift() const
{
    return likedGift;
}

string Pokemon::getGiftReply() const
{
    return giftReply;
}

string Pokemon::getGiftReplyDesc() const
{
    return giftReplyDesc;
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

void Pokemon::setFavorability(int val)
{
    favorability = val;
    if (favorability < 0) favorability = 0;
    if (favorability > 10) favorability = 10;
}

void Pokemon::addFavorability(int delta)
{
    favorability += delta;
    if (favorability < 0) favorability = 0;
    if (favorability > 10) favorability = 10;
}

void Pokemon::setTriggered(bool val)
{
    triggered = val;
}

void Pokemon::setLikedGift(const string& gift)
{
    likedGift = gift;
}

void Pokemon::setGiftReply(const string& reply, const string& desc)
{
    giftReply = reply;
    giftReplyDesc = desc;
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

// ===================== 技能释放（能量消耗）====================
bool Pokemon::useSkill(int idx)
{
    Skill* sk = getSkill(idx);
    if (!sk)
    {
        cout << " [警告] 第" << idx << "格没有技能！" << endl;
        return false;
    }

    // 能量不足检测
    if (energy < sk->getEnergyCost())
    {
        cout << " [警告] 能量不足！需要 " << sk->getEnergyCost()
             << " 点，当前 " << energy << " 点。" << endl;
        return false;
    }

    // 扣能量
    energy -= sk->getEnergyCost();
    cout << " " << name << " 发动了【" << sk->getName() << "】！消耗 "
         << sk->getEnergyCost() << " 点能量，剩余 " << energy << " 点。" << endl;
    return true;
}

// ===================== 伤害计算（新公式）====================
void Pokemon::takeDamageFrom(Pokemon* attacker, int skillIdx)
{
    if (!attacker) return;
    Skill* sk = attacker->getSkill(skillIdx);
    if (!sk) return;

    int Lv = attacker->getLevel();
    int power = sk->getPower();
    int atk = attacker->getAttack();
    int def = this->defense;
    int atkElem = sk->getElemType();
    int defElem = this->elementId;

    // 基础伤害 = floor(((2*Lv/5+2)*威力*攻击/防御/50)+2)
    double baseDmg = ((2.0 * Lv / 5.0 + 2.0) * power * atk * 1.0 / def / 50.0) + 2.0;
    int base = static_cast<int>(floor(baseDmg));

    // 五行克制倍率
    double rate = getEleRate(atkElem, defElem);

    // 最终伤害 = floor(基础伤害 * 克制倍率)，保底1点
    int finalDmg = static_cast<int>(floor(base * rate));
    if (finalDmg < 1) finalDmg = 1;

    // 扣血（触发HP保底，不低于0）
    this->hp -= finalDmg;
    if (this->hp < 0) this->hp = 0;

    cout << " === 伤害计算 ===" << endl;
    cout << " 基础伤害 = " << base
         << " 五行倍率 = " << rate
         << " (" << elemToStr(atkElem) << " vs " << elemToStr(defElem) << ")"
         << " 最终伤害 = " << finalDmg << endl;
    cout << " " << this->name << " 受到 " << finalDmg << " 点伤害！"
         << "（剩余HP: " << this->hp << "/" << this->maxHp << "）" << endl;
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
    cout << "好感度: " << favorability << endl;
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
                 << " 能量消耗: " << skills[i]->getEnergyCost() << endl;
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