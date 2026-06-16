#include "all_h.h"
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

int main()
{
    srand((unsigned)time(NULL));

    Pokemon::initDefaultSkills();

    // ==================== 真实对战测试 ====================
    Pokemon myPoke("皮卡丘", 10, 150, 80, 50, 5, 25, "电");
    myPoke.setElementId(ELECTRIC);
    myPoke.setSkill(0, new Skill("电击", 35, "电", ELECTRIC, 0, 8));
    myPoke.setSkill(1, new Skill("电光一闪", 30, "普通", NORMAL, 0, 6));
    myPoke.setSkill(2, new Skill("十万伏特", 50, "电", ELECTRIC, 0, 15));
    myPoke.setSkill(3, new Skill("打雷", 60, "电", ELECTRIC, 0, 20));

    Pokemon aiPoke("杰尼龟", 10, 150, 90, 35, 8, 18, "水");
    aiPoke.setElementId(WATER);
    aiPoke.setSkill(0, new Skill("水枪", 30, "水", WATER, 0, 6));
    aiPoke.setSkill(1, new Skill("撞击", 25, "普通", NORMAL, 0, 4));
    aiPoke.setSkill(2, new Skill("泡沫光线", 40, "水", WATER, 0, 10));
    aiPoke.setSkill(3, new Skill("水炮", 55, "水", WATER, 0, 18));

    cout << "===== 对战前准备 =====" << endl;
    cout << "你的宝可梦：" << endl;
    myPoke.displayInfo();
    cout << endl << "敌方宝可梦：" << endl;
    aiPoke.displayInfo();
    cout << endl;

    battle(myPoke, aiPoke);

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
