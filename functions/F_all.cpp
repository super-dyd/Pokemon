#include "F_all.h"
#include "../class/item.h"
#include "../class/Backpack.h"
#include "../class/Player.h"
#include <iostream>
#include <cstdlib>

using namespace std;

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
            break;
        }
    }
    
    if (x == 5)
    {
        atk.useEnergyRecover();
        return def.isDead();
    }
    
    int skillIdx = x - 1;
    
    if (!atk.useSkill(skillIdx))
    {
        return false;
    }
    
    if (atk.getSkill(skillIdx)->getPower() > 0)
    {
        def.takeDamageFrom(&atk, skillIdx);
    }
    
    return def.isDead();
}

bool oneRoundAI(Pokemon& atk, Pokemon& def)
{
    if (atk.getEnergy() <= 5 && atk.getEnergy() < atk.getMaxEnergy())
    {
        cout << " " << atk.getName() << " 能量不足，使用能量回复！" << endl;
        atk.useEnergyRecover();
        return def.isDead();
    }
    
    int x = rand() % 4;
    int attempts = 0;
    
    while (!atk.useSkill(x) && attempts < 10)
    {
        x = rand() % 4;
        attempts++;
    }
    
    if (attempts >= 10)
    {
        cout << " " << atk.getName() << " 能量耗尽，使用能量回复！" << endl;
        atk.useEnergyRecover();
        return def.isDead();
    }
    
    if (atk.getSkill(x)->getPower() > 0)
    {
        def.takeDamageFrom(&atk, x);
    }
    
    return def.isDead();
}

void battle(Pokemon& player, Pokemon& ai, Backpack* backpack)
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

        if (oneRoundAI(ai, player)) break;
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
    if (player.isDead())
    {
        cout << player.getName() << " 倒下了！" << endl;
        cout << "你输了！" << endl;
    }
    else
    {
        cout << ai.getName() << " 倒下了！" << endl;
        cout << "你赢了！" << endl;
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
        cout << "q - 退出游戏" << endl;
        cout << "---------------------" << endl;
        cout << "请输入指令：";
        
        cin >> choice;
        cin.ignore(1000, '\n');
        
        choice = (choice >= 'a' && choice <= 'z') ? (choice - 'a' + 'A') : choice;
        
        if (choice == 'R' || choice == 'B' || choice == 'C' || choice == 'Q')
            break;
        
        cout << "输入无效，请输入 r、b、c 或 q！" << endl;
    }
    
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
        cout << "\n========== 背包 ==========" << endl;
        backpack->display();
        cout << "==========================" << endl;
        cout << "U - 使用道具" << endl;
        cout << "C - 关闭背包" << endl;
        cout << "---------------------------" << endl;

        char choice;
        while (true)
        {
            cout << "请选择：";
            cin >> choice;
            cin.ignore(1000, '\n');
            choice = (choice >= 'a' && choice <= 'z') ? (choice - 'a' + 'A') : choice;
            if (choice == 'U' || choice == 'C') break;
            cout << "输入无效，请输入 U 或 C！" << endl;
        }

        if (choice == 'C')
        {
            cout << "[背包] 已关闭。" << endl;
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
            cout << "[背包] 取消使用。" << endl;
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
