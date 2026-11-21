#pragma once
#include "gfx.h"
#include "Point.h"


class Cuboid
{
public:
    const Point  center;
    const float width, height, depth;
    const Point ns[6];

    Cuboid();

    Cuboid(float width, float height, float depth, Point center);

    Cuboid(float diameter, Point center);

    void draw() const;
};