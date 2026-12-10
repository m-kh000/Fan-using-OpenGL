#include "Lamp.h"

#include <algorithm>
#include <cmath>

namespace
{
    constexpr float radiansToDegrees = 180.0f / 3.14159265358979323846f;
}

Lamp::Lamp(const Point &firstMountPoint,
           const Point &secondMountPoint,
           float width,
           float depth,
           float orientationRadians)
    : armEndpoint(secondMountPoint),
      mountCenter(Point::midPoint(firstMountPoint, secondMountPoint).copyPlus(0, 1, cos(orientationRadians) * ((std::max(depth, 0.1f) / 2) + 0.01))),
      mountLength(secondMountPoint.y - firstMountPoint.y + 2),
      width(std::max(width, 0.1f)),
      depth(std::max(depth, 0.1f)),
      orientationRadians(orientationRadians),
      mountAngleDegrees(30),
      mount(this->width, mountLength, this->depth, mountCenter),
      arm(this->width, this->depth, 5.0f, Point()),
      bulb(this->width * 0.5f)
{
}

void Lamp::draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glDisable(GL_TEXTURE_2D);

    mount.draw(Color(0.22f, 0.24f, 0.27f));

    glPushMatrix();
    glTranslatef(armEndpoint.x, armEndpoint.y + 1 + 2.5 * cos(M_PI / 6), armEndpoint.z - 2.5 * sin(M_PI / 6) * cos(orientationRadians));
    glRotatef(orientationRadians * radiansToDegrees, 0.0f, 1.0f, 0.0f);
    glRotatef(30.0f, 1.0f, 0.0f, 0.0f);
    arm.draw(Color(0.28f, 0.30f, 0.33f));
    bulb.draw();
    glPopMatrix();
}