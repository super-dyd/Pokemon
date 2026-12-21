#ifndef F_ALL_H
#define F_ALL_H

#include "entity/Pokemon.h"
#include "world/Player.h"
#include "entity/item.h"

namespace pokemon {
class Backpack;

bool oneRoundPlayer(Pokemon& atk, Pokemon& def);
bool oneRoundAI(Pokemon& atk, Pokemon& def);
bool battle(Pokemon& player, Pokemon& ai, Backpack* backpack = nullptr);
void gainExp(Pokemon& player, Pokemon& enemy);

void pause();
char gameMenu(Player& player, Backpack* backpack, Pokemon* pokemon);
void openBackpack(Backpack* backpack, Pokemon* target, UseScene scene);
void replaceSkill(Pokemon* pokemon, Skill* newSkill);
void adjustSkills(Pokemon* pokemon);  // 技能调整界面

}  // namespace pokemon

#endif
