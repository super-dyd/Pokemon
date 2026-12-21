#ifndef BUFFEFFECT_H
#define BUFFEFFECT_H

#include <string>
using namespace std;

namespace pokemon {
class Pokemon;

// ==================== Buff效果抽象类 ====================
// 定义所有Buff效果的统一接口，实现业务逻辑与具体实现的解耦
class BuffEffect
{
public:
    virtual ~BuffEffect() = default;

    // 纯虚函数：回合开始时触发的效果
    virtual void onRoundStart(Pokemon* target) = 0;

    // 纯虚函数：效果名称
    virtual string getName() const = 0;

    // 纯虚函数：是否已过期
    virtual bool isExpired() const = 0;

    // 纯虚函数：清除效果
    virtual void clear(Pokemon* target) = 0;
};

// ==================== 增伤Buff ====================
class DamageBoostBuff : public BuffEffect
{
private:
    int boostValue;
    int remainingRounds;

public:
    DamageBoostBuff(int value, int rounds)
        : boostValue(value), remainingRounds(rounds) {}

    void onRoundStart(Pokemon* target) override;
    string getName() const override { return "力量增幅"; }
    bool isExpired() const override { return remainingRounds <= 0; }
    void clear(Pokemon* target) override;
};

// ==================== 护盾Buff ====================
class ShieldBuff : public BuffEffect
{
private:
    int reductionValue;
    int remainingRounds;

public:
    ShieldBuff(int value, int rounds)
        : reductionValue(value), remainingRounds(rounds) {}

    void onRoundStart(Pokemon* target) override;
    string getName() const override { return "防御罩"; }
    bool isExpired() const override { return remainingRounds <= 0; }
    void clear(Pokemon* target) override;
};

}  // namespace pokemon

#endif // BUFFEFFECT_H
