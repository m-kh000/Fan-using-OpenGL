#pragma once
#include "gfx.h"
#include "../objects/Point.h"
#include <vector>

class Helper
{
public:
    static void drawCircleFacing(Point pivot, float radius, int face);
    static void drawCircleFanFacing(Point pivot, float radius, float height);
    static void fillFace(const std::vector<Point>& points);
};