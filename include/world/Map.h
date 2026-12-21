#ifndef MAP_H
#define MAP_H

#include <iostream>
#include <unordered_set>
#include "world/Event.h"
#include "world/Player.h"

namespace pokemon {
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
    
    // 使用unordered_set实现事件去重，避免重复触发
    unordered_set<string> triggeredEvents;

public:
    Map();
    ~Map();
    
    void print() const;
    void update(int x, int y, int value);
    void clearPlayerMark(int x, int y);
    const int* get() const;
    static int getWidth();
    static int getHeight();
    
    void setEvent(int x, int y, BaseEvent* newEvt);
    
    void triggerEvent(Player& player, int startIdx = -1);
    
    BaseEvent* getEvent(int x, int y) const;
    
    // 检查事件是否已触发
    bool isEventTriggered(int x, int y) const;
    // 标记事件已触发
    void markEventTriggered(int x, int y);
};

}  // namespace pokemon

#endif
