#include "Table.h"

#include <algorithm>
#include <cmath>
#include <memory>

Table::Table(const Cuboid& surface, float height)
    : surface(surface), height(std::max(0.0f, height))
{
}

void Table::draw(unsigned int woodTexture) const
{
    if (surface.height <= 0.0f || surface.width <= 0.0f || surface.depth <= 0.0f || height < 0)
    {
        return;
    }
    surface.draw(woodTexture);


    const float legWidth = std::min(surface.width, surface.depth )/6;
    const float legCenterY = surface.center.y - surface.height / 2.0f - height / 2.0f;

    auto legCenter = surface.getTopAngle1().copyPlus(legWidth/1.5, 0, -legWidth/1.5);
    legCenter.y = legCenterY;
    auto leg = std::make_unique<Cuboid>(legWidth, height, legWidth, legCenter);
    leg->draw(woodTexture);

    legCenter = surface.getTopAngle2().copyPlus(-legWidth/1.5, 0, -legWidth/1.5);
    legCenter.y = legCenterY;
    leg = std::make_unique<Cuboid>(legWidth, height, legWidth, legCenter);
    leg->draw(woodTexture);

    legCenter = surface.getTopAngle3().copyPlus(-legWidth/1.5, 0, legWidth/1.5);
    legCenter.y = legCenterY;
    leg = std::make_unique<Cuboid>(legWidth, height, legWidth, legCenter);
    leg->draw(woodTexture);

    legCenter = surface.getTopAngle4().copyPlus(legWidth/1.5, 0, legWidth/1.5);
    legCenter.y = legCenterY;
    leg = std::make_unique<Cuboid>(legWidth, height, legWidth, legCenter);
    leg->draw(woodTexture);
}