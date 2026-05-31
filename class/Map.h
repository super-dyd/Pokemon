// 头文件保护宏：防止头文件被重复包含
#ifndef MAP_H
#define MAP_H

// 包含输入输出流头文件，用于控制台打印地图
#include <iostream>
// 使用标准命名空间，简化 cout 等标准库函数的调用
using namespace std;

// 地图类
// 功能：管理游戏地图的格子数量，并负责绘制地图、显示玩家位置
class Map
{
private:
    // 私有成员变量：存储地图的总格子数
    int gridNum;

public:
    // 构造函数
    // 功能：初始化地图的总格子数量
    // 参数：num - 传入的地图格子总数
    Map(int num=30);

    // 绘制地图函数
    // 功能：在控制台打印地图，标记玩家当前位置
    // 参数：playerPos - 玩家当前所在的格子位置
    // 后缀 const：表示该函数不会修改类的任何成员变量
    void draw(int playerPos) const;

    // 获取地图总格子数
    // 功能：返回当前地图的总格子数量
    // 返回值：int 类型，地图总格子数
    // 后缀 const：表示该函数不会修改类的任何成员变量
    int getGridNum() const;
};

#endif // 结束头文件保护