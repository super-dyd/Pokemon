#include "Element.h"

double getEleRate(int atkEle, int defEle)
{
    static double rateTable[6][6] = {
        {1.0, 1.2, 1.0, 0.8, 1.0, 1.0},
        {1.0, 1.0, 1.0, 1.0, 1.2, 1.0},
        {1.0, 1.0, 1.0, 1.2, 0.8, 1.0},
        {1.2, 1.0, 0.8, 1.0, 1.0, 1.0},
        {1.0, 0.8, 1.2, 1.0, 1.0, 1.2},
        {1.2, 1.0, 1.0, 1.0, 0.8, 1.0}
    };

    if(atkEle < GOLD || atkEle > ELECTRIC || defEle < GOLD || defEle > ELECTRIC)
    {
        return 1.0;
    }
    return rateTable[atkEle][defEle];
}