#include "system/F_all.h"
#include "entity/item.h"
#include "entity/Backpack.h"
#include "world/Player.h"
#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include <queue>

using namespace std;

// 使用queue实现战斗日志系统，记录战斗过程中的关键事件
namespace pokemon {
queue<string> battleLogQueue;

// 添加战斗日志
void addBattleLog(const string& log) {
    battleLogQueue.push(log);
}

// 输出所有战斗日志
void printBattleLogs() {
    cout << "\n===== 战斗日志 =====" << endl;
    while (!battleLogQueue.empty()) {
        cout << "[" << battleLogQueue.size() << "] " << battleLogQueue.front() << endl;
        battleLogQueue.pop();
    }
    cout << "=====================\n" << endl;
}

bool oneRoundPlayer(Pokemon& atk, Pokemon& def)
{
    cout << "----------------------------------------" << endl;
    cout << atk.getName() << " Lv" << atk.getLevel() << "   HP：" << atk.getHpBar() 
         << "  能量：" << atk.getEnergy() << "/" << atk.getMaxEnergy() << endl;
    cout << def.getName() << " Lv" << def.getLevel() << "   HP：" << def.getHpBar() << endl;
    cout << "----------------------------------------" << endl;
    
    cout << "请选择你的技能：" << endl;
    atk.displaySkills();
    
    int x;
    while (true)
    {
        cout << "请输入1-5的数字：";
        cin >> x;
        
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "输入无效，请输入数字！" << endl;
        }
        else if (x < 1 || x > 5)
        {
            cin.ignore(1000, '\n');
            cout << "输入无效，请输入1-5之间的数字！" << endl;
        }
        else
        {
            cin.ignore(1000, '\n');
            cout << endl;
            break;
        }
    }
    
    if (x == 5)
    {
        atk.useEnergyRecover();
        addBattleLog(atk.getName() + " 使用了能量回复");
        return def.isDead();
    }
    
    int skillIdx = x - 1;
    
    try {
        if (!atk.useSkill(skillIdx))
        {
            return false;
        }
        
        Skill* sk = atk.getSkill(skillIdx);
        if (sk && sk->getPower() > 0)
        {
            addBattleLog(atk.getName() + " 发动了【" + sk->getName() + "】");
            def.takeDamageFrom(&atk, skillIdx);
        }
        else if (sk)
        {
            addBattleLog(atk.getName() + " 使用了【" + sk->getName() + "】");
        }
    } catch (const std::out_of_range& e) {
        cout << "获取技能异常：" << e.what() << endl;
    } catch (const std::runtime_error& e) {
        cout << "伤害计算异常：" << e.what() << endl;
    }
    
    return def.isDead();
}

bool oneRoundAI(Pokemon& atk, Pokemon& def)
{
    if (atk.getEnergy() <= 5 && atk.getEnergy() < atk.getMaxEnergy())
    {
        cout << " " << atk.getName() << " 能量不足，使用能量回复！" << endl;
        atk.useEnergyRecover();
        addBattleLog(atk.getName() + " 使用了能量回复");
        return def.isDead();
    }

    int x = rand() % 4;
    int attempts = 0;

    while (attempts < 10)
    {
        try {
            if (atk.useSkill(x)) break;
        } catch (const std::out_of_range& e) {
            cout << "AI技能索引异常：" << e.what() << endl;
        }
        x = rand() % 4;
        attempts++;
    }

    if (attempts >= 10)
    {
        cout << " " << atk.getName() << " 能量耗尽，使用能量回复！" << endl;
        atk.useEnergyRecover();
        addBattleLog(atk.getName() + " 使用了能量回复");
        return def.isDead();
    }

    try {
        Skill* sk = atk.getSkill(x);
        if (sk && sk->getPower() > 0)
        {
            addBattleLog(atk.getName() + " 发动了【" + sk->getName() + "】");
            def.takeDamageFrom(&atk, x);
        }
        else if (sk)
        {
            addBattleLog(atk.getName() + " 使用了【" + sk->getName() + "】");
        }
    } catch (const std::out_of_range& e) {
        cout << "AI获取技能异常：" << e.what() << endl;
    } catch (const std::runtime_error& e) {
        cout << "伤害计算异常：" << e.what() << endl;
    }

    return def.isDead();
}

