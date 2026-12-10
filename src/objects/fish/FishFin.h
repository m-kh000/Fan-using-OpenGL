#pragma once
#include "../Point.h"

class FishFin
{
public:
    FishFin(float length, float width, Point attachmentCenter);

    void draw(float angle) const;

private:
    float length;
    float width;
    Point attachmentCenter;
};
