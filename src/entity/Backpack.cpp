#include "entity/Backpack.h"
#include "entity/Pokemon.h"
#include <iostream>
#include <algorithm>
#include <stdexcept>
using namespace std;

namespace pokemon {
Backpack::Backpack() {}

Backpack::~Backpack()
{
    clear();
}

// === 内部辅助 ===
void Backpack::removeSlot(const string& name)
{
    auto it = itemsMap.find(name);
    if (it != itemsMap.end())
    {
        delete it->second.item;
        itemsMap.erase(it);
        // 从顺序列表中移除
        auto orderIt = find(itemOrder.begin(), itemOrder.end(), name);
        if (orderIt != itemOrder.end())
            itemOrder.erase(orderIt);
    }
}

// === 增删 ===
void Backpack::addItem(Item* item)
{
    if (!item) return;

    string name = item->getName();
    auto it = itemsMap.find(name);
    if (it != itemsMap.end())
    {
        // 已存在，数量增加，释放传入的指针（所有权已统一）
        it->second.count++;
        delete item;
        cout << "[背包] " << name << " 数量 +1（当前 " << it->second.count << "）" << endl;
    }
    else
    {
        itemsMap[name] = {item, 1};
        itemOrder.push_back(name);
        cout << "[背包] 获得了 " << name << "！" << endl;
    }
}

void Backpack::removeItem(int index)
{
    if (index < 0 || index >= (int)itemOrder.size())
    {
        cout << "[背包] 索引无效！" << endl;
        return;
    }
    string name = itemOrder[index];
    cout << "[背包] 移除了 " << name << "（原数量 " << itemsMap[name].count << "）" << endl;
    removeSlot(name);
}

bool Backpack::removeOneItem(int index)
{
    if (index < 0 || index >= (int)itemOrder.size())
    {
        cout << "[背包] 索引无效！" << endl;
        return false;
    }
    string name = itemOrder[index];
    auto it = itemsMap.find(name);
    if (it == itemsMap.end()) return false;

    it->second.count--;
    cout << "[背包] " << name << " 数量 -1（剩余 " << it->second.count << "）" << endl;
    if (it->second.count <= 0)
    {
        removeSlot(name);
    }
    return true;
}

void Backpack::clear()
{
    for (auto& pair : itemsMap)
    {
        delete pair.second.item;
    }
    itemsMap.clear();
    itemOrder.clear();
}

// === 查询 ===
int Backpack::getCount() const
{
    return (int)itemOrder.size();
}

int Backpack::getTotalCount() const
{
    int total = 0;
    for (const auto& pair : itemsMap)
        total += pair.second.count;
    return total;
}

bool Backpack::isEmpty() const
{
    return itemsMap.empty();
}

Item* Backpack::getItem(int index) const
{
    // 异常处理：索引越界检查
    if (index < 0 || index >= (int)itemOrder.size()) {
        throw std::out_of_range("背包索引越界！索引：" + std::to_string(index)
            + "，有效范围：0-" + std::to_string(itemOrder.size() - 1));
    }
    return itemsMap.at(itemOrder[index]).item;
}

int Backpack::getItemCount(int index) const
{
    if (index < 0 || index >= (int)itemOrder.size())
        return 0;
    return itemsMap.at(itemOrder[index]).count;
}

// === 使用 ===
bool Backpack::useItem(int index, Pokemon* target, UseScene scene)
{
    // 异常处理：索引越界检查
    if (index < 0 || index >= (int)itemOrder.size()) {
        throw std::out_of_range("背包索引越界！索引：" + std::to_string(index)
            + "，有效范围：0-" + std::to_string(itemOrder.size() - 1));
    }
    Item* item = getItem(index);
    if (!item) return false;
    return item->use(target, scene);
}

// === 战斗相关 ===
void Backpack::resetAllBattleUses()
{
    for (auto& pair : itemsMap)
    {
        pair.second.item->resetBattleUses();
    }
}

// === 展示 ===
void Backpack::display() const
{
    if (itemOrder.empty())
    {
        cout << "[背包] 空空如也~" << endl;
        return;
    }

    cout << "========== 背包 ==========" << endl;
    for (size_t i = 0; i < itemOrder.size(); i++)
    {
        const string& name = itemOrder[i];
        const Slot& slot = itemsMap.at(name);
        string limitedTag = slot.item->isLimited() ? "[限制型]" : "";
        cout << " [" << i << "] " << name << " x" << slot.count << " " << limitedTag << endl;
        cout << "     " << slot.item->getDesc() << endl;
    }
    cout << "==========================" << endl;
}
}  // namespace pokemon
