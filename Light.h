#pragma once
#include "gfx.h"
#include "Point.h"

class Light
{
public:
    static GLfloat pos[];

    static void lightInit();
    static void setLightPos(float x,float y, float z);
    static void setLightPos(Point p);
    static void drawLightSource();
    static void semiGlossyMatInit();
    static void matteMatInit();
};