#pragma once
#include "gfx.h"
#include "Point.h"


class Cuboid
{
public:
    Point center;
    float rotZ;
    const float width, height, depth;
    const Point ns[6];

    Cuboid();

    Cuboid(float width, float height, float depth, Point center);

    Cuboid(float diameter, Point center);

    void translate(float dx, float dy, float dz);
    void rotateZ(float degrees);

    Point getTopLeftFacingVer();
    Point getTopRightFacingVer();
    Point getMidLeftFacingVer(float ratio);
    Point getMidRightFacingVer(float ratio);

    void draw() const;
    void draw(unsigned int woodTexture) const;
};