#ifndef F_ALL_H
#define F_ALL_H

#include "../class/Pokemon.h"

class Backpack;

bool oneRoundPlayer(Pokemon& atk, Pokemon& def);
bool oneRoundAI(Pokemon& atk, Pokemon& def);
void battle(Pokemon& player, Pokemon& ai, Backpack* backpack = nullptr);

#endif
