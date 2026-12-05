#pragma once

#include "../Point.h"
#include "../../helpers/Color.h"

class FishTank
{
public:
    FishTank(float width, float height, float depth,
             const Point& center, float thickness, float alpha);

    void draw() const;

private:
    float width;
    float height;
    float depth;
    Point center;
    float thickness;
    float alpha;
    Color glassColor;
};
