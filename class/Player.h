#ifndef PLAYER_H
#define PLAYER_H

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

public:
    Player(int x = 0, int y = 0);
    int getX() const;
    int getY() const;
    void move(int step);
    bool isFinished() const;
};

#endif
