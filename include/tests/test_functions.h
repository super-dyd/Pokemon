#ifndef TEST_FUNCTIONS_H
#define TEST_FUNCTIONS_H

#include "system/F_all.h"

// 道具系统测试
namespace pokemon {
void testItemSystem();

// 派生宝可梦三场战斗测试
void testDerivedMonsters();

// 技能替换功能测试
void testReplaceSkill(Pokemon* myPoke);

}  // namespace pokemon

#endif