#include "entity/Element.h"
#include <unordered_map>

namespace pokemon {
double getEleRate(int atkEle, int defEle)
{
    static std::unordered_map<int, std::unordered_map<int, double>> elemTable = {
        {NORMAL,   {{NORMAL, 1.0}, {GOLD, 1.0}, {WOOD, 1.0}, {WATER, 1.0}, {FIRE, 1.0}, {EARTH, 1.0}, {ELECTRIC, 1.0}, {DARK, 1.0}, {CHAOS, 1.0}}},
        {GOLD,     {{NORMAL, 1.0}, {GOLD, 1.0}, {WOOD, 1.2}, {WATER, 1.0}, {FIRE, 0.8}, {EARTH, 1.0}, {ELECTRIC, 1.0}, {DARK, 1.0}, {CHAOS, 1.0}}},
        {WOOD,     {{NORMAL, 1.0}, {GOLD, 1.0}, {WOOD, 1.0}, {WATER, 1.2}, {FIRE, 1.0}, {EARTH, 1.2}, {ELECTRIC, 1.0}, {DARK, 1.0}, {CHAOS, 1.0}}},
        {WATER,    {{NORMAL, 1.0}, {GOLD, 1.0}, {WOOD, 0.8}, {WATER, 1.0}, {FIRE, 1.2}, {EARTH, 0.8}, {ELECTRIC, 0.8}, {DARK, 1.0}, {CHAOS, 1.0}}},
        {FIRE,     {{NORMAL, 1.0}, {GOLD, 1.2}, {WOOD, 1.0}, {WATER, 0.8}, {FIRE, 1.0}, {EARTH, 1.0}, {ELECTRIC, 1.0}, {DARK, 1.0}, {CHAOS, 1.0}}},
        {EARTH,    {{NORMAL, 1.0}, {GOLD, 1.0}, {WOOD, 0.8}, {WATER, 1.2}, {FIRE, 1.0}, {EARTH, 1.0}, {ELECTRIC, 1.2}, {DARK, 1.0}, {CHAOS, 1.0}}},
        {ELECTRIC, {{NORMAL, 1.0}, {GOLD, 1.2}, {WOOD, 1.0}, {WATER, 1.2}, {FIRE, 1.0}, {EARTH, 0.8}, {ELECTRIC, 1.0}, {DARK, 1.0}, {CHAOS, 1.0}}},
        {DARK,     {{NORMAL, 1.0}, {GOLD, 0.8}, {WOOD, 1.2}, {WATER, 1.2}, {FIRE, 0.8}, {EARTH, 1.0}, {ELECTRIC, 0.8}, {DARK, 1.0}, {CHAOS, 1.0}}},
        {CHAOS,    {{NORMAL, 1.2}, {GOLD, 1.2}, {WOOD, 1.2}, {WATER, 1.2}, {FIRE, 1.2}, {EARTH, 1.2}, {ELECTRIC, 1.2}, {DARK, 1.2}, {CHAOS, 1.0}}}
    };

    auto atkIter = elemTable.find(atkEle);
    if (atkIter == elemTable.end()) return 1.0;
    
    auto defIter = atkIter->second.find(defEle);
    if (defIter == atkIter->second.end()) return 1.0;
    
    return defIter->second;
}

std::string elemToStr(int elem)
{
    static std::unordered_map<int, std::string> elemName = {
        {NORMAL, "普通"},
        {GOLD, "金"},
        {WOOD, "木"},
        {WATER, "水"},
        {FIRE, "火"},
        {EARTH, "土"},
        {ELECTRIC, "电"},
        {DARK, "暗"},
        {CHAOS, "混沌"}
    };
    
    auto iter = elemName.find(elem);
    return (iter != elemName.end()) ? iter->second : "未知";
}
}  // namespace pokemon
