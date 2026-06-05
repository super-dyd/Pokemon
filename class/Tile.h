#ifndef TILE_H
#define TILE_H

#include <string>

using namespace std;

class Tile
{
public:
    enum Terrain { PATH };
    
private:
    Terrain type;
    
public:
    Tile();
    Tile(Terrain type);
    
    Terrain getType() const;
    void setType(Terrain type);
    
    bool isWalkable() const;
    char getSymbol() const;
};

#endif