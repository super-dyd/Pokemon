#include "Map.h"

int Map::grid[HEIGHT][WIDTH] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {3,3,3,3,3,3,3,3,3,3,3,3,3,3,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,3,0},
    {0,3,3,3,3,3,3,3,3,3,3,3,0,3,0},
    {0,3,0,0,0,0,0,0,0,0,0,3,0,3,0},
    {0,3,0,3,3,3,3,3,3,3,0,3,0,3,0},
    {0,3,0,3,0,0,0,0,0,3,0,3,0,3,0},
    {0,3,0,3,0,3,3,3,0,3,0,3,0,3,0},
    {0,3,0,3,0,3,0,3,0,3,0,3,0,3,0},
    {0,3,0,3,0,3,0,0,0,3,0,3,0,3,0},
    {0,3,0,3,0,3,3,3,3,3,0,3,0,3,0},
    {0,3,0,3,0,0,0,0,0,0,0,3,0,3,0},
    {0,3,0,3,3,3,3,3,3,3,3,3,0,3,0},
    {0,3,0,0,0,0,0,0,0,0,0,0,0,3,0},
    {0,3,3,3,3,3,3,3,3,3,3,3,3,3,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
};

Map::Map()
{
}

void Map::print() const
{
    for (int y = 0; y < HEIGHT; ++y)
    {
        for (int x = 0; x < WIDTH; ++x)
        {
            switch (grid[y][x])
            {
                case 0:
                    cout << "■ ";
                    break;
                case 1:
                    cout << "○ ";
                    break;
                case 2:
                    cout << "! ";
                    break;
                case 3:
                    cout << "  ";
                    break;
                case 4:
                    cout << "+ ";
                    break;
                default:
                    cout << "? ";
            }
        }
        cout << endl;
    }
}

void Map::update(int x, int y, int value)
{
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
    {
        if (value >= 0 && value <= 4)
        {
            grid[y][x] = value;
        }
    }
}

const int* Map::get() const
{
    return reinterpret_cast<const int*>(grid);
}

int Map::getWidth()
{
    return WIDTH;
}

int Map::getHeight()
{
    return HEIGHT;
}
