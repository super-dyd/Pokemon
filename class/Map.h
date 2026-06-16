#ifndef MAP_H
#define MAP_H

#include <iostream>
using namespace std;

class Map
{
private:
    static const int WIDTH = 15;
    static const int HEIGHT = 16;
    static int grid[HEIGHT][WIDTH];

public:
    Map();
    void print() const;
    void update(int x, int y, int value);
    const int* get() const;
    static int getWidth();
    static int getHeight();
};

#endif
