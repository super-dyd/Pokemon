#include "Skill.h"

Skill::Skill(string name, int pow, string elem, int elemId, int spCost, int eCost)
    : skillName(name), power(pow), element(elem), elemType(elemId), costSp(spCost), energyCost(eCost) {}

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

void Skill::setEnergyCost(int c)
{
    energyCost = c;
}

void Skill::setElemType(int e)
{
    elemType = e;
}
