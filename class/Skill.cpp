#include "Skill.h"

Skill::Skill(string name, int pow, string elem, int spCost)
    : skillName(name), power(pow), element(elem), costSp(spCost) {}

int Skill::getDamage() const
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

int Skill::getCost() const
{
    return costSp;
}
