// 头文件保护宏：防止头文件被重复包含
#ifndef PLAYER_H
#define PLAYER_H

// 玩家类
// 功能：管理玩家的位置，提供移动和获取位置的功能
class Player
{
private:
    // 私有成员变量：存储玩家当前所在的格子位置
    int pos;

public:
    // 构造函数
    // 功能：初始化玩家，默认位置为 0 号格子
    Player();

    // 玩家移动函数
    // 功能：根据步数和地图总格子数，计算并更新玩家的新位置
    // 参数：step - 要移动的步数
    // 参数：totalGrid - 地图的总格子数
    void move(int step, int totalGrid);

    // 获取玩家当前位置
    // 功能：返回玩家当前所在的格子编号
    // 返回值：int 类型，玩家当前位置
    // 后缀 const：表示函数不会修改类的任何成员变量
    int getPos() const;
};

#endif // 结束头文件保护