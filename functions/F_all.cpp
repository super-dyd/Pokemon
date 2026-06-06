#include "F_all.h"
#include <iostream>
#include <cstdlib>

using namespace std;

bool oneRoundPlayer(Pokemon& atk, Pokemon& def)
{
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
    
    if (skill == nullptr)
    {
        cout << "该技能槽为空！" << endl;
        return false;
    }
    
    int damage = skill->getDamage();
    def.takeDamage(damage);
    
    cout << atk.getName() << " 使用了 " 
         << skill->getName() 
         << " 攻击了 " << def.getName() << endl;
    cout << "造成了 " << damage << " 点伤害！" << endl;
    
    return def.isDead();
}

bool oneRoundAI(Pokemon& atk, Pokemon& def)
{
    int x = rand() % 4;
    
    Skill* skill = atk.getSkill(x);
    
    while (skill == nullptr)
    {
        x = rand() % 4;
        skill = atk.getSkill(x);
    }
    
    int damage = skill->getDamage();
    def.takeDamage(damage);
    
    cout << atk.getName() << " 使用了 " 
         << skill->getName() 
         << " 攻击了 " << def.getName() << endl;
    cout << "造成了 " << damage << " 点伤害！" << endl;
    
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

    if (player.isDead())
        cout << "你输了！" << endl;
    else
        cout << "你赢了！" << endl;
}
