#ifndef MAP_H
#define MAP_H

#include <iostream>
#include "Event.h"
#include "Player.h"

class Player;

using namespace std;

class Map
{
private:
    static const int WIDTH = 15;
    static const int HEIGHT = 16;
    static int grid[HEIGHT][WIDTH];
    
    // 二维基类指针数组，实现事件多态
    BaseEvent* eventGrid[HEIGHT][WIDTH];

public:
    Map();
    ~Map();
    
    void print() const;
    void update(int x, int y, int value);
    const int* get() const;
    static int getWidth();
    static int getHeight();
    
    void setEvent(int x, int y, BaseEvent* newEvt);
    void triggerEvent(Player& player);
    BaseEvent* getEvent(int x, int y) const;
};

#endif
