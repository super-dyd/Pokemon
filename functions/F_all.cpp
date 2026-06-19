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

char gameMenu(Player& player, Backpack* backpack)
{
    char choice;
    while (true)
    {
        cout << "\n===== 游戏菜单 =====" << endl;
        cout << "r - 前进（掷骰子）" << endl;
        cout << "b - 打开背包" << endl;
        cout << "q - 退出游戏" << endl;
        cout << "---------------------" << endl;
        cout << "请输入指令：";
        
        cin >> choice;
        cin.ignore(1000, '\n');
        
        choice = (choice >= 'a' && choice <= 'z') ? (choice - 'a' + 'A') : choice;
        
        if (choice == 'R' || choice == 'B' || choice == 'Q')
            break;
        
        cout << "输入无效，请输入 r、b 或 q！" << endl;
    }
    
    if (choice == 'B')
    {
        if (backpack)
        {
            cout << "\n===== 背包 =====" << endl;
            backpack->display();
        }
        else
        {
            cout << "\n[背包] 背包为空！" << endl;
        }
        pause();
    }
    
    return choice;
}
