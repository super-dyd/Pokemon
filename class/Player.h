#ifndef PLAYER_H
#define PLAYER_H

class Pokemon;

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

public:
    Player(int x = 0, int y = 0);
    ~Player();
    int getX() const;
    int getY() const;
    void move(int step);
    bool isFinished() const;
    
    Pokemon* getPokemon() const;
    void setPokemon(Pokemon* poke);
};

#endif
