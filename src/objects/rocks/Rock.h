
#pragma once

#include <vector>
#include "../Point.h"

class Rock
{
public:
    Rock(float radius, const Point& center, int smoothness = 10);

    void draw() const;

private:
    float radius;
    float height;
    Point center;

    int slices;
    int stacks;

    // Calculate a normal and draw a polygon using Newell's method.
    static void drawFace(const std::vector<Point>& points);
};
