#ifndef ELEMENT_H
#define ELEMENT_H

enum EleType
{
    GOLD    = 0,
    WOOD    = 1,
    WATER   = 2,
    FIRE    = 3,
    EARTH   = 4,
    ELECTRIC= 5
};

double getEleRate(int atkEle, int defEle);

#endif