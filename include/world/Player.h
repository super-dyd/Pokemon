#ifndef PLAYER_H
#define PLAYER_H

namespace pokemon {
class Pokemon;
class Backpack;

class Player
{
private:
    int curX;
    int curY;
    int startX;
    int startY;
    int index;
    static const int MAX_STEPS = 135;
    static int preX[MAX_STEPS];
    static int preY[MAX_STEPS];
    
    Pokemon* pokemon;
    Backpack* backpack;

public:
    Player(int x = 0, int y = 0);
    ~Player();
    int getX() const;
    int getY() const;
    int getIndex() const;
    void move(int step);
    void setIndex(int idx);  // 必遇事件回退坐标用
    bool isFinished() const;
    
    // 获取历史轨迹中的某步坐标（用于必遇事件检索）
    bool getPosAt(int idx, int& outX, int& outY) const;
    
    Pokemon* getPokemon() const;
    void setPokemon(Pokemon* poke);

    Backpack* getBackpack() const;
    void setBackpack(Backpack* bp);
};

}  // namespace pokemon

#endif
