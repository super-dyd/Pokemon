#ifndef MONSTER_DERIVED_H
#define MONSTER_DERIVED_H

#include "Pokemon.h"

// 野生宝可梦派生类（5种基础属性）
class Monster_Gold : public Pokemon {
public:
    Monster_Gold();
};

class Monster_Wood : public Pokemon {
public:
    Monster_Wood();
};

class Monster_Water : public Pokemon {
public:
    Monster_Water();
};

class Monster_Fire : public Pokemon {
public:
    Monster_Fire();
};

class Monster_Earth : public Pokemon {
public:
    Monster_Earth();
};

// 小Boss：暗影守卫（暗属性）
class Monster_Shadow : public Pokemon {
public:
    Monster_Shadow();
};

// 最终Boss：混沌龙（混沌属性）
class Monster_Chaos : public Pokemon {
public:
    Monster_Chaos();
};

#endif // MONSTER_DERIVED_H
