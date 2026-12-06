#pragma once

#include "Cuboid.h"
#include "Bulb.h"

class Lamp
{
public:
    Lamp(const Point& firstMountPoint,
         const Point& secondMountPoint,
         float width,
         float depth,
         float orientationRadians = 0.0f);

    void draw() const;

private:
    Point armEndpoint;
    Point mountCenter;
    float mountLength;
    float width;
    float depth;
    float orientationRadians;
    float mountAngleDegrees;
    Cuboid mount;
    Cuboid arm;
    Bulb bulb;
};