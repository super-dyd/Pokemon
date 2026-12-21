#ifndef DIALOGUE_H
#define DIALOGUE_H

#include "entity/Pokemon.h"

// 出场剧情文本：打印敌方描述，让玩家猜测元素、调整技能栏
// 参数：敌方宝可梦引用
namespace pokemon {
void encounterIntro(const Pokemon& enemy);

// 对话主函数
// 参数：玩家宝可梦引用、敌方宝可梦引用
// 返回：true = 攻略成功（好感度>=8），false = 进入战斗
bool dialogue(Pokemon& player, Pokemon& enemy);

// 送礼阶段
// 参数：玩家宝可梦引用、敌方宝可梦引用、当前好感度
// 返回：更新后的好感度
int giftPhase(Pokemon& player, Pokemon& enemy, int favor);

// Boss出场剧情（无对话，直接进入战斗）
// 参数：Boss宝可梦引用
void bossIntro(const Pokemon& boss);

}  // namespace pokemon

#endif
