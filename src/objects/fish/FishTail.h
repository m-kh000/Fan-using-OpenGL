#pragma once

#include "../Point.h"

class FishTail
{
public:
    FishTail(float length, float width, float slit);

    void draw(Point p1, Point p2, float angle) const;

private:
    float length;
    float width;
    float slit;
};
