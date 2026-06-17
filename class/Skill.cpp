#include "Skill.h"

static int strToElemId(const string& elem)
{
    if (elem == "金")     return GOLD;
    if (elem == "木")     return WOOD;
    if (elem == "水")     return WATER;
    if (elem == "火")     return FIRE;
    if (elem == "土")     return EARTH;
    if (elem == "电")     return ELECTRIC;
    if (elem == "暗")     return DARK;
    if (elem == "混沌")   return CHAOS;
    if (elem == "普通")   return NORMAL;
    return NORMAL;
}

Skill::Skill(string name, int pow, string elem, int elemId, int spCost, int eCost)
    : skillName(name), power(pow), element(elem), elemType(elemId), costSp(spCost), energyCost(eCost),
      description(""), buffType(0), duration(0) {}

Skill::Skill(string name, int cost, string elem, int pow, const string& desc, int buff, int dur)
    : skillName(name), energyCost(cost), element(elem), power(pow), description(desc), buffType(buff), duration(dur),
      elemType(strToElemId(elem)), costSp(0) {}

int Skill::getDamage() const
{
    return power;
}

int Skill::getPower() const
{
    return power;
}

string Skill::getName() const
{
    return skillName;
}

string Skill::getElement() const
{
    return element;
}

int Skill::getElemType() const
{
    return elemType;
}

int Skill::getCost() const
{
    return costSp;
}

int Skill::getEnergyCost() const
{
    return energyCost;
}

string Skill::getDescription() const
{
    return description;
}

int Skill::getBuffType() const
{
    return buffType;
}

int Skill::getDuration() const
{
    return duration;
}

void Skill::setEnergyCost(int c)
{
    energyCost = c;
}

void Skill::setElemType(int e)
{
    elemType = e;
}

void Skill::setDescription(const string& desc)
{
    description = desc;
}

void Skill::setBuffType(int buff)
{
    buffType = buff;
}

void Skill::setDuration(int dur)
{
    duration = dur;
}