bool battle(Pokemon& player, Pokemon& ai, Backpack* backpack)
{
    cout << "===== 对战开始 =====" << endl;
    cout << "【你的宝可梦】" << player.getName() << " (" << player.getElement() << "属性)" << endl;
    cout << "【敌方宝可梦】" << ai.getName() << " (" << ai.getElement() << "属性)" << endl;
    cout << endl;

    // 应用属性瓶pending buff（如果有）
    StatBottle::applyPending(&player);
    StatBottle::applyPending(&ai);

    while (!player.isDead() && !ai.isDead())
    {
        player.onRoundStart();
        ai.onRoundStart();
        
        if (oneRoundPlayer(player, ai)) break;

        cout << endl;

        if (oneRoundAI(ai, player)) break;

        pause();
        cout << endl << endl;
    }

    // 战斗结束清理
    StatBottle::clearOnBattleEnd();
    StatBottle::onBattleEndIncrement();
    player.clearAllScales();
    ai.clearAllScales();
    player.unseal();
    ai.unseal();

    // 重置背包中所有道具的每战使用次数
    if (backpack)
    {
        backpack->resetAllBattleUses();
    }

    cout << endl << "===== 对战结束 =====" << endl;
    printBattleLogs();
    if (player.isDead())
    {
        cout << player.getName() << " 倒下了！" << endl;
        cout << "你输了！" << endl;
        return false;
    }
    else
    {
        cout << ai.getName() << " 倒下了！" << endl;
        cout << "你赢了！" << endl;
        gainExp(player, ai);
        return true;
    }
}

void gainExp(Pokemon& player, Pokemon& enemy)
{
    int enemyLevel = enemy.getLevel();
    int baseExp = enemyLevel * 100;

    int attrPower = (enemy.getBaseHp() + enemy.getBaseAtk() + 
                     enemy.getBaseDef() + enemy.getBaseSpeed()) / 4;

    double bossMultiplier = (enemyLevel >= 10) ? 2.0 : 1.0;

    int totalExp = static_cast<int>((baseExp + attrPower) * bossMultiplier);

    int oldLevel = player.getLevel();
    player.addExp(totalExp);
    int newLevel = player.getLevel();

    cout << "\n★ 获得 " << totalExp << " 点经验值！★" << endl;
    player.showExpBar();

    if (newLevel > oldLevel)
    {
        cout << "\n★★★ 升级了！Lv." << oldLevel << " → Lv." << newLevel << " ★★★" << endl;
        cout << player.getName() << " 变强了！" << endl;
    }
}

void pause()
{
    cout << "按回车键继续...";
    cin.get();
}

char gameMenu(Player& player, Backpack* backpack, Pokemon* pokemon)
{
    char choice;
    while (true)
    {
        cout << "\n===== 游戏菜单 =====" << endl;
        cout << "r - 前进（掷骰子）" << endl;
        cout << "b - 打开背包" << endl;
        cout << "c - 查看宝可梦" << endl;
        cout << "s - 调整技能" << endl;
        cout << "q - 退出游戏" << endl;
        cout << "---------------------" << endl;
        cout << "请输入指令：";
        
        cin >> choice;
        cin.ignore(1000, '\n');
        
        choice = (choice >= 'a' && choice <= 'z') ? (choice - 'a' + 'A') : choice;
        
        if (choice == 'R' || choice == 'B' || choice == 'C' || choice == 'S' || choice == 'Q')
            break;
        
        cout << "输入无效，请输入 r、b、c、s 或 q！" << endl << endl;
    }
    
    cout << endl;
    return choice;
}

