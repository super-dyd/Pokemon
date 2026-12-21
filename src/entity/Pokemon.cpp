#include "entity/Pokemon.h"
#include <iostream>
#include <cmath>
#include <stdexcept>
#include "entity/Element.h"

namespace pokemon {
Skill* Pokemon::defaultSkills[4];

void Pokemon::initDefaultSkills()
{
    defaultSkills[0] = new DefaultSkill("跳个舞", 0, "普通", NORMAL, 0, 0);
    defaultSkills[1] = new DefaultSkill("讲个笑话", 0, "普通", NORMAL, 0, 0);
    defaultSkills[2] = new DefaultSkill("微笑", 0, "普通", NORMAL, 0, 0);
    defaultSkills[3] = new DefaultSkill("发呆", 0, "普通", NORMAL, 0, 0);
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
    personality = "性格内敛，沉默寡言。";
    
    attackBuff = 0;
    defenseBuff = 0;
    speedBuff = 0;
    maxHpBuff = 0;
    
    damageBoost = 0;
    shieldReduction = 0;
    damageBoostBuff = nullptr;
    shieldBuff = nullptr;

    atkScale = 1.0;
    defScale = 1.0;
    spdScale = 1.0;

    skillSealed = false;

    refreshAllAttributes();
    hp = maxHp;
    energy = maxEnergy;
    
    for (int i = 0; i < 4; i++)
    {
        skills[i] = defaultSkills[i];
    }
    
    energyRecoverSkill = new DefaultSkill("能量回复", 0, "-", 0, "回复5点能量", 4, 1);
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
    this->personality = "性格内敛，沉默寡言。";
    
    attackBuff = 0;
    defenseBuff = 0;
    speedBuff = 0;
    maxHpBuff = 0;
    
    damageBoost = 0;
    shieldReduction = 0;
    damageBoostBuff = nullptr;
    shieldBuff = nullptr;

    atkScale = 1.0;
    defScale = 1.0;
    spdScale = 1.0;

    skillSealed = false;

    refreshAllAttributes();
    hp = maxHp;
    energy = maxEnergy;
    
    for (int i = 0; i < 4; i++)
    {
        skills[i] = defaultSkills[i];
    }
    
    energyRecoverSkill = new DefaultSkill("能量回复", 0, "-", 0, "回复5点能量", 4, 1);
}

void Pokemon::refreshAllAttributes()
{
    int lv = levelSys.getLevel();
    int delta = lv - 1;
    
    // 计算新的属性值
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
    delete damageBoostBuff;
    delete shieldBuff;
    clearSkillQueue();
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

string Pokemon::getPersonality() const
{
    return personality;
}

void Pokemon::setPersonality(const string& p)
{
    personality = p;
}

void Pokemon::showExpBar(int barWidth) const
{
    levelSys.showExpBar(barWidth);
}

int Pokemon::getEffectiveAttack() const
{
    return static_cast<int>((attack + attackBuff) * atkScale);
}

int Pokemon::getEffectiveDefense() const
{
    return static_cast<int>((defense + defenseBuff) * defScale);
}

int Pokemon::getEffectiveSpeed() const
{
    return static_cast<int>((speed + speedBuff) * spdScale);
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
    damageBoost = 0;
    shieldReduction = 0;
    delete damageBoostBuff;
    damageBoostBuff = nullptr;
    delete shieldBuff;
    shieldBuff = nullptr;
}

// ==================== 比例Buff系统实现 ====================

int Pokemon::getDamageBoost() const
{
    return damageBoost;
}

int Pokemon::getDamageBoostLeft() const
{
    return (damageBoostBuff != nullptr) ? 1 : 0;  // BuffEffect管理回合，简化返回
}

int Pokemon::getShieldReduction() const
{
    return shieldReduction;
}

int Pokemon::getShieldLeft() const
{
    return (shieldBuff != nullptr) ? 1 : 0;  // BuffEffect管理回合，简化返回
}

void Pokemon::setDamageBoost(int value)
{
    damageBoost = value;
}

void Pokemon::addDamageBoost(int value)
{
    damageBoost += value;
    if (damageBoost < 0) damageBoost = 0;
    if (damageBoost > 200) damageBoost = 200;  // 增伤上限200%
}

void Pokemon::setShieldReduction(int value)
{
    shieldReduction = value;
    if (shieldReduction > 100) shieldReduction = 100;  // 减免上限100%
}

void Pokemon::clearDamageBoost()
{
    damageBoost = 0;
    delete damageBoostBuff;
    damageBoostBuff = nullptr;
}

void Pokemon::clearShield()
{
    shieldReduction = 0;
    delete shieldBuff;
    shieldBuff = nullptr;
}

// 龙威效果：清除所有百分比buff（增伤、护盾）
void Pokemon::clearAllPercentageBuffs()
{
    clearDamageBoost();
    clearShield();
    cout << " " << name << " 的增益效果被清除了！" << endl;
}

// ==================== 属性瓶百分比加成 ====================

double Pokemon::getAtkScale() const { return atkScale; }
double Pokemon::getDefScale() const { return defScale; }
double Pokemon::getSpdScale() const { return spdScale; }

void Pokemon::setAtkScale(double val)
{
    atkScale = val;
    if (atkScale < 0) atkScale = 0;
}
void Pokemon::setDefScale(double val)
{
    defScale = val;
    if (defScale < 0) defScale = 0;
}
void Pokemon::setSpdScale(double val)
{
    spdScale = val;
    if (spdScale < 0) spdScale = 0;
}

void Pokemon::clearAllScales()
{
    atkScale = 1.0;
    defScale = 1.0;
    spdScale = 1.0;
}

// ==================== 技能封锁（捆仙索）====================

bool Pokemon::isSealed() const { return skillSealed; }

void Pokemon::setSealed(bool val)
{
    skillSealed = val;
    if (skillSealed)
    {
        cout << " " << name << " 被封锁了！下回合无法使用技能！" << endl;
    }
}

void Pokemon::unseal()
{
    if (skillSealed)
    {
        skillSealed = false;
        cout << " " << name << " 的封锁解除了。" << endl;
    }
}

// ==================== 基础属性修改（进化包）====================

void Pokemon::setBaseHp(int val) { 
    int oldMaxHp = maxHp;
    baseHp = val; 
    refreshAllAttributes();
    // 如果之前是满血状态，保持满血
    if (hp == oldMaxHp) hp = maxHp;
    else if (hp > maxHp) hp = maxHp;  // 防止超界
}
void Pokemon::setBaseAtk(int val) { baseAtk = val; refreshAllAttributes(); }
void Pokemon::setBaseDef(int val) { baseDef = val; refreshAllAttributes(); }
void Pokemon::setBaseSpeed(int val) { baseSpeed = val; refreshAllAttributes(); }
void Pokemon::setBaseMaxEne(int val) { 
    int oldMaxEne = maxEnergy;
    baseMaxEne = val; 
    refreshAllAttributes();
    // 如果之前是满能量状态，保持满能量
    if (energy == oldMaxEne) energy = maxEnergy;
    else if (energy > maxEnergy) energy = maxEnergy;
}

int Pokemon::getBaseHp() const { return baseHp; }
int Pokemon::getBaseAtk() const { return baseAtk; }
int Pokemon::getBaseDef() const { return baseDef; }
int Pokemon::getBaseSpeed() const { return baseSpeed; }
int Pokemon::getBaseMaxEne() const { return baseMaxEne; }

// 回合开始：减少buff回合、触发效果
// 力量增幅：使用后持续2回合（当前+下回合），2次onRoundStart后清除
// 防御罩：使用后持续1回合（仅当前回合），1次onRoundStart后清除
void Pokemon::onRoundStart()
{
    // 使用BuffEffect多态管理：增伤buff回合减少
    if (damageBoostBuff != nullptr)
    {
        damageBoostBuff->onRoundStart(this);
        if (damageBoostBuff->isExpired())
        {
            damageBoostBuff->clear(this);
            delete damageBoostBuff;
            damageBoostBuff = nullptr;
        }
    }

    // 使用BuffEffect多态管理：护盾buff回合减少
    if (shieldBuff != nullptr)
    {
        shieldBuff->onRoundStart(this);
        if (shieldBuff->isExpired())
        {
            shieldBuff->clear(this);
            delete shieldBuff;
            shieldBuff = nullptr;
        }
    }
}

// ===================== 技能解锁系统 =====================
void Pokemon::unlockSkill(const string& skillName)
{
    unlockedSkills.insert(skillName);
    cout << " " << name << " 解锁了新技能：" << skillName << "！" << endl;
}

bool Pokemon::isSkillUnlocked(const string& skillName) const
{
    return unlockedSkills.find(skillName) != unlockedSkills.end();
}

void Pokemon::displayUnlockedSkills() const
{
    cout << "\n===== 已解锁技能 =====" << endl;
    if (unlockedSkills.empty())
    {
        cout << " 暂无已解锁技能" << endl;
    }
    else
    {
        int i = 1;
        for (const string& skill : unlockedSkills)
        {
            cout << " " << i++ << ". " << skill << endl;
        }
    }
    cout << "=====================\n" << endl;
}

// ===================== 技能队列系统 =====================
void Pokemon::addSkillToQueue(Skill* skill)
{
    if (skill)
    {
        skillQueue.push_back(skill);
    }
}

void Pokemon::removeSkillFromQueue(int index)
{
    if (index >= 0 && index < (int)skillQueue.size())
    {
        skillQueue.erase(skillQueue.begin() + index);
    }
}

void Pokemon::replaceSkillInSlot(int slotIndex, Skill* newSkill)
{
    if (slotIndex < 0 || slotIndex >= 4 || !newSkill)
        return;
    
    Skill* oldSkill = skills[slotIndex];
    if (oldSkill && oldSkill != newSkill)
    {
        addSkillToQueue(oldSkill);
    }
    
    skills[slotIndex] = newSkill;
    unlockSkill(newSkill->getName());
}

bool Pokemon::swapSkill(int slotIndex, int queueIndex)
{
    if (slotIndex < 0 || slotIndex >= 4)
        return false;
    if (queueIndex < 0 || queueIndex >= (int)skillQueue.size())
        return false;
    
    Skill* queueSkill = skillQueue[queueIndex];
    
    Skill* oldSkill = skills[slotIndex];
    if (oldSkill && oldSkill != queueSkill)
    {
        skillQueue[queueIndex] = oldSkill;
    }
    else
    {
        removeSkillFromQueue(queueIndex);
    }
    
    skills[slotIndex] = queueSkill;
    return true;
}

const vector<Skill*>& Pokemon::getSkillQueue() const
{
    return skillQueue;
}

void Pokemon::clearSkillQueue()
{
    for (Skill* skill : skillQueue)
    {
        delete skill;
    }
    skillQueue.clear();
}

// ===================== 技能释放（能量消耗+Buff效果）====================
bool Pokemon::useSkill(int idx)
{
    // 技能封锁检查（捆仙索效果）
    if (skillSealed)
    {
        cout << " " << name << " 被封锁了！无法使用技能！" << endl;
        unseal();  // 封锁仅持续一回合，使用后解除
        return false;
    }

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

    // 处理Buff效果（根据buffType）
    int buffType = sk->getBuffType();
    int buffDuration = sk->getDuration();
    
    switch (buffType)
    {
        case 1:  // 增伤buff（如力量增幅：持续2回合，包含当前回合和下回合）
            addDamageBoost(50);
            delete damageBoostBuff;
            damageBoostBuff = new DamageBoostBuff(50, buffDuration);
            cout << " → 获得增伤效果！伤害+" << 50 << "%，持续" << buffDuration << "回合" << endl;
            break;

        case 3:  // 护盾buff（如防御罩：仅当前回合有效）
            setShieldReduction(70);
            delete shieldBuff;
            shieldBuff = new ShieldBuff(70, buffDuration);
            cout << " → 获得护盾效果！伤害减免" << 70 << "%，持续" << buffDuration << "回合" << endl;
            break;
            
        case 4:  // 能量回复（如能量回复：回复5能量）
            restoreEnergy(5);
            cout << " → 恢复了5点能量！（当前能量: " << energy << "/" << maxEnergy << "）" << endl;
            break;
            
        default:
            // 无特殊buff效果
            break;
    }

    return true;
}

bool Pokemon::useEnergyRecover()
{
    if (!energyRecoverSkill) return false;
    
    cout << " " << name << " 发动了【" << energyRecoverSkill->getName() << "】！消耗1回合" << endl;
    
    int recoverAmount = 5;
    restoreEnergy(recoverAmount);
    cout << " → 恢复了" << recoverAmount << "点能量！（当前能量: " << energy << "/" << maxEnergy << "）" << endl;
    
    return true;
}

// ===================== 伤害计算（新公式，含比例Buff）====================
void Pokemon::takeDamageFrom(Pokemon* attacker, int skillIdx)
{
    if (!attacker) return;

    // 异常处理：技能索引合法性检查
    Skill* sk = nullptr;
    try {
        sk = attacker->getSkill(skillIdx);
    } catch (const std::out_of_range& e) {
        cout << "错误：" << e.what() << endl;
        return;
    }
    if (!sk) return;

    int Lv = attacker->getLevel();
    int power = sk->getPower();
    int atk = attacker->getAttack();
    int def = this->defense;
    int atkElem = sk->getElemType();
    int defElem = this->elementId;

    // 异常处理：防御值为0时抛出运行时错误（避免除零）
    if (def <= 0) {
        throw std::runtime_error("防御值异常：" + this->name +
            " 防御=" + std::to_string(def) + "，防御值必须大于0");
    }

    // 基础伤害 = floor(((2*Lv/5+2)*威力*攻击/防御/50)+2)
    double baseDmg = ((2.0 * Lv / 5.0 + 2.0) * power * atk * 1.0 / def / 50.0) + 2.0;
    int base = static_cast<int>(floor(baseDmg));

    // 五行克制倍率
    double rate = getEleRate(atkElem, defElem);

    // 攻击者增伤比例（百分比转小数）
    int atkBoost = attacker->getDamageBoost();
    double boostMultiplier = 1.0 + atkBoost / 100.0;

    // 防御者护盾减免比例（百分比转小数）
    int defShield = this->getShieldReduction();
    double shieldMultiplier = 1.0 - defShield / 100.0;

    // 最终伤害 = floor(基础伤害 * 克制倍率 * 增伤 * 护盾减免)，保底1点
    double finalDmgDouble = base * rate * boostMultiplier * shieldMultiplier;
    int finalDmg = static_cast<int>(floor(finalDmgDouble));
    if (finalDmg < 1) finalDmg = 1;

    // 扣血（触发HP保底，不低于0）
    this->hp -= finalDmg;
    if (this->hp < 0) this->hp = 0;

    cout << " === 伤害计算 ===" << endl;
    cout << " 基础伤害 = " << base
         << " 克制倍率 = " << rate
         << " (" << elemToStr(atkElem) << " vs " << elemToStr(defElem) << ")" << endl;
    
    if (atkBoost > 0)
        cout << " 攻击方增伤: +" << atkBoost << "%";
    if (defShield > 0)
        cout << " 防御方护盾: -" << defShield << "%";
    if (atkBoost > 0 || defShield > 0)
        cout << endl;
    
    cout << " 最终伤害 = " << finalDmg << endl;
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
    int oldMaxHp = maxHp;
    int oldMaxEnergy = maxEnergy;
    
    levelSys.addExp(add);
    
    if (levelSys.getLevel() > oldLv)
    {
        refreshAllAttributes();
        // 升级时，当前HP和能量只增加最大值的增量，不回满
        int hpIncrease = maxHp - oldMaxHp;
        int energyIncrease = maxEnergy - oldMaxEnergy;
        hp += hpIncrease;
        energy += energyIncrease;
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
    cout << "性格: " << personality << endl;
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
    // 异常处理：索引越界检查
    if (index < 0 || index >= 4) {
        throw std::out_of_range("技能索引越界！索引：" + std::to_string(index) + "，有效范围：0-3");
    }
    return skills[index];
}

void Pokemon::setSkill(int index, Skill* skill)
{
    // 异常处理：索引越界检查
    if (index < 0 || index >= 4) {
        throw std::out_of_range("技能索引越界！索引：" + std::to_string(index) + "，有效范围：0-3");
    }
    if (skill == nullptr)
    {
        skills[index] = defaultSkills[index];
    }
    else
    {
        skills[index] = skill;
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
    
    cout << " 5. " << energyRecoverSkill->getName() << " (独立技能，消耗1回合，回复5能量)" << endl;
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
}  // namespace pokemon
