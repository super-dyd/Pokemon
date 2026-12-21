#include "all_h.h"
#include "system/Dialogue.h"
#include <cstdlib>
#include <ctime>
#include <string>
#include <stdexcept>
#include <typeinfo>
using namespace pokemon;

using namespace std;

// 异常处理回调函数
void handleException(const exception& e) {
    cerr << "\n========== 异常捕获 ==========" << endl;
    cerr << "错误类型: " << typeid(e).name() << endl;
    cerr << "错误信息: " << e.what() << endl;
    cerr << "===============================" << endl;
}

int main()
{
    srand((unsigned)time(NULL));

    // ==================== 顶层异常处理 ====================
    try {
        Pokemon::initDefaultSkills();


        printOpeningQuote();
        printOpeningPlot();

        // ==================== 派生宝可梦三场战斗测试 ====================
        //testDerivedMonsters();

        // ==================== 地图与事件初始化 ====================
        // 玩家宝可梦（用于地图事件中的遭遇战）
        Pokemon* myPoke = new Pokemon("皮卡丘", 10, 150, 15, 50, 5, 25, "电");
        myPoke->setElementId(ELECTRIC);
        myPoke->setSkill(0, new PowerBoost());       // 力量增幅（增伤50%，2回合）
        myPoke->setSkill(1, new DefenseShield());    // 防御罩（减免70%，1回合）
        myPoke->setSkill(2, new ElectroBall());      // 电光球（电属性技能）
        myPoke->setSkill(3, new DefaultSkill("微笑", 0, "普通", NORMAL, 0, 0));  // 微笑（0伤害）

        Player player(0, 0);
        player.setPokemon(myPoke);

        // 初始化背包并给一些初始道具
        Backpack* bp = new Backpack();
        bp->addItem(new LifeBottle());
        bp->addItem(new AttackBottle());
        player.setBackpack(bp);

        Map map;

        // ==================== 七只宝可梦必遇事件 ====================
        // 1. 钢甲卫（金） - (14, 0)
        map.setEvent(14, 0, new EncounterGold(14, 0));
        // 2. 翠叶灵（木） - (14, 15)
        map.setEvent(14, 15, new EncounterWood(14, 15));
        // 3. 涟漪贝（水） - (0, 2)
        map.setEvent(0, 2, new EncounterWater(0, 2));
        // 4. 炎蹄兽（火） - (12, 13)
        map.setEvent(12, 13, new EncounterFire(12, 13));
        // 5. 岩铠熊（土） - (2, 4)
        map.setEvent(2, 4, new EncounterEarth(2, 4));
        // 6. 暗影守卫（小Boss） - (10, 11)
        map.setEvent(10, 11, new EncounterShadow(10, 11));
        // 7. 混沌龙（最终Boss） - (6, 8)
        map.setEvent(6, 8, new EncounterChaos(6, 8));

        // ==================== 前段事件（20个） ====================
        // BUFF增益事件
        map.setEvent(1, 0, new BuffEvent(1, 0, "治愈温泉", BUFF_HEAL_FULL));
        map.setEvent(3, 0, new BuffEvent(3, 0, "力量果实", BUFF_DAMAGE_BOOST));
        map.setEvent(5, 0, new BuffEvent(5, 0, "疾风羽毛", BUFF_SPEED_UP));
        map.setEvent(7, 0, new BuffEvent(7, 0, "铁壁护符", BUFF_DEFENSE_UP));
        map.setEvent(9, 0, new BuffEvent(9, 0, "生命之种", BUFF_MAXHP_UP));
        map.setEvent(11, 0, new BuffEvent(11, 0, "治愈温泉", BUFF_HEAL_FULL));
        map.setEvent(13, 0, new BuffEvent(13, 0, "力量果实", BUFF_DAMAGE_BOOST));
        map.setEvent(14, 1, new BuffEvent(14, 1, "疾风羽毛", BUFF_SPEED_UP));
        // BUFF减益事件
        map.setEvent(14, 3, new BuffEvent(14, 3, "荆棘丛", BUFF_HP_DOWN));
        map.setEvent(14, 5, new BuffEvent(14, 5, "毒雾沼泽", BUFF_ATK_DOWN));
        map.setEvent(14, 7, new BuffEvent(14, 7, "催眠花粉", BUFF_SPEED_DOWN));
        map.setEvent(14, 9, new BuffEvent(14, 9, "岩石陷阱", BUFF_DEFENSE_DOWN));
        // 道具捡起事件
        map.setEvent(13, 15, new PickupEnergyBottle(13, 15));
        map.setEvent(11, 15, new PickupLifeBottle(11, 15));
        map.setEvent(9, 15, new PickupAttackBottle(9, 15));
        map.setEvent(7, 15, new PickupDefenseBottle(7, 15));
        map.setEvent(5, 15, new PickupSpeedBottle(5, 15));
        map.setEvent(3, 15, new PickupEnergyBottle(3, 15));
        map.setEvent(1, 15, new PickupLifeBottle(1, 15));
        map.setEvent(0, 13, new PickupTrapRope(0, 13));

        // ==================== 中段事件（20个） ====================
        // BUFF增益事件
        map.setEvent(0, 9, new BuffEvent(0, 9, "铁壁护符", BUFF_DEFENSE_UP));
        map.setEvent(0, 7, new BuffEvent(0, 7, "生命之种", BUFF_MAXHP_UP));
        map.setEvent(0, 5, new BuffEvent(0, 5, "治愈温泉", BUFF_HEAL_FULL));
        map.setEvent(0, 3, new BuffEvent(0, 3, "力量果实", BUFF_DAMAGE_BOOST));
        map.setEvent(1, 2, new BuffEvent(1, 2, "疾风羽毛", BUFF_SPEED_UP));
        map.setEvent(3, 2, new BuffEvent(3, 2, "铁壁护符", BUFF_DEFENSE_UP));
        // BUFF减益事件
        map.setEvent(5, 2, new BuffEvent(5, 2, "荆棘丛", BUFF_HP_DOWN));
        map.setEvent(7, 2, new BuffEvent(7, 2, "毒雾沼泽", BUFF_ATK_DOWN));
        map.setEvent(9, 2, new BuffEvent(9, 2, "催眠花粉", BUFF_SPEED_DOWN));
        map.setEvent(11, 2, new BuffEvent(11, 2, "岩石陷阱", BUFF_DEFENSE_DOWN));
        map.setEvent(12, 3, new BuffEvent(12, 3, "诅咒娃娃", BUFF_MAXHP_DOWN));
        map.setEvent(12, 5, new BuffEvent(12, 5, "荆棘丛", BUFF_HP_DOWN));
        // 道具捡起事件
        map.setEvent(12, 8, new PickupAttackBottle(12, 8));
        map.setEvent(12, 10, new PickupDefenseBottle(12, 10));
        map.setEvent(12, 12, new PickupSpeedBottle(12, 12));
        map.setEvent(11, 13, new PickupEvolutionPack(11, 13));
        map.setEvent(9, 13, new PickupTrapRope(9, 13));
        map.setEvent(7, 13, new PickupEnergyBottle(7, 13));
        map.setEvent(5, 13, new PickupLifeBottle(5, 13));
        map.setEvent(3, 13, new PickupEvolutionPack(3, 13));

        // ==================== 后段事件（20个） ====================
        // BUFF增益事件
        map.setEvent(2, 12, new BuffEvent(2, 12, "生命之种", BUFF_MAXHP_UP));
        map.setEvent(2, 10, new BuffEvent(2, 10, "治愈温泉", BUFF_HEAL_FULL));
        map.setEvent(2, 8, new BuffEvent(2, 8, "力量果实", BUFF_DAMAGE_BOOST));
        map.setEvent(2, 6, new BuffEvent(2, 6, "疾风羽毛", BUFF_SPEED_UP));
        map.setEvent(2, 4, new BuffEvent(2, 4, "铁壁护符", BUFF_DEFENSE_UP));
        map.setEvent(4, 4, new BuffEvent(4, 4, "生命之种", BUFF_MAXHP_UP));
        // BUFF减益事件
        map.setEvent(6, 4, new BuffEvent(6, 4, "毒雾沼泽", BUFF_ATK_DOWN));
        map.setEvent(8, 4, new BuffEvent(8, 4, "催眠花粉", BUFF_SPEED_DOWN));
        map.setEvent(10, 4, new BuffEvent(10, 4, "岩石陷阱", BUFF_DEFENSE_DOWN));
        map.setEvent(10, 6, new BuffEvent(10, 6, "诅咒娃娃", BUFF_MAXHP_DOWN));
        map.setEvent(10, 8, new BuffEvent(10, 8, "荆棘丛", BUFF_HP_DOWN));
        // 道具捡起事件
        map.setEvent(10, 11, new PickupEvolutionPack(10, 11));
        map.setEvent(8, 11, new PickupTrapRope(8, 11));
        map.setEvent(6, 11, new PickupTrapRope(6, 11));
        map.setEvent(4, 11, new PickupEnergyBottle(4, 11));
        map.setEvent(4, 9, new PickupLifeBottle(4, 9));
        map.setEvent(4, 7, new PickupAttackBottle(4, 7));
        map.setEvent(5, 6, new PickupDefenseBottle(5, 6));
        map.setEvent(7, 6, new PickupSpeedBottle(7, 6));
        map.setEvent(8, 7, new PickupTrapRope(8, 7));

        Dice dice;

        map.update(player.getX(), player.getY(), 1);

        cout << "===== 掷骰子走格子游戏 =====" << endl;
        cout << "○ = 你的位置  ■ = 普通格子  ! = 事件点" << endl;
        cout << "输入 r + 回车 = 掷骰子" << endl;
        cout << "输入 b + 回车 = 打开背包" << endl;
        cout << "输入 c + 回车 = 查看宝可梦" << endl;
        cout << "输入 q + 回车 = 退出游戏" << endl << endl;

        int displayedX = player.getX();
        int displayedY = player.getY();

        while (true)
        {
            map.print();

            char cmd = gameMenu(player, bp, myPoke);

            if (cmd == 'Q') {
                cout << "游戏结束！" << endl;
                break;
            }
            else if (cmd == 'B') {
                openBackpack(bp, myPoke, SCENE_OUTSIDE_BATTLE);
            }
            else if (cmd == 'C') {
                cout << "\n===== 宝可梦信息 =====" << endl;
                myPoke->displayInfo();
                pause();
            }
            else if (cmd == 'S') {
                adjustSkills(myPoke);
            }
            else if (cmd == 'R') {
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

                if (myPoke->isDead()) {
                    cout << "\n你的宝可梦倒下了，游戏结束！" << endl;
                    break;
                }

                if (player.isFinished()) {
                    map.print();
                    cout << "恭喜你到达终点！游戏结束！" << endl;
                    break;
                }
            }
        }

        delete myPoke;
        delete bp;
    }
    // ==================== 异常处理分支 ====================
    catch (const std::out_of_range& e) {
        // 越界异常：索引越界、坐标越界等
        handleException(e);
        cerr << "建议：检查数组/容器访问是否越界" << endl;
    }
    catch (const std::invalid_argument& e) {
        // 无效参数异常：非法输入参数
        handleException(e);
        cerr << "建议：检查函数参数是否合法" << endl;
    }
    catch (const std::runtime_error& e) {
        // 运行时异常：除零错误、内存错误等
        handleException(e);
        cerr << "建议：检查数据边界条件和计算逻辑" << endl;
    }
    catch (const std::bad_alloc& e) {
        // 内存分配失败
        cerr << "\n========== 严重错误 ==========" << endl;
        cerr << "内存分配失败！" << endl;
        cerr << "===============================" << endl;
    }
    catch (const std::exception& e) {
        // 其他标准异常
        handleException(e);
    }
    catch (...) {
        // 未知异常（所有异常的兜底捕获）
        cerr << "\n========== 未知错误 ==========" << endl;
        cerr << "发生了未知的严重错误！" << endl;
        cerr << "===============================" << endl;
    }

    cout << "程序已退出，感谢游玩！" << endl;
    return 0;
}