#include "Element.h"

double getEleRate(int atkEle, int defEle)
{
    static double rateTable[7][7] = {
        {1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0},
        {1.0, 1.0, 1.2, 1.0, 0.8, 1.0, 1.0},
        {1.0, 1.0, 1.0, 1.0, 1.0, 1.2, 1.0},
        {1.0, 1.0, 1.0, 1.0, 1.2, 0.8, 0.8},
        {1.0, 1.2, 1.0, 0.8, 1.0, 1.0, 1.0},
        {1.0, 1.0, 0.8, 1.2, 1.0, 1.0, 1.2},
        {1.0, 1.2, 1.0, 1.2, 1.0, 0.8, 1.0}
    };

    if(atkEle < NORMAL || atkEle > ELECTRIC || defEle < NORMAL || defEle > ELECTRIC)
    {
        return 1.0;
    }
    return rateTable[atkEle][defEle];
}

std::string elemToStr(int elem)
{
    switch(elem)
    {
        case NORMAL:   return "普通";
        case GOLD:     return "金";
        case WOOD:     return "木";
        case WATER:    return "水";
        case FIRE:     return "火";
        case EARTH:    return "土";
        case ELECTRIC: return "电";
        default:       return "未知";
    }
}