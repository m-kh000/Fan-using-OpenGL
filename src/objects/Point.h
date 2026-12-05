#pragma once
#include "../helpers/gfx.h"


class Point
{
public:
    float x, y, z;

    Point();

    Point(float x, float y, float z);

    Point copyPlus(float dx,float dy,float dz) const;

    static Point midPoint(const Point& first, const Point& second)
    {
        return Point((first.x + second.x) / 2.0f,
                     (first.y + second.y) / 2.0f,
                     (first.z + second.z) / 2.0f);
    }
};