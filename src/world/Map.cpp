#include "world/Map.h"

namespace pokemon {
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
                    cout << "\033[32m■ \033[0m";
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

void Map::clearPlayerMark(int x, int y)
{
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
    {
        // 只有标记为1（玩家）的格子才清除，避免破坏事件点（标记为4）
        if (grid[y][x] == 1)
        {
            grid[y][x] = 0;  // 改成普通格子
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

void Map::triggerEvent(Player& player, int startIdx)
{
    int currentX = player.getX();
    int currentY = player.getY();
    int currentIdx = player.getIndex();
    
    if (currentX < 0 || currentX >= WIDTH || currentY < 0 || currentY >= HEIGHT)
        return;

    // 优先检查：本次步数路径内是否有未触发的必遇事件
    // 遍历范围：startIdx ~ currentIdx（不超出本次步数）
    // 默认 startIdx=-1 表示不限制，往前最多6步
    int searchStart = (startIdx >= 0) ? startIdx : (currentIdx - 6);
    if (searchStart < 0) searchStart = 0;
    
    for (int checkIdx = searchStart; checkIdx <= currentIdx; checkIdx++)
    {
        int checkX, checkY;
        if (!player.getPosAt(checkIdx, checkX, checkY)) continue;
        if (checkX < 0 || checkX >= WIDTH || checkY < 0 || checkY >= HEIGHT) continue;
        
        // 获取这个位置的事件
        BaseEvent* evt = eventGrid[checkY][checkX];
        
        // 如果是必遇事件，检查并触发
        MustEncounterEvt* mustEvt = dynamic_cast<MustEncounterEvt*>(evt);
        if (mustEvt)
        {
            // 检查玩家是否经过这个位置
            if (mustEvt->checkAndTrigger(player))
            {
                // 触发成功，回退玩家到该位置
                player.setIndex(checkIdx);
                return;  // 触发了必遇事件，结束
            }
        }
    }
    
    // 没有触发必遇事件，触发当前位置的普通事件
    BaseEvent* evt = eventGrid[currentY][currentX];
    evt->Trigger(player);
}

BaseEvent* Map::getEvent(int x, int y) const
{
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
        return nullptr;

    return eventGrid[y][x];
}

bool Map::isEventTriggered(int x, int y) const
{
    string key = to_string(x) + "," + to_string(y);
    return triggeredEvents.find(key) != triggeredEvents.end();
}

void Map::markEventTriggered(int x, int y)
{
    string key = to_string(x) + "," + to_string(y);
    triggeredEvents.insert(key);
}
}  // namespace pokemon
