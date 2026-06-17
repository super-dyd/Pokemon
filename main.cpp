#include "all_h.h"
#include "functions/Dialogue.h"
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

// ==================== 派生技能与能量回复测试 ====================
void testDerivedSkills()
{
    cout << "\n========================================" << endl;
    cout << "    派生技能与能量回复对战测试" << endl;
    cout << "========================================\n" << endl;

    // ---- 玩家宝可梦：翠叶灵（木属性）----
    // 等级5，基础数值：能量20, HP40, 攻击18, 防御10, 速度15
    Pokemon player("翠叶灵", 5, 20, 40, 18, 10, 15, "木");
    player.setElementId(WOOD);
    // 给玩家装备4个派生类技能
    player.setSkill(0, new VineWhip());        // 藤鞭：木属性攻击，威力3，消耗4
    player.setSkill(1, new NeedleLeaf());      // 针叶：普通攻击，威力2，消耗2
    player.setSkill(2, new PowerBoost());      // 力量增幅：增伤50%，消耗1
    player.setSkill(3, new DefenseShield());   // 防御罩：减伤70%，消耗1

    // ---- 敌方宝可梦：涟漪贝（水属性）----
    // 等级5，基础数值：能量20, HP45, 攻击16, 防御12, 速度12
    Pokemon enemy("涟漪贝", 5, 20, 45, 16, 12, 12, "水");
    enemy.setElementId(WATER);
    // 给敌方装备水派生类技能
    enemy.setSkill(0, new WaterStrike());     // 水击：普通攻击，威力2，消耗2
    enemy.setSkill(1, new Flood());           // 天洪：水属性攻击，威力3，消耗4
    enemy.setSkill(2, new DefenseShield());   // 防御罩：减伤70%，消耗1
    enemy.setSkill(3, new PowerBoost());      // 力量增幅：增伤50%，消耗1

    cout << "【你的宝可梦】" << endl;
    player.displayInfo();
    cout << endl;
    cout << "【敌方宝可梦】" << endl;
    enemy.displayInfo();
    cout << endl;

    cout << ">>> 测试说明 <<<" << endl;
    cout << "1. 技能1-4为派生类技能，技能5为独立能量回复" << endl;
    cout << "2. 藤鞭(技能1)：木属性，克制水属性敌人" << endl;
    cout << "3. 力量增幅(技能3)：下回合增伤50%" << endl;
    cout << "4. 防御罩(技能4)：本回合减免70%伤害" << endl;
    cout << "5. 能量回复(技能5)：消耗1回合，回复5能量" << endl;
    cout << endl;

    // 使用真实的 battle 函数进行对战
    battle(player, enemy);

    cout << "\n按回车键继续主程序..." << endl;
    cin.ignore();
    cin.get();
}

int main()
{
    srand((unsigned)time(NULL));

    Pokemon::initDefaultSkills();

    // ==================== 测试派生技能和能量回复 ====================
    testDerivedSkills();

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
