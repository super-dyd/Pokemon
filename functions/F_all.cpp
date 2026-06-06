#include "F_all.h"
#include <iostream>
#include <cstdlib>

using namespace std;

bool oneRoundPlayer(Pokemon& atk, Pokemon& def)
{
    cout << "----------------------------------------" << endl;
    cout << atk.getName() << " Lv" << atk.getLevel() << "   HP：" << atk.getHpBar() << endl;
    cout << def.getName() << " Lv" << def.getLevel() << "   HP：" << def.getHpBar() << endl;
    cout << "----------------------------------------" << endl;
    
    cout << "请选择你的技能：" << endl;
    atk.displaySkills();
    
    int x;
    while (true)
    {
        cout << "请输入1-4的数字：";
        cin >> x;
        
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "输入无效，请输入数字！" << endl;
        }
        else if (x < 1 || x > 4)
        {
            cin.ignore(1000, '\n');
            cout << "输入无效，请输入1-4之间的数字！" << endl;
        }
        else
        {
            cin.ignore(1000, '\n');
            break;
        }
    }
    
    Skill* skill = atk.getSkill(x - 1);
    
    int damage = skill->getDamage();
    int hpBefore = def.getHp();
    def.takeDamage(damage);
    int actualDamage = hpBefore - def.getHp();
    
    cout << atk.getName() << " 使用了 " << skill->getName();
    
    if (damage == 0)
    {
        cout << "！" << endl;
    }
    else
    {
        cout << " 攻击了 " << def.getName() << endl;
        cout << "造成了 " << actualDamage << " 点伤害！" << endl;
    }
    
    return def.isDead();
}

bool oneRoundAI(Pokemon& atk, Pokemon& def)
{
    int x = rand() % 4;
    Skill* skill = atk.getSkill(x);
    
    int damage = skill->getDamage();
    int hpBefore = def.getHp();
    def.takeDamage(damage);
    int actualDamage = hpBefore - def.getHp();
    
    cout << atk.getName() << " 使用了 " << skill->getName();
    
    if (damage == 0)
    {
        cout << "！" << endl;
    }
    else
    {
        cout << " 攻击了 " << def.getName() << endl;
        cout << "造成了 " << actualDamage << " 点伤害！" << endl;
    }
    
    return def.isDead();
}

void battle(Pokemon& player, Pokemon& ai)
{
    cout << "===== 对战开始 =====" << endl;

    while (!player.isDead() && !ai.isDead())
    {
        if (oneRoundPlayer(player, ai)) break;

        if (oneRoundAI(ai, player)) break;
    }

    cout << "===== 对战结束 =====" << endl;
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