void openBackpack(Backpack* backpack, Pokemon* target, UseScene scene)
{
    if (!backpack || backpack->isEmpty())
    {
        cout << "\n[背包] 背包空空如也~" << endl;
        pause();
        return;
    }

    while (true)
    {
        backpack->display();
        cout << "U - 使用道具" << endl;
        cout << "C - 关闭背包" << endl;
        cout << "---------------------------" << endl;

        char choice;
        while (true)
        {
            cout << "请选择：";
            cin >> choice;
            cin.ignore(1000, '\n');
            cout << endl;
            choice = (choice >= 'a' && choice <= 'z') ? (choice - 'a' + 'A') : choice;
            if (choice == 'U' || choice == 'C') break;
            cout << "输入无效，请输入 U 或 C！" << endl;
        }

        if (choice == 'C')
        {
            cout << "[背包] 已关闭。" << endl << endl;
            break;
        }

        // 使用道具
        int count = backpack->getCount();
        cout << "\n请输入道具编号 (0-" << count - 1 << ")，或其他取消：";
        string input;
        getline(cin, input);

        // 检查是否为数字
        bool isNumber = true;
        for (char c : input)
        {
            if (!isdigit(c)) { isNumber = false; break; }
        }
        if (!isNumber || input.empty())
        {
            cout << "[背包] 取消使用。" << endl << endl;
            continue;
        }

        int index = stoi(input);
        if (index < 0 || index >= count)
        {
            cout << "[背包] 编号无效，取消使用。" << endl;
            continue;
        }

        // 检查数量
        if (backpack->getItemCount(index) <= 0)
        {
            cout << "[背包] 该道具数量为0！" << endl;
            continue;
        }

        // 使用道具
        Item* item = backpack->getItem(index);
        cout << "\n使用 " << item->getName() << " ..." << endl;

        if (backpack->useItem(index, target, scene))
        {
            // 使用成功，减少数量
            backpack->removeOneItem(index);
            cout << "[背包] 使用成功！" << endl;
        }
        else
        {
            cout << "[背包] 使用失败（可能不满足使用条件）。" << endl;
        }

        pause();
    }
}

void replaceSkill(Pokemon* pokemon, Skill* newSkill)
{
    if (!pokemon || !newSkill)
        return;

    cout << "\n===== 技能替换 =====" << endl;
    cout << "新技能：" << newSkill->getName() << endl;
    cout << "  属性: " << newSkill->getElement() << " | 威力: " << newSkill->getDamage() 
         << " | 能量消耗: " << newSkill->getEnergyCost() << endl;
    if (!newSkill->getDescription().empty())
        cout << "  " << newSkill->getDescription() << endl;

    while (true)
    {
        int emptySlot = -1;
        for (int i = 0; i < 4; i++)
        {
            if (!pokemon->getSkill(i))
            {
                emptySlot = i;
                break;
            }
        }

        if (emptySlot != -1)
        {
            cout << "\n技能栏有空位，直接添加！" << endl;
            pokemon->replaceSkillInSlot(emptySlot, newSkill);
            return;
        }

        cout << "\n技能栏已满，当前技能：" << endl;
        for (int i = 0; i < 4; i++)
        {
            Skill* sk = pokemon->getSkill(i);
            if (sk)
                cout << " [" << i << "] " << sk->getName() << " - 威力:" << sk->getDamage() 
                     << " 属性:" << sk->getElement() << " 消耗:" << sk->getEnergyCost() << endl;
        }

        char choice;
        while (true)
        {
            cout << "\n是否替换现有技能？(Y/N)：";
            cin >> choice;
            cin.ignore(1000, '\n');
            cout << endl;
            choice = (choice >= 'a' && choice <= 'z') ? (choice - 'a' + 'A') : choice;
            if (choice == 'Y' || choice == 'N')
                break;
            cout << "输入无效，请输入 Y 或 N！" << endl;
        }

        if (choice == 'N')
        {
            delete newSkill;
            cout << "[技能] 已取消替换。" << endl;
            return;
        }

        while (true)
        {
            cout << "\n请输入要替换的技能编号 (0-3)，或输入其他退出：";
            string input;
            getline(cin, input);
            
            if (input.empty())
            {
                cout << "[技能] 已取消替换。" << endl;
                break;
            }

            bool isValid = true;
            int index = -1;
            try {
                index = stoi(input);
            }
            catch (...) {
                isValid = false;
            }

            if (!isValid || index < 0 || index >= 4 || !pokemon->getSkill(index))
            {
                cout << "[技能] 已取消替换。" << endl;
                break;
            }

            Skill* oldSkill = pokemon->getSkill(index);
            cout << "\n确定要把 [" << index << "] " << oldSkill->getName() 
                 << " 换成 " << newSkill->getName() << " 吗？(Y/N)：";
            cin >> choice;
            cin.ignore(1000, '\n');
            cout << endl;
            choice = (choice >= 'a' && choice <= 'z') ? (choice - 'a' + 'A') : choice;

            if (choice == 'Y')
            {
                pokemon->replaceSkillInSlot(index, newSkill);
                cout << "[技能] 替换成功！被替换的技能已移入技能队列。" << endl;
                return;
            }
            else
            {
                cout << "[技能] 已取消替换。" << endl;
            }
        }
    }
}

