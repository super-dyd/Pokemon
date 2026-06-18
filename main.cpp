#include "all_h.h"
#include "functions/Dialogue.h"
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

// ==================== 道具系统测试 ====================
void testItemSystem()
{
    cout << "\n========================================" << endl;
    cout << "    道具系统测试" << endl;
    cout << "========================================\n" << endl;

    // 创建一个测试宝可梦
    Pokemon tester("测试怪", 5, 10, 20, 10, 5, 8, "木");
    tester.setElementId(WOOD);
    tester.setSkill(0, new VineWhip());
    tester.setSkill(1, new NeedleLeaf());
    tester.setSkill(2, new PowerBoost());
    tester.setSkill(3, new DefenseShield());

    cout << "【测试怪初始状态】" << endl;
    tester.displayInfo();
    cout << endl;

    // ==================== 测试1: 能量瓶 ====================
    cout << "########## 测试1: 能量瓶（战斗中） ##########" << endl;
    {
        Pokemon* p = new Pokemon("测试怪A", 5, 10, 20, 10, 5, 8, "木");
        p->setSkill(0, new VineWhip());       // 藤鞭(4能)
        p->setSkill(1, new NeedleLeaf());     // 针叶(2能)
        p->setSkill(2, new PowerBoost());     // 力量增幅(1能)
        p->setSkill(3, new DefenseShield());  // 防御罩(1能)

        // 模拟耗光能量（连续使用藤鞭消耗12点能量）
        for (int i = 0; i < 3; i++) p->useSkill(0);
        cout << "耗光能量后: " << p->getEnergy() << "/" << p->getMaxEnergy() << endl;

        EnergyBottle* bottle = new EnergyBottle();
        bottle->use(p, SCENE_IN_BATTLE);
        cout << "使用能量瓶后: " << p->getEnergy() << "/" << p->getMaxEnergy() << endl;

        // 再次使用应该失败
        bottle->use(p, SCENE_IN_BATTLE);

        delete bottle;
        delete p;
    }

    cout << "\n按回车键继续..." << endl;
    cin.ignore();
    cin.get();

    // ==================== 测试2: 生命瓶 ====================
    cout << "\n########## 测试2: 生命瓶（战斗外回满） ##########" << endl;
    {
        tester.takeDamage(15);
        cout << "受伤后HP: " << tester.getHp() << "/" << tester.getMaxHp() << endl;

        LifeBottle* life = new LifeBottle();
        life->use(&tester, SCENE_OUTSIDE_BATTLE);
        cout << "使用生命瓶后HP: " << tester.getHp() << "/" << tester.getMaxHp() << endl;

        delete life;
    }

    cout << "\n按回车键继续..." << endl;
    cin.ignore();
    cin.get();

    // ==================== 测试3: 攻击瓶 + 实际战斗 ====================
    cout << "\n########## 测试3: 攻击瓶（限制型） ##########" << endl;
    {
        // 在战斗外使用攻击瓶
        Pokemon* player = new Pokemon("玩家怪", 5, 10, 20, 10, 5, 8, "木");
        player->setElementId(WOOD);
        player->setSkill(0, new VineWhip());
        player->setSkill(1, new NeedleLeaf());
        player->setSkill(2, new PowerBoost());
        player->setSkill(3, new DefenseShield());

        cout << "使用攻击瓶前攻击力: " << player->getEffectiveAttack() << endl;
        AttackBottle* atkBottle = new AttackBottle();
        atkBottle->use(player, SCENE_OUTSIDE_BATTLE);

        // 进入战斗，buff生效
        Monster_Fire monster;
        battle(*player, monster);
        // 战斗结束后buff消失
        cout << "战斗结束后攻击力: " << player->getEffectiveAttack() << endl;

        delete atkBottle;
        delete player;
    }

    cout << "\n按回车键继续..." << endl;
    cin.ignore();
    cin.get();

    // ==================== 测试4: 捆仙索 ====================
    cout << "\n########## 测试4: 捆仙索（封锁技能） ##########" << endl;
    {
        Pokemon* player = new Pokemon("玩家怪B", 5, 10, 20, 10, 5, 8, "木");
        player->setElementId(WOOD);
        player->setSkill(0, new VineWhip());
        player->setSkill(1, new NeedleLeaf());
        player->setSkill(2, new PowerBoost());
        player->setSkill(3, new DefenseShield());

        Monster_Wood monster;
        TrapRope* rope = new TrapRope();

        // 第1回合开始：玩家使用捆仙索（不消耗玩家回合，单独触发）
        cout << "\n>>> 第1回合开始：玩家使用捆仙索 <<<" << endl;
        rope->use(&monster, SCENE_IN_BATTLE);

        // 玩家本回合正常释放攻击技能
        cout << "\n>>> 玩家释放攻击技能（针叶） <<<" << endl;
        player->useSkill(1);
        if (player->getSkill(1)->getPower() > 0)
        {
            monster.takeDamageFrom(player, 1);
        }

        // 第2回合开始：敌方尝试使用技能（应该被封锁）
        cout << "\n>>> 第2回合开始：敌方尝试使用技能（应被封锁） <<<" << endl;
        bool sealedCheck = monster.useSkill(0);  // 应返回false，提示被封锁
        cout << "敌方技能使用结果: " << (sealedCheck ? "成功" : "失败（被封锁）") << endl;

        // 接下来进入正常战斗
        cout << "\n>>> 进入正式战斗 <<<" << endl;
        battle(*player, monster);

        delete rope;
        delete player;
    }

    cout << "\n按回车键继续..." << endl;
    cin.ignore();
    cin.get();

    // ==================== 测试5: 进化包 ====================
    cout << "\n########## 测试5: 进化包（永久提升） ##########" << endl;
    {
        Pokemon* p = new Pokemon("成长怪", 5, 10, 20, 10, 5, 8, "木");
        cout << "进化前 - 攻击:" << p->getAttack() << " 防御:" << p->getDefense()
             << " HP:" << p->getMaxHp() << " 速度:" << p->getSpeed() << endl;

        EvolutionPack* pack = new EvolutionPack();
        pack->use(p, SCENE_OUTSIDE_BATTLE);
        pack->use(p, SCENE_OUTSIDE_BATTLE);
        pack->use(p, SCENE_OUTSIDE_BATTLE);

        cout << "进化后 - 攻击:" << p->getAttack() << " 防御:" << p->getDefense()
             << " HP:" << p->getMaxHp() << " 速度:" << p->getSpeed() << endl;

        delete pack;
        delete p;
    }

    cout << "\n========================================" << endl;
    cout << "    道具系统测试完成" << endl;
    cout << "========================================\n" << endl;
}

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

    // ==================== 道具系统测试 ====================
    //testItemSystem();

    // ==================== 派生宝可梦三场战斗测试 ====================
    //testDerivedMonsters();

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

    // 初始化背包并给一些初始道具
    Backpack* bp = new Backpack();
    bp->addItem(new EnergyBottle());
    bp->addItem(new EnergyBottle());
    bp->addItem(new LifeBottle());
    bp->addItem(new LifeBottle());
    bp->addItem(new AttackBottle());
    bp->addItem(new DefenseBottle());
    bp->addItem(new SpeedBottle());
    bp->addItem(new EvolutionPack());
    bp->addItem(new TrapRope());
    player.setBackpack(bp);

    Map map;

    map.setEvent(0, 0, new ItemEvt(0, 0));
    map.setEvent(5, 0, new TalkEvt(5, 0));
    map.setEvent(14, 0, new TeleportEvt(14, 0));

    // ==================== 遭遇事件（对话形式） ====================
    map.setEvent(14, 5, new EncounterWater(14, 5));  // 涟漪贝
    map.setEvent(14, 7, new EncounterWood(14, 7));    // 翠叶灵

    // ==================== 增益事件（5个） ====================
    map.setEvent(1, 1, new BuffEvent(1, 1,
        "5.治愈温泉：你发现一处冒着热气的温泉，泡了个澡，恢复了体力！",
        BUFF_HEAL_FULL));
    map.setEvent(3, 1, new BuffEvent(3, 1,
        "6.力量果实：路边长了一颗发光的果实，吃下后力量涌了出来！",
        BUFF_DAMAGE_BOOST));
    map.setEvent(7, 1, new BuffEvent(7, 1,
        "7.疾风羽毛：一阵清风飘过，风神祝福了你！",
        BUFF_SPEED_UP));
    map.setEvent(9, 1, new BuffEvent(9, 1,
        "8.铁壁护符：你找到一个古老护符，戴上后感觉可以扛一百拳！",
        BUFF_DEFENSE_UP));
    map.setEvent(11, 1, new BuffEvent(11, 1,
        "9.生命之种：一颗蕴含生命力的种子融入体内，生命上限提升了！",
        BUFF_MAXHP_UP));

    // ==================== 减益事件（5个） ====================
    map.setEvent(2, 3, new BuffEvent(2, 3,
        "2.荆棘丛：不小心掉到一片荆棘丛里，你受伤了！",
        BUFF_HP_DOWN));
    map.setEvent(5, 3, new BuffEvent(5, 3,
        "3.毒雾沼泽：误入了毒雾沼泽，你中毒了，攻击力下降！",
        BUFF_ATK_DOWN));
    map.setEvent(8, 3, new BuffEvent(8, 3,
        "4.催眠花粉：空气中弥漫着花粉，你在不知不觉中变得迟钝了。",
        BUFF_SPEED_DOWN));
    map.setEvent(11, 3, new BuffEvent(11, 3,
        "5.岩石陷阱：地面突然塌陷，你被碎石击中，防御力下降！",
        BUFF_DEFENSE_DOWN));
    map.setEvent(3, 5, new BuffEvent(3, 5,
        "6.诅咒娃娃：一个诡异的娃娃盯着你，你的精气神被吸走了...",
        BUFF_MAXHP_DOWN));

    Dice dice;

    map.update(player.getX(), player.getY(), 1);

    cout << "===== 掷骰子走格子游戏 =====" << endl;
    cout << "○ = 你的位置  ■ = 普通格子  ! = 事件点" << endl;
    cout << "输入 r + 回车 = 掷骰子" << endl;
    cout << "输入 q + 回车 = 退出游戏" << endl << endl;

    // 记录地图上显示的玩家位置（用于必遇事件回退时清除）
    int displayedX = player.getX();
    int displayedY = player.getY();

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
            // 1. 清除地图上当前显示的玩家位置
            map.clearPlayerMark(displayedX, displayedY);

            // 2. 记录移动前的 idx（本次步数起点）
            int startIdx = player.getIndex();

            // 3. 掷骰子并移动
            int step = dice.roll();
            cout << "本次骰子点数：" << step << endl;
            player.move(step);

            // 4. 在新位置显示玩家
            displayedX = player.getX();
            displayedY = player.getY();
            map.update(displayedX, displayedY, 1);

            // 5. 触发事件（必遇事件可能回退坐标）
            cout << "触发当前位置事件：" << endl;
            map.triggerEvent(player, startIdx);

            // 6. 如果坐标变了，重新更新地图显示
            if (player.getX() != displayedX || player.getY() != displayedY)
            {
                // 清除上一步显示的玩家（步数终点位置）
                map.clearPlayerMark(displayedX, displayedY);
                // 在回退后的新位置显示玩家
                displayedX = player.getX();
                displayedY = player.getY();
                map.update(displayedX, displayedY, 1);
            }

            if (player.isFinished()) {
                map.print();
                cout << "恭喜你到达终点！游戏结束！" << endl;
                break;
            }
        }
        else {
            cout << "输入错误！请输入 r 或 q！" << endl;
        }
    }

    delete myPoke;
    delete bp;
    return 0;
}
