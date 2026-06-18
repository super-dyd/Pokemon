#include "Backpack.h"
#include "Pokemon.h"
#include <iostream>
using namespace std;

Backpack::Backpack() {}

Backpack::~Backpack()
{
    clear();
}

void Backpack::addItem(Item* item)
{
    if (item)
    {
        items.push_back(item);
        cout << "[背包] 获得了 " << item->getName() << "！" << endl;
    }
}

Item* Backpack::removeItem(int index)
{
    if (index < 0 || index >= (int)items.size())
    {
        cout << "[背包] 索引无效！" << endl;
        return nullptr;
    }
    Item* item = items[index];
    items.erase(items.begin() + index);
    cout << "[背包] 移除了 " << item->getName() << endl;
    return item;
}

void Backpack::clear()
{
    for (size_t i = 0; i < items.size(); i++)
    {
        delete items[i];
    }
    items.clear();
}

int Backpack::getCount() const
{
    return (int)items.size();
}

bool Backpack::isEmpty() const
{
    return items.empty();
}

Item* Backpack::getItem(int index) const
{
    if (index < 0 || index >= (int)items.size())
    {
        return nullptr;
    }
    return items[index];
}

bool Backpack::useItem(int index, Pokemon* target, UseScene scene)
{
    if (index < 0 || index >= (int)items.size())
    {
        cout << "[背包] 索引无效！" << endl;
        return false;
    }

    Item* item = items[index];
    return item->use(target, scene);
}

void Backpack::resetAllBattleUses()
{
    for (size_t i = 0; i < items.size(); i++)
    {
        items[i]->resetBattleUses();
    }
}

void Backpack::display() const
{
    if (items.empty())
    {
        cout << "[背包] 空空如也~" << endl;
        return;
    }

    cout << "========== 背包 ==========" << endl;
    for (size_t i = 0; i < items.size(); i++)
    {
        Item* item = items[i];
        string limitedTag = item->isLimited() ? "[限制型]" : "";
        cout << " [" << i << "] " << item->getName() << " " << limitedTag << endl;
        cout << "     " << item->getDesc() << endl;
    }
    cout << "==========================" << endl;
}
