#ifndef SKILL_H
#define SKILL_H

#include <string>
#include "Element.h"
using namespace std;

class Skill
{
protected:
    string skillName;
    int power;
    string element;
    int elemType;
    int costSp;
    int energyCost;

public:
    Skill(string name, int pow, string elem, int elemId, int spCost, int eCost);

    virtual int getDamage() const;
    int getPower() const;
    string getName() const;
    string getElement() const;
    int getElemType() const;
    int getCost() const;
    int getEnergyCost() const;

    void setEnergyCost(int c);
    void setElemType(int e);

    virtual ~Skill() = default;
};

#endif
