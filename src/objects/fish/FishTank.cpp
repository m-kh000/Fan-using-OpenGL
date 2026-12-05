#include "FishTank.h"
#include "../Cuboid.h"

#include <algorithm>

FishTank::FishTank(float width, float height, float depth, const Point &center, float thickness, float alpha)
    : width(std::max(0.0f, width)),
      height(std::max(0.0f, height)),
      depth(std::max(0.0f, depth)),
      center(center),
      thickness(std::max(0.0f, thickness)),
      alpha(std::max(0.0f, std::min(1.0f, alpha))),
      glassColor(0.35f, 0.75f, 1.0f)
{
    this->thickness = std::min(this->thickness,            std::min(this->width / 2.0f,                     std::min(this->height,                              this->depth / 2.0f)));
}

void FishTank::draw() const
{
    // Left and right sides.
    Cuboid leftSide(thickness, height, depth, Point(center.x - width / 2.0f + thickness / 2.0f,       center.y, center.z));
    leftSide.draw(glassColor, alpha);

    Cuboid rightSide(thickness, height, depth,  Point(center.x + width / 2.0f - thickness / 2.0f,        center.y, center.z));
    rightSide.draw(glassColor, alpha);

    // Front and back panels sit between the side panels.
    const float panelWidth = width - 2.0f * thickness;

    Cuboid front(panelWidth, height, thickness, Point(center.x,    center.y,    center.z - depth / 2.0f + thickness / 2.0f));
    front.draw(glassColor, alpha);

    Cuboid back(panelWidth, height, thickness, Point(center.x,   center.y,   center.z + depth / 2.0f - thickness / 2.0f));
    back.draw(glassColor, alpha);

    // Bottom panel sits inside the four walls and touches their lower edges.
    Cuboid bottom(panelWidth,  thickness,  depth - 2.0f * thickness,  Point(center.x,     center.y - height / 2.0f + thickness / 2.0f,     center.z));
    bottom.draw(glassColor, alpha);
}
