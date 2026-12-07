#pragma once
#include "gfx.h"
#include "../objects/Point.h"

class Light
{
public:
    // GLfloat pos[];

    void lightFirstInit();
    void lightEnable();
    void lightDisable();
    static void setLightPos(float x, float y, float z);
    void setMainLightPos(float x, float y, float z);
    void setLightPosAway();
    void semiGlossyMatInit();
    void matteMatInit();
    void setLightColor(float r, float g, float b);
};