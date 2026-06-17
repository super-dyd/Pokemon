#include "all_h.h"
#include "functions/Dialogue.h"
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

int main()
{
    srand((unsigned)time(NULL));

    Pokemon::initDefaultSkills();

    // ==================== 玩家宝可梦 ====================
    Pokemon* myPoke = new Pokemon("皮卡丘", 10, 150, 80, 50, 5, 25, "电");
    myPoke->setElementId(ELECTRIC);
    myPoke->setSkill(0, new Skill("电击", 35, "电", ELECTRIC, 0, 8));
    myPoke->setSkill(1, new Skill("电光一闪", 30, "普通", NORMAL, 0, 6));
    myPoke->setSkill(2, new Skill("十万伏特", 50, "电", ELECTRIC, 0, 15));
    myPoke->setSkill(3, new Skill("打雷", 60, "电", ELECTRIC, 0, 20));

    // ==================== 创建玩家并设置宝可梦 ====================
    Player player(0, 0);
    player.setPokemon(myPoke);

    // ==================== 对话系统测试 ====================
    Pokemon enemy("钢甲卫", 10, 120, 100, 60, 30, 10, "金");
    enemy.setElementId(GOLD);
    enemy.setSkill(0, new Skill("铁壁冲击", 40, "金", GOLD, 0, 10));
    enemy.setSkill(1, new Skill("金属爪", 35, "金", GOLD, 0, 8));
    enemy.setSkill(2, new Skill("防御姿态", 0, "普通", NORMAL, 0, 0));
    enemy.setSkill(3, new Skill("重击", 50, "金", GOLD, 0, 15));

    enemy.setLikedGift("磨刀石");
    enemy.setGiftReply("百年护甲碎片", "永久防御+3");

    cout << "===== 对话系统测试 =====" << endl;
    cout << "你的宝可梦：" << endl;
    player.getPokemon()->displayInfo();
    cout << endl;

    bool success = dialogue(*player.getPokemon(), enemy);

    if (success)
        cout << "\n[测试结果] 攻略成功！" << endl;
    else
        cout << "\n[测试结果] 攻略失败！" << endl;

    // ====================================================

    // ==================== 地图与事件初始化 ====================
    Map map;

    map.setEvent(0, 0, new ItemEvt(0, 0));
    map.setEvent(5, 0, new TalkEvt(5, 0));
    map.setEvent(14, 0, new TeleportEvt(14, 0));
    map.setEvent(14, 5, new EncounterEvt(14, 5, "钢甲卫"));
    map.setEvent(14, 10, new BossEvt(14, 10, "暗影守卫"));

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

            cout << "触发当前位置事件：" << endl;
            map.triggerEvent(player);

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

    delete myPoke;
    return 0;
}
