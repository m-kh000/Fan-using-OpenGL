#include "Lamp.h"

#include <algorithm>
#include <cmath>

namespace
{
    constexpr float radiansToDegrees = 180.0f / 3.14159265358979323846f;
}

Lamp::Lamp(const Point& firstMountPoint,
           const Point& secondMountPoint,
           float width,
           float depth,
           float armLength,
           float orientationRadians)
    : mountCenter(Point::midPoint(firstMountPoint, secondMountPoint)),
      mountLength(std::sqrt(
          (secondMountPoint.x - firstMountPoint.x) * (secondMountPoint.x - firstMountPoint.x) +
          (secondMountPoint.y - firstMountPoint.y) * (secondMountPoint.y - firstMountPoint.y) +
          (secondMountPoint.z - firstMountPoint.z) * (secondMountPoint.z - firstMountPoint.z))),
      width(std::max(width, 0.1f)),
      depth(std::max(depth, 0.1f)),
      armLength(std::max(armLength, 0.1f)),
      orientationRadians(orientationRadians),
      mountAngleDegrees(std::atan2(secondMountPoint.y - firstMountPoint.y,
                                   secondMountPoint.x - firstMountPoint.x) * radiansToDegrees),
      mount(mountLength, this->width, this->depth, Point()),
      arm(this->width * 0.65f, this->width * 0.65f, this->armLength, Point()),
      lamb(this->width * 1.4f)
{
}

void Lamp::draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glDisable(GL_TEXTURE_2D);

    glPushMatrix();
    glTranslatef(mountCenter.x, mountCenter.y, mountCenter.z);

    glPushMatrix();
    glRotatef(mountAngleDegrees, 0.0f, 0.0f, 1.0f);
    mount.draw(Color(0.22f, 0.24f, 0.27f));
    glPopMatrix();

    glRotatef(orientationRadians * radiansToDegrees, 0.0f, 1.0f, 0.0f);
    glTranslatef(0.0f, 0.0f, -depth / 2.0f);
    glRotatef(-30.0f, 1.0f, 0.0f, 0.0f);

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -armLength / 2.0f);
    arm.draw(Color(0.28f, 0.30f, 0.33f));
    glPopMatrix();

    glTranslatef(0.0f, 0.0f, -armLength);
    lamb.draw();

    glPopMatrix();
    glPopAttrib();
}