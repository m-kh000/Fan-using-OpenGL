#pragma once

#include "Cuboid.h"

class Table
{
public:
    Table(const Cuboid& surface, float height);

    void draw(unsigned int woodTexture) const;

private:
    Cuboid surface;
    float height;
};