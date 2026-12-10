#include "Water.h"

#include <algorithm>
#include <cmath>
#include <vector>

Water::Water(const Cuboid& bounds, float strength, int numberOfPoints)
    : bounds(bounds),
      strength(std::max(0.0f, strength)),
      numberOfPoints(std::max(2, numberOfPoints))
{
}

void Water::draw(double angle)
{
    const Point leftFront = bounds.getTopAngle1();
    const Point rightFront = bounds.getTopAngle2();
    const Point rightBack = bounds.getTopAngle3();
    const Point leftBack = bounds.getTopAngle4();
    const float rotation = bounds.rotZ * static_cast<float>(M_PI) / 180.0f;
    const float bottomOffsetX = bounds.height * std::sin(rotation);
    const float bottomOffsetY = -bounds.height * std::cos(rotation);

    const Point bottomLeftFront = leftFront.copyPlus(bottomOffsetX, bottomOffsetY, 0.0f);
    const Point bottomRightFront = rightFront.copyPlus(bottomOffsetX, bottomOffsetY, 0.0f);
    const Point bottomRightBack = rightBack.copyPlus(bottomOffsetX, bottomOffsetY, 0.0f);
    const Point bottomLeftBack = leftBack.copyPlus(bottomOffsetX, bottomOffsetY, 0.0f);

    std::vector<Point> frontWave;
    std::vector<Point> backWave;
    frontWave.reserve(numberOfPoints);
    backWave.reserve(numberOfPoints);

    for (int i = 0; i < numberOfPoints; ++i)
    {
        const float t = static_cast<float>(i) / static_cast<float>(numberOfPoints - 1);
        const float wave = strength * std::cos(angle + t * 6.0f);
        frontWave.emplace_back(
            leftFront.x + (rightFront.x - leftFront.x) * t,
            leftFront.y + (rightFront.y - leftFront.y) * t + wave,
            leftFront.z + (rightFront.z - leftFront.z) * t);
        backWave.emplace_back(
            leftBack.x + (rightBack.x - leftBack.x) * t,
            leftBack.y + (rightBack.y - leftBack.y) * t + wave,
            leftBack.z + (rightBack.z - leftBack.z) * t);
    }

    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4f(0.15f, 0.55f, 0.85f, 0.2f);

    glBegin(GL_QUADS);

    for (int i = 0; i < numberOfPoints - 1; ++i)
    {
        glNormal3f(0.0f, 1.0f, 0.0f);
        glVertex3f(frontWave[i].x, frontWave[i].y, frontWave[i].z);
        glVertex3f(frontWave[i + 1].x, frontWave[i + 1].y, frontWave[i + 1].z);
        glVertex3f(backWave[i + 1].x, backWave[i + 1].y, backWave[i + 1].z);
        glVertex3f(backWave[i].x, backWave[i].y, backWave[i].z);
    }

    glEnd();

    glNormal3f(0.0f, 0.0f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex3f(bottomLeftFront.x, bottomLeftFront.y, bottomLeftFront.z);
    glVertex3f(bottomRightFront.x, bottomRightFront.y, bottomRightFront.z);
    for (auto point = frontWave.rbegin(); point != frontWave.rend(); ++point)
    {
        glVertex3f(point->x, point->y, point->z);
    }
    glEnd();

    glNormal3f(0.0f, 0.0f, -1.0f);
    glBegin(GL_POLYGON);
    glVertex3f(bottomRightBack.x, bottomRightBack.y, bottomRightBack.z);
    glVertex3f(bottomLeftBack.x, bottomLeftBack.y, bottomLeftBack.z);
    for (const Point& point : backWave)
    {
        glVertex3f(point.x, point.y, point.z);
    }
    glEnd();

    glNormal3f(-1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(bottomLeftBack.x, bottomLeftBack.y, bottomLeftBack.z);
    glVertex3f(bottomLeftFront.x, bottomLeftFront.y, bottomLeftFront.z);
    glVertex3f(frontWave.front().x, frontWave.front().y, frontWave.front().z);
    glVertex3f(backWave.front().x, backWave.front().y, backWave.front().z);
    glEnd();

    glNormal3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(bottomRightFront.x, bottomRightFront.y, bottomRightFront.z);
    glVertex3f(bottomRightBack.x, bottomRightBack.y, bottomRightBack.z);
    glVertex3f(backWave.back().x, backWave.back().y, backWave.back().z);
    glVertex3f(frontWave.back().x, frontWave.back().y, frontWave.back().z);
    glEnd();

    glNormal3f(0.0f, -1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex3f(bottomLeftFront.x, bottomLeftFront.y, bottomLeftFront.z);
    glVertex3f(bottomLeftBack.x, bottomLeftBack.y, bottomLeftBack.z);
    glVertex3f(bottomRightBack.x, bottomRightBack.y, bottomRightBack.z);
    glVertex3f(bottomRightFront.x, bottomRightFront.y, bottomRightFront.z);
    glEnd();

    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glPopAttrib();
}
