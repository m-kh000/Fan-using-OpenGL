#pragma once
#include "../helpers/gfx.h"
#include "Point.h"
#include "../helpers/Color.h"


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
    Point getTopAngle1() const;
    Point getTopAngle2() const;
    Point getTopAngle3() const;
    Point getTopAngle4() const;
    Point getMidLeftFacingVer(float ratio);
    Point getMidRightFacingVer(float ratio);
    bool inside(const Point& p) const;

    void draw() const;
    void draw(const Color& color) const;
    void draw(const Color& color, float alpha) const;
    void draw(unsigned int woodTexture) const;
    void drawSkybox(unsigned int front, unsigned int back, unsigned int left,
                    unsigned int right, unsigned int top, unsigned int bottom) const;

private:
    void _draw() const;
};