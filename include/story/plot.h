#ifndef PLOT_H
#define PLOT_H

// ================================================================
//  剧情模块 — 主线叙事（与 Dialogue.cpp 的对话玩法分离）
//  对话 → functions/Dialogue.h
//  叙事 → functions/plot.h
// ================================================================

// 游戏启动时调用
namespace pokemon {
void printOpeningQuote();   // 开篇名句
void printOpeningPlot();    // 长老开局叙事

// 遇怪前剧情（每只宝可梦遭遇前调用一次）
void printPlotBeforeMonster(const char* name);

// 攻略成功（好感度达标）后调用
void printPlotAfterBefriend(const char* name);

// 攻略失败（好感度不足，进战斗）后调用
void printPlotAfterDefeat(const char* name);

// 小Boss暗影守卫前调用
void printPlotBeforeShadowGuard();

// 最终Boss混沌龙前调用（玩家选A/B/C）
// 返回玩家选择的序号 1/2/3
int printPlotBeforeChaosDragon();

// 玩家在混沌龙战斗中倒下后调用
void printPlotLoseToChaosDragon();

// 混沌龙被击败后调用
// isBefriended: true = 感化结局，false = 击败结局
void printEndingPlot(bool isBefriended);

}  // namespace pokemon

#endif
