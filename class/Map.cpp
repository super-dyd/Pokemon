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
    // 所有格子初始化绑定基类对象，自带当前坐标
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            eventGrid[i][j] = new BaseEvent(i, j);
        }
    }
}

Map::~Map()
{
    // 释放全部事件堆内存
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            delete eventGrid[i][j];
        }
    }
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

void Map::setEvent(int x, int y, BaseEvent* newEvt)
{
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        return;

    delete eventGrid[y][x];
    eventGrid[y][x] = newEvt;
}

void Map::triggerEvent(Player& player)
{
    int x = player.getX();
    int y = player.getY();
    
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        return;

    eventGrid[y][x]->Trigger(player);
}

BaseEvent* Map::getEvent(int x, int y) const
{
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        return nullptr;

    return eventGrid[y][x];
}