void adjustSkills(Pokemon* pokemon)
{
    if (!pokemon)
        return;

    while (true)
    {
        system("cls");
        cout << "\n===== 技能调整 =====" << endl;
        cout << "【出场技能】（按 Enter 直接使用）" << endl;
        for (int i = 0; i < 4; i++)
        {
            Skill* sk = pokemon->getSkill(i);
            if (sk)
                cout << " [" << i+1 << "] " << sk->getName() 
                     << " | 属性:" << sk->getElement() 
                     << " | 威力:" << sk->getDamage() 
                     << " | 消耗:" << sk->getEnergyCost() << endl;
            else
                cout << " [" << i+1 << "] 空" << endl;
        }
        cout << " [5] 能量回复（回复5点能量，消耗1回合）" << endl;

        const vector<Skill*>& queue = pokemon->getSkillQueue();
        cout << "\n【技能队列】" << endl;
        if (queue.empty())
        {
            cout << " 暂无备用技能" << endl;
        }
        else
        {
            for (int i = 0; i < (int)queue.size(); i++)
            {
                Skill* sk = queue[i];
                cout << " (" << i+1 << ") " << sk->getName() 
                     << " | 属性:" << sk->getElement() 
                     << " | 威力:" << sk->getDamage() 
                     << " | 消耗:" << sk->getEnergyCost() << endl;
            }
        }

        cout << "\n操作说明：" << endl;
        cout << "  输入替换指令：出场位置(1-4) + 空格 + 队列位置(1开始)" << endl;
        cout << "  例如：2 3 表示用队列第3个技能替换出场第2个" << endl;
        cout << "  输入 q 退出技能调整" << endl;

        cout << "\n请输入指令：";
        string input;
        getline(cin, input);

        if (input.empty() || input == "q" || input == "Q")
        {
            cout << "[技能] 退出技能调整。" << endl << endl;
            break;
        }

        size_t spacePos = input.find(' ');
        if (spacePos == string::npos)
        {
            cout << "[技能] 指令格式错误，请重新输入！" << endl;
            pause();
            continue;
        }

        string slotStr = input.substr(0, spacePos);
        string queueStr = input.substr(spacePos + 1);

        int slotIndex = -1, queueIndex = -1;
        try {
            slotIndex = stoi(slotStr);
            queueIndex = stoi(queueStr);
        }
        catch (...) {
            cout << "[技能] 输入无效，请输入数字！" << endl;
            pause();
            continue;
        }

        slotIndex--;
        queueIndex--;

        if (slotIndex < 0 || slotIndex >= 4)
        {
            cout << "[技能] 出场位置无效（应为1-4）！" << endl;
            pause();
            continue;
        }

        if (queueIndex < 0 || queueIndex >= (int)queue.size())
        {
            cout << "[技能] 队列位置无效！" << endl;
            pause();
            continue;
        }

        if (pokemon->swapSkill(slotIndex, queueIndex))
        {
            Skill* newSkill = pokemon->getSkill(slotIndex);
            cout << "[技能] 替换成功！" << endl;
            cout << "  出场技能[" << slotIndex+1 << "]：" << newSkill->getName() << endl;
        }
        else
        {
            cout << "[技能] 替换失败！" << endl;
        }

        pause();
    }
}
}  // namespace pokemon
