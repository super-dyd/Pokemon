#ifndef BACKPACK_H
#define BACKPACK_H

#include <vector>
#include <map>
#include <string>
#include "entity/item.h"
using namespace std;

namespace pokemon {
class Pokemon;

class Backpack
{
private:
    struct Slot {
        Item* item;
        int count;
    };
    map<string, Slot> itemsMap;      // 名称 -> (道具指针, 数量)
    vector<string> itemOrder;        // 添加顺序，用于索引

    // 内部辅助：删除指定名称的堆叠（释放道具）
    void removeSlot(const string& name);

public:
    Backpack();
    ~Backpack();

    // === 增删 ===
    void addItem(Item* item);           // 添加道具，若同名则数量+1并释放传入指针
    void removeItem(int index);         // 移除整个堆叠（无论数量）
    bool removeOneItem(int index);      // 减少1个数量，若归零则移除堆叠，返回是否成功
    void clear();

    // === 查询 ===
    int  getCount() const;              // 背包格数（不同道具种类）
    int  getTotalCount() const;         // 道具总数量
    bool isEmpty() const;
    Item* getItem(int index) const;     // 查看道具指针
    int  getItemCount(int index) const; // 查看某格数量

    // === 使用 ===
    bool useItem(int index, Pokemon* target, UseScene scene);  // 使用道具，不自动消耗

    // === 战斗相关 ===
    void resetAllBattleUses();

    // === 展示 ===
    void display() const;
};

}  // namespace pokemon

#endif