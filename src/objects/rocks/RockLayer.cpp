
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
    // Random generator.
    std::random_device rd;
    std::mt19937 gen(rd());

    // Rock radius range.
    // Example: seed = 5 gives radii between 3 and 7.
    const float minRadius = radiusSeed*0.5;
    const float maxRadius = radiusSeed*1;

    std::uniform_real_distribution<float> radiusDist(
        minRadius,
        maxRadius
    );

    // Random gap between rocks.
    std::uniform_real_distribution<float> gapDist(minRadius-1, maxRadius-1);

    // Cuboid boundaries.
    const float minX = bounds.center.x - bounds.width / 2.0f;
    const float maxX = bounds.center.x + bounds.width / 2.0f;

    const float minZ = bounds.center.z - bounds.depth / 2.0f;
    const float maxZ = bounds.center.z + bounds.depth / 2.0f;

    // Top surface of the cuboid.
    const float groundY = bounds.center.y - bounds.height / 2.0f;

    // Start at the left side of the rectangular area.
    float currentZ = minZ;

    while (currentZ < maxZ)
    {
        std::vector<std::pair<float, float>> row;

        float currentX = minX;
        float rowMaxRadius = 0.0f;

        // ---------------- CREATE ROW ----------------

        while (currentX < maxX)
        {
            float radius = radiusDist(gen);

            // Check whether this rock fits inside the X boundary.
            if (currentX + 2.0f * radius > maxX)
                break;

            float x = currentX + radius;

            row.emplace_back(x, radius);

            rowMaxRadius = std::max(rowMaxRadius, radius);

            // Move to the next position.
            // The distance includes both radii and a random gap.
            currentX += 2.0f * radius + gapDist(gen);
        }

        // No more rocks can fit in this row.
        if (row.empty())
            break;

        // Place the row using its largest rock radius.
        float rowZ = currentZ + rowMaxRadius;

        // Check whether the entire row fits inside the Z boundary.
        if (rowZ + rowMaxRadius > maxZ)
            break;

        // ---------------- ADD ROCKS ----------------

        for (const auto& [x, radius] : row)
        {
            // Rock's vertical radius is 0.65 * radius.
            // This places its bottom exactly on the cuboid.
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

        // Move to the next row.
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
