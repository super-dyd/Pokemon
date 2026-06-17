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
    // 清除玩家标记（如果该位置是1的话），避免破坏事件点
    void clearPlayerMark(int x, int y);
    const int* get() const;
    static int getWidth();
    static int getHeight();
    
    void setEvent(int x, int y, BaseEvent* newEvt);
    
    // 触发事件：根据事件类型调用对应逻辑
    // startIdx: 本次步数起点的idx（用于限定必遇事件检索范围）
    void triggerEvent(Player& player, int startIdx = -1);
    
    BaseEvent* getEvent(int x, int y) const;
};

#endif
