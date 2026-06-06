#ifndef SKILL_H
#define SKILL_H

#include <string>
using namespace std;

class Skill
{
protected:
    string skillName;
    int power;
    string element;
    int costSp;

public:
    Skill(string name, int pow, string elem, int spCost);

    virtual int getDamage() const;
    string getName() const;
    string getElement() const;
    int getCost() const;

    virtual ~Skill() = default;
};

#endif
