#pragma once

#include <vector>
#include "../Point.h"

class FishBody
{
public:
    FishBody(float width, const std::vector<Point> &shape, Point centerOfFin);

    void draw() const;

    Point getTailUpperPoint() const;
    Point getTailLowerPoint() const;
    Point getMouthPoint() const;
    Point getLeftFinCenter() const;
    Point getRightFinCenter() const;


private:
    Point centerOfFin, center = Point();
    float width;
    std::vector<Point> shape;

    Point tailUpperPoint;
    Point tailLowerPoint;


    void calculatePlacementPoints();
    void calculateCenter();
    std::vector<Point> generateSmallerShape() const;
};
