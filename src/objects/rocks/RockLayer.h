
#pragma once

#include <vector>

#include "Rock.h"
#include "../Cuboid.h"

class RockLayer
{
public:
    RockLayer(
        const Cuboid& bounds,
        float radiusSeed,
        int smoothness = 3
    );

    void draw(unsigned int texture) const;

private:
    std::vector<Rock> rocks;
};
