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

    // ==================== 道具系统测试 ====================
    //testItemSystem();

    // ==================== 派生宝可梦三场战斗测试 ====================
    //testDerivedMonsters();

    // ==================== 地图与事件初始化 ====================
    // 玩家宝可梦（用于地图事件中的遭遇战）
    Pokemon* myPoke = new Pokemon("皮卡丘", 10, 150, 80, 50, 5, 25, "电");
    myPoke->setElementId(ELECTRIC);
    myPoke->setSkill(0, new PowerBoost());       // 力量增幅（增伤50%，2回合）
    myPoke->setSkill(1, new DefenseShield());    // 防御罩（减免70%，1回合）
    myPoke->setSkill(2, new ElectroBall());      // 电光球（电属性技能）
    myPoke->setSkill(3, new Skill("微笑", 0, "普通", NORMAL, 0, 0));  // 微笑（0伤害）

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

    // 测试打印背包（堆叠功能）
    cout << "\n===== 背包初始状态 =====" << endl;
    bp->display();
    cout << "背包格数: " << bp->getCount() << " | 道具总数: " << bp->getTotalCount() << endl;

    Map map;

    // ==================== 第一行全部改为增益事件（测试） ====================
    // (0, 0) 增益
    map.setEvent(0, 0, new BuffEvent(0, 0,
        "治愈温泉：你发现一处冒着热气的温泉，泡了个澡，恢复了体力！",
        BUFF_HEAL_FULL));
    // (3, 0) 增益
    map.setEvent(3, 0, new BuffEvent(3, 0,
        "力量果实：路边长了一颗发光的果实，吃下后力量涌了出来！",
        BUFF_DAMAGE_BOOST));
    // (5, 0) 增益
    map.setEvent(5, 0, new BuffEvent(5, 0,
        "疾风羽毛：一阵清风飘过，风神祝福了你！",
        BUFF_SPEED_UP));
    // (7, 0) 钢甲卫（宝可梦事件，保持不变）
    map.setEvent(7, 0, new EncounterGold(7, 0));
    // (8, 0) 增益（原减益改为增益）
    map.setEvent(8, 0, new BuffEvent(8, 0,
        "铁壁护符：你找到一个古老护符，戴上后感觉可以扛一百拳！",
        BUFF_DEFENSE_UP));
    // (14, 0) 增益
    map.setEvent(14, 0, new BuffEvent(14, 0,
        "生命之种：一颗蕴含生命力的种子融入体内，生命上限提升了！",
        BUFF_MAXHP_UP));
    // 2. 翠叶灵（木） - 路径中段
    map.setEvent(12, 4, new EncounterWood(12, 4));
    // 3. 涟漪贝（水） - 迷宫区域
    map.setEvent(14, 6, new EncounterWater(14, 6));
    // 4. 炎蹄兽（火） - 迷宫深处
    map.setEvent(0, 8, new EncounterFire(0, 8));
    // 5. 岩铠熊（土） - Boss前区域
    map.setEvent(12, 10, new EncounterEarth(12, 10));
    // 6. 暗影守卫（小Boss） - 终点前
    map.setEvent(14, 12, new EncounterShadow(14, 12));
    // 7. 混沌龙（最终Boss） - 终点
    map.setEvent(14, 15, new EncounterChaos(14, 15));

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