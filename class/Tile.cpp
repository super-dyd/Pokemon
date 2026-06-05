#include "Tile.h"

Tile::Tile() : type(PATH) {}

Tile::Tile(Terrain type) : type(type) {}

Tile::Terrain Tile::getType() const
{
    return type;
}

void Tile::setType(Terrain type)
{
    this->type = type;
}

bool Tile::isWalkable() const
{
    return true;
}

char Tile::getSymbol() const
{
    switch (type) {
        case PATH:
            return '#';
        default:
            return '#';
    }
}