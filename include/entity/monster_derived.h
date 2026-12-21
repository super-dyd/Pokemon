#ifndef MONSTER_DERIVED_H
#define MONSTER_DERIVED_H

#include "entity/Pokemon.h"

// 野生宝可梦派生类（5种基础属性）
namespace pokemon {
class Monster_Gold : public Pokemon {
public:
    Monster_Gold();
    string getPersonality() const override;  // 重写性格
};

class Monster_Wood : public Pokemon {
public:
    Monster_Wood();
    string getPersonality() const override;
};

class Monster_Water : public Pokemon {
public:
    Monster_Water();
    string getPersonality() const override;
};

class Monster_Fire : public Pokemon {
public:
    Monster_Fire();
    string getPersonality() const override;
};

class Monster_Earth : public Pokemon {
public:
    Monster_Earth();
    string getPersonality() const override;
};

// 小Boss：暗影守卫（暗属性）
class Monster_Shadow : public Pokemon {
public:
    Monster_Shadow();
    string getPersonality() const override;
};

// 最终Boss：混沌龙（混沌属性）
class Monster_Chaos : public Pokemon {
public:
    Monster_Chaos();
    string getPersonality() const override;
};

}  // namespace pokemon

#endif // MONSTER_DERIVED_H
