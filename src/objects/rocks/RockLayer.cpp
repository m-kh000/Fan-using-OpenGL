
#include "RockLayer.h"

#include <random>
#include <algorithm>
#include <utility>

RockLayer::RockLayer(
    const Cuboid& bounds,
    float radiusSeed,
    int smoothness
)
{
    std::random_device rd;
    std::mt19937 gen(rd());

    const float minRadius = radiusSeed*0.5;
    const float maxRadius = radiusSeed*1;

    std::uniform_real_distribution<float> radiusDist(
        minRadius,
        maxRadius
    );

    std::uniform_real_distribution<float> gapDist(minRadius-1, maxRadius-1);

    const float minX = bounds.center.x - bounds.width / 2.0f;
    const float maxX = bounds.center.x + bounds.width / 2.0f;

    const float minZ = bounds.center.z - bounds.depth / 2.0f;
    const float maxZ = bounds.center.z + bounds.depth / 2.0f;

    const float groundY = bounds.center.y - bounds.height / 2.0f;

    float currentZ = minZ;

    while (currentZ < maxZ)
    {
        std::vector<std::pair<float, float>> row;

        float currentX = minX;
        float rowMaxRadius = 0.0f;


        while (currentX < maxX)
        {
            float radius = radiusDist(gen);

            if (currentX + 2.0f * radius > maxX)
                break;

            float x = currentX + radius;

            row.emplace_back(x, radius);

            rowMaxRadius = std::max(rowMaxRadius, radius);

            currentX += 2.0f * radius + gapDist(gen);
        }

        if (row.empty())
            break;

        float rowZ = currentZ + rowMaxRadius;

        if (rowZ + rowMaxRadius > maxZ)
            break;


        for (const auto& [x, radius] : row)
        {
            float rockHeight = radius * 0.65f;

            Point rockCenter(
                x,
                groundY + rockHeight,
                rowZ
            );

            rocks.emplace_back(
                radius,
                rockCenter,
                smoothness
            );
        }

        currentZ += 2.0f * rowMaxRadius + gapDist(gen);
    }
}

void RockLayer::draw(unsigned int texture) const
{
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexCoord2f(0.309f, 0.5f);

    for (const Rock& rock : rocks)
        rock.draw();

    glPopAttrib();
}
