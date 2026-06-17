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
    
    string description;
    int buffType;
    int duration;

public:
    Skill(string name, int pow, string elem, int elemId, int spCost, int eCost);
    Skill(string name, int cost, string elem, int pow, const string& desc, int buff = 0, int dur = 0);

    virtual int getDamage() const;
    int getPower() const;
    string getName() const;
    string getElement() const;
    int getElemType() const;
    int getCost() const;
    int getEnergyCost() const;
    
    string getDescription() const;
    int getBuffType() const;
    int getDuration() const;

    void setEnergyCost(int c);
    void setElemType(int e);
    void setDescription(const string& desc);
    void setBuffType(int buff);
    void setDuration(int dur);

    virtual ~Skill() = default;
};

#endif
