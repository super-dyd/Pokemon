#include "all_h.h"
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

int main()
{
    srand((unsigned)time(NULL));
/*
    Pokemon::initDefaultSkills();

    // ==================== 等级提升测试 ====================
    cout << "===== 等级提升测试 =====" << endl;
    Pokemon testPoke("小火龙", 1, 30, 50, 15, 8, 10, "火");
    cout << "初始状态（等级1）：" << endl;
    testPoke.displayInfo();
    cout << endl;

    cout << "升级公式：expNeed = level × 80" << endl;
    cout << "从1级升到6级需要: 80+160+240+320+400 = 1200经验" << endl;
    cout << "添加1200经验值..." << endl;
    testPoke.addExp(1252);
    cout << "升级后状态（等级6）：" << endl;
    testPoke.displayInfo();
    cout << endl;

    cout << "属性成长验证（每级：能量+3, 生命+2, 攻击/防御/速度+1）：" << endl;
    cout << "基础能量30 + (6-1)×3 = " << 30 + 5*3 << " (实际: " << testPoke.getMaxEnergy() << ")" << endl;
    cout << "基础生命50 + (6-1)×2 = " << 50 + 5*2 << " (实际: " << testPoke.getMaxHp() << ")" << endl;
    cout << "基础攻击15 + (6-1)×1 = " << 15 + 5*1 << " (实际: " << testPoke.getAttack() << ")" << endl;
    cout << "基础防御8  + (6-1)×1 = " << 8 + 5*1 << " (实际: " << testPoke.getDefense() << ")" << endl;
    cout << "基础速度10 + (6-1)×1 = " << 10 + 5*1 << " (实际: " << testPoke.getSpeed() << ")" << endl;
    cout << endl;

    // ==================== 宝可梦对战测试 ====================
    Pokemon myPoke("皮卡丘", 5, 50, 100, 20, 10, 15, "电");
    Pokemon aiPoke("杰尼龟", 5, 50, 120, 15, 15, 12, "水");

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
*/

    // ==================== 元素系统与好感度测试 ====================
    Pokemon::initDefaultSkills();
    cout << "===== 元素系统与好感度测试 =====" << endl << endl;

    Pokemon firePoke("小火龙", 5, 50, 100, 20, 10, 15, "火");
    firePoke.setElementId(FIRE);
    firePoke.setFavor(50);

    Pokemon waterPoke("杰尼龟", 5, 50, 120, 15, 15, 12, "水");
    waterPoke.setElementId(WATER);
    waterPoke.setFavor(30);

    Pokemon goldPoke("皮卡丘", 5, 50, 90, 25, 8, 20, "电");
    goldPoke.setElementId(ELECTRIC);
    goldPoke.setFavor(70);

    cout << "【小火龙】信息：" << endl;
    firePoke.displayInfo();
    cout << "元素编号: " << firePoke.getElementId() << endl << endl;

    cout << "【杰尼龟】信息：" << endl;
    waterPoke.displayInfo();
    cout << "元素编号: " << waterPoke.getElementId() << endl << endl;

    cout << "【皮卡丘】信息：" << endl;
    goldPoke.displayInfo();
    cout << "元素编号: " << goldPoke.getElementId() << endl << endl;

    cout << "===== 元素克制倍率测试 =====" << endl;
    cout << "火(3)攻击水(2): 倍率 = " << getEleRate(FIRE, WATER) << " (期望: 0.8)" << endl;
    cout << "水(2)攻击火(3): 倍率 = " << getEleRate(WATER, FIRE) << " (期望: 1.2)" << endl;
    cout << "金(0)攻击木(1): 倍率 = " << getEleRate(GOLD, WOOD) << " (期望: 1.2)" << endl;
    cout << "电(5)攻击金(0): 倍率 = " << getEleRate(ELECTRIC, GOLD) << " (期望: 1.2)" << endl;
    cout << "土(4)攻击电(5): 倍率 = " << getEleRate(EARTH, ELECTRIC) << " (期望: 1.2)" << endl;
    cout << "同属性(火攻击火): 倍率 = " << getEleRate(FIRE, FIRE) << " (期望: 1.0)" << endl;
    cout << endl;

    cout << "===== 好感度操作测试 =====" << endl;
    cout << "小火龙初始好感度: " << firePoke.getFavor() << endl;
    firePoke.addFavor(20);
    cout << "小火龙增加20好感度: " << firePoke.getFavor() << endl;
    firePoke.addFavor(-10);
    cout << "小火龙减少10好感度: " << firePoke.getFavor() << endl;
    firePoke.setFavor(100);
    cout << "小火龙设置好感度为100: " << firePoke.getFavor() << endl;
    cout << endl;

    cout << "===== 测试完成 =====" << endl << endl;

    cout << "===== 继续游戏 =====" << endl;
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
