#pragma once

#include "Cuboid.h"

class Water
{
public:
    Water(const Cuboid& bounds, float strength, int numberOfPoints);

    void draw(double angle);

private:
    Cuboid bounds;
    float strength;
    int numberOfPoints;
};
