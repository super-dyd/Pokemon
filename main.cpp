#include "all_h.h"
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

int main()
{
    srand((unsigned)time(NULL));

    Pokemon::initDefaultSkills();

    // ==================== 宝可梦对战测试 ====================
    Pokemon myPoke("皮卡丘", 5, 100, 100, 50, 50, 10, 20, 15, "电");
    Pokemon aiPoke("杰尼龟", 5, 120, 120, 50, 50, 15, 15, 12, "水");

    myPoke.setSkill(0, new Skill("电击", 25, "电", 10));
    myPoke.setSkill(1, new Skill("电光一闪", 30, "普通", 15));
    myPoke.setSkill(2, new Skill("十万伏特", 40, "电", 20));

    aiPoke.setSkill(0, new Skill("水枪", 25, "水", 10));
    aiPoke.setSkill(1, new Skill("撞击", 20, "普通", 8));
    aiPoke.setSkill(2, new Skill("泡沫光线", 35, "水", 18));

    cout << "===== 对战测试 =====" << endl;
    cout << "你的宝可梦：" << endl;
    myPoke.displayInfo();
    cout << endl << "AI的宝可梦：" << endl;
    aiPoke.displayInfo();
    cout << endl;

    battle(myPoke, aiPoke);

    cout << endl << "===== 继续游戏 =====" << endl;
    // ====================================================

    Map map;
    Player player(0, 0);
    Dice dice;

    map.update(player.getX(), player.getY(), 1);

    cout << "===== 掷骰子走格子游戏 =====" << endl;
    cout << "○ = 你的位置  ■ = 普通格子  ! = 事件点" << endl;
    cout << "输入 r + 回车 = 掷骰子" << endl;
    cout << "输入 q + 回车 = 退出游戏" << endl << endl;

    while (true)
    {
        map.print();

        cout << "请输入指令(r/q)：";
        string input;
        getline(cin, input);

        char cmd = '\0';
        if (!input.empty()) {
            cmd = input[0];
        }

        if (cmd == 'q' || cmd == 'Q') {
            cout << "游戏结束！" << endl;
            break;
        }
        else if (cmd == 'r' || cmd == 'R') {
            map.update(player.getX(), player.getY(), 0);

            int step = dice.roll();
            cout << "本次骰子点数：" << step << endl;
            player.move(step);

            map.update(player.getX(), player.getY(), 1);

            if (player.isFinished()) {
                map.print();
                cout << "恭喜你到达终点！游戏结束！" << endl;
                break;
            }
        }
        else {
            cout << "输入错误！请输入 r 或 q！" << endl;
        }

        cout << "---------------------------" << endl;
    }

    return 0;
}
