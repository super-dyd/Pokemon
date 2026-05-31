#include "Map.h"
#include <iostream>
using namespace std;

// Map 构造函数
Map::Map(int num) : gridNum(num) {}

void Map::draw(int playerPos) const
{
    // 1. 建立 30 格的状态数组，0=普通，1=玩家
    int grid[30] = {0};

    // 安全防护：防止玩家位置越界（关键！）
    if (playerPos >= 0 && playerPos < 30) {
        grid[playerPos] = 1;
    }

    const int WIDTH = 12;
    const int HEIGHT = 5;

    for (int y = 0; y < HEIGHT; ++y)
    {
        for (int x = 0; x < WIDTH; ++x)
        {
            bool isBorder = (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1);

            if (!isBorder)
            {
                cout << "  ";
                continue;
            }

            // 2. 计算格子在数组中的索引（你原来正确的公式）
            int idx;
            if (y == 0) {
                idx = x;                     // 顶部 0~11
            }
            else if (x == WIDTH - 1) {
                idx = 12 + (y - 1);          // 右侧 12~15
            }
            else if (y == HEIGHT - 1) {
                idx = 16 + (WIDTH - 1 - x);  // 底部 16~27
            }
            else if (x == 0) {
                idx = 28 + (HEIGHT - 1 - y); // 左侧 28~29
            }

            // 3. 根据数组绘制，不再直接比较 idx 和 playerPos
            if (grid[idx] == 1)
                cout << "○ ";
            else
                cout << "■ ";
        }
        cout << endl;
    }
}

int Map::getGridNum() const
{
    return gridNum;
}