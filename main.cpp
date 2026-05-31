// 包含所有自定义类的头文件（骰子、地图、玩家）
#include "all_h.h"

// 包含随机数函数 rand() 所需头文件
#include <cstdlib>

// 包含时间函数 time() 所需头文件，用于设置随机种子
#include <ctime>

// 读一整行需要这个头文件
#include <string>

using namespace std;

int main()
{
    srand((unsigned)time(NULL));

     // 初始化地图
    Map map;
    const int totalGrid = map.getGridNum();
    Player player;
    Dice dice;

    cout << "===== 掷骰子走格子游戏 =====" << endl;
    cout << "○ = 你的位置  ■ = 普通格子" << endl;
    cout << "输入 r + 回车 = 掷骰子" << endl;
    cout << "输入 q + 回车 = 退出游戏" << endl << endl;

    while (true)
    {
        map.draw(player.getPos());

        // ===================== 修复版：读一整行 =====================
        cout << "请输入指令(r/q)：";
        string input;   // 用字符串存一整行
        getline(cin, input);  // 一次读完你输入的所有内容

        // 只判断第一个字符，不管后面输入多少
        char cmd = '\0';
        if (!input.empty()) {
            cmd = input[0];  // 只取第一个字母
        }

        // 判断逻辑
        if (cmd == 'q' || cmd == 'Q') {
            cout << "游戏结束！" << endl;
            break;
        }
        else if (cmd == 'r' || cmd == 'R') {
            int step = dice.roll();
            cout << "本次骰子点数：" << step << endl;
            player.move(step, totalGrid);
        }
        else {
            cout << "输入错误！请输入 r 或 q！" << endl;
        }
        // ==========================================================

        cout << "---------------------------" << endl;
    }

    return 0;
}