#pragma once
#include "gfx.h"
#include "../objects/Point.h"

class Light
{
public:
    static GLfloat pos[];

    static void lightFirstInit();
    static void lightEnable();
    static void lightDisable();
    static void setLightPos(float x, float y, float z);
    static void setLightPosAway();
    static void semiGlossyMatInit();
    static void matteMatInit();
};