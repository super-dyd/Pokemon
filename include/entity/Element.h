#ifndef ELEMENT_H
#define ELEMENT_H

#include <string>

namespace pokemon {
enum EleType
{
    NORMAL  = 0,
    GOLD    = 1,
    WOOD    = 2,
    WATER   = 3,
    FIRE    = 4,
    EARTH   = 5,
    ELECTRIC= 6,
    DARK    = 7,
    CHAOS   = 8
};

double getEleRate(int atkEle, int defEle);
std::string elemToStr(int elem);

}  // namespace pokemon

#endif