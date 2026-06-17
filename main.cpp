#include "all_h.h"
#include "functions/Dialogue.h"
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

// ==================== 派生宝可梦三场战斗测试 ====================
void testDerivedMonsters()
{
    cout << "\n========================================" << endl;
    cout << "    派生宝可梦三场战斗测试" << endl;
    cout << "========================================\n" << endl;

    // ==================== 第一场：木 vs 土 ====================
    cout << "\n########## 第一场：翠叶灵(木) vs 岩铠熊(土) ##########" << endl;
    cout << "测试点：木克土（克制倍率1.2）" << endl;
    {
        Pokemon player("翠叶灵", 5, 10, 10, 7, 7, 7, "木");
        player.setElementId(WOOD);
        player.setSkill(0, new VineWhip());
        player.setSkill(1, new NeedleLeaf());
        player.setSkill(2, new PowerBoost());
        player.setSkill(3, new DefenseShield());

        Monster_Earth monster;
        battle(player, monster);
    }

    cout << "\n按回车键进入第二场..." << endl;
    cin.ignore();
    cin.get();

    // ==================== 第二场：金 vs 火 ====================
    cout << "\n########## 第二场：钢甲卫(金) vs 炎蹄兽(火) ##########" << endl;
    cout << "测试点：金被火克（火克金，被克制倍率0.8）" << endl;
    {
        Pokemon player("钢甲卫", 5, 10, 13, 5, 10, 4, "金");
        player.setElementId(GOLD);
        player.setSkill(0, new MetalClaw());
        player.setSkill(1, new Slap());
        player.setSkill(2, new PowerBoost());
        player.setSkill(3, new DefenseShield());

        Monster_Fire monster;
        battle(player, monster);
    }

    cout << "\n按回车键进入第三场..." << endl;
    cin.ignore();
    cin.get();

    // ==================== 第三场：水 vs 小Boss暗影守卫 ====================
    cout << "\n########## 第三场：涟漪贝(水) vs 暗影守卫(暗) ##########" << endl;
    cout << "测试点：暗影Boss战 + 跨级挑战（等级10 vs 等级5）" << endl;
    {
        Pokemon player("涟漪贝", 5, 10, 11, 7, 8, 7, "水");
        player.setElementId(WATER);
        player.setSkill(0, new Flood());
        player.setSkill(1, new WaterStrike());
        player.setSkill(2, new PowerBoost());
        player.setSkill(3, new DefenseShield());

        Monster_Shadow boss;
        battle(player, boss);
    }

    cout << "\n========================================" << endl;
    cout << "    三场战斗测试完成" << endl;
    cout << "========================================\n" << endl;
}

int main()
{
    srand((unsigned)time(NULL));

    Pokemon::initDefaultSkills();

    // ==================== 派生宝可梦三场战斗测试 ====================
    testDerivedMonsters();

    cout << "\n按任意键开始地图游戏..." << endl;
    cin.ignore();
    cin.get();

    // ==================== 地图与事件初始化 ====================
    // 玩家宝可梦（用于地图事件中的遭遇战）
    Pokemon* myPoke = new Pokemon("皮卡丘", 10, 150, 80, 50, 5, 25, "电");
    myPoke->setElementId(ELECTRIC);
    myPoke->setSkill(0, new Skill("电击", 35, "电", ELECTRIC, 0, 8));
    myPoke->setSkill(1, new Skill("电光一闪", 30, "普通", NORMAL, 0, 6));
    myPoke->setSkill(2, new Skill("十万伏特", 50, "电", ELECTRIC, 0, 15));
    myPoke->setSkill(3, new Skill("打雷", 60, "电", ELECTRIC, 0, 20));

    Player player(0, 0);
    player.setPokemon(myPoke);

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
