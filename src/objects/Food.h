#pragma once

#include "Point.h"

class Food
{
public:
    Point pos;
    float floor;
    bool eaten = false;

    Food();
    explicit Food(const Point& pos);
    Food(const Point& pos, float floor);

    void goDown();
    void draw(Point place, unsigned int texture);
};


