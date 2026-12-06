#pragma once

#include "Cuboid.h"
#include "Lamb.h"

class Lamp
{
public:
    Lamp(const Point& firstMountPoint,
         const Point& secondMountPoint,
         float width,
         float depth,
         float armLength,
         float orientationRadians = 0.0f);

    void draw() const;

private:
    Point mountCenter;
    float mountLength;
    float width;
    float depth;
    float armLength;
    float orientationRadians;
    float mountAngleDegrees;
    Cuboid mount;
    Cuboid arm;
    Lamb lamb;
};