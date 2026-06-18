#ifndef BACKPACK_H
#define BACKPACK_H

#include <vector>
#include "item.h"
using namespace std;

class Pokemon;

class Backpack
{
private:
    vector<Item*> items;

public:
    Backpack();
    ~Backpack();

    // === 增删 ===
    void addItem(Item* item);          // 添加道具（转移所有权给背包）
    Item* removeItem(int index);       // 移除并返回道具（调用方接管所有权，需自行delete）
    void clear();                      // 清空并释放所有道具

    // === 查询 ===
    int  getCount() const;
    bool isEmpty() const;
    Item* getItem(int index) const;    // 查看道具（不拿走所有权）

    // === 使用 ===
    bool useItem(int index, Pokemon* target, UseScene scene);
    // 返回true表示使用成功；不会自动移除道具，调用方根据需要调用 removeItem()

    // === 战斗相关 ===
    void resetAllBattleUses();         // 每场战斗结束后调用，重置所有道具的每战使用次数

    // === 展示 ===
    void display() const;              // 打印背包内容列表
};

#endif
