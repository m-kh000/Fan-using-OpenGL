#include <random>
#include "gfx.h"
#include "Cuboid.h"
#include "Point.h"
#include "include/Texture.h"

Cuboid::Cuboid()
    : center(Point(0, 0, 0.5)), rotZ(0), width(2), height(2), depth(2) {}

Cuboid::Cuboid(float width, float height, float depth, Point center)
    : center(center), rotZ(0), width(width), height(height), depth(depth) {}

Cuboid::Cuboid(float diameter, Point center)
    : center(center), rotZ(0), width(diameter), height(diameter), depth(diameter) {}

void Cuboid::translate(float dx, float dy, float dz)
{
    center.x += dx;
    center.y += dy;
    center.z += dz;
}

void Cuboid::rotateZ(float degrees)
{
    const float radians = degrees * static_cast<float>(M_PI) / 180.0f;
    const float cosine = std::cos(radians);
    const float sine = std::sin(radians);

    const float oldX = center.x;
    const float oldY = center.y;

    center.x = oldX * cosine - oldY * sine;
    center.y = oldX * sine + oldY * cosine;
    rotZ += degrees;
}

void Cuboid::draw(unsigned int woodTexture) const
{

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, woodTexture);

    glPushMatrix();
    glTranslatef(center.x, center.y, center.z);
    glRotatef(rotZ, 0.0f, 0.0f, 1.0f);

    const float x0 = -width / 2, x1 = width / 2;
    const float y0 = -height / 2, y1 = height / 2;
    const float z0 = -depth / 2, z1 = depth / 2;

    glBegin(GL_QUADS);

    glNormal3f(0, 0, 1);
    glTexCoord2d(0, 0);
    glVertex3f(x0, y0, z1);
    glTexCoord2d(width/std::max(width,height), 0);
    glVertex3f(x1, y0, z1);
    glTexCoord2d(width/std::max(width,height), height/std::max(width,height));
    glVertex3f(x1, y1, z1);
    glTexCoord2d(0, height/std::max(width,height));
    glVertex3f(x0, y1, z1);

    glNormal3f(0, 0, -1);
    glTexCoord2d(0, 0);
    glVertex3f(x1, y0, z0);
    glTexCoord2d(width/std::max(width,height), 0);
    glVertex3f(x0, y0, z0);
    glTexCoord2d(width/std::max(width,height), height/std::max(width,height));
    glVertex3f(x0, y1, z0);
    glTexCoord2d(0, height/std::max(width,height));
    glVertex3f(x1, y1, z0);

    glNormal3f(-1, 0, 0);
    glTexCoord2d(0, 0);
    glVertex3f(x0, y0, z0);
    glTexCoord2d(depth/std::max(height,depth), 0);
    glVertex3f(x0, y0, z1);
    glTexCoord2d(depth/std::max(height,depth), height/std::max(height,depth));
    glVertex3f(x0, y1, z1);
    glTexCoord2d(0, height/std::max(height,depth));
    glVertex3f(x0, y1, z0);

    glNormal3f(1, 0, 0);
    glTexCoord2d(0, 0);
    glVertex3f(x1, y0, z1);
    glTexCoord2d(depth/std::max(height,depth), 0);
    glVertex3f(x1, y0, z0);
    glTexCoord2d(depth/std::max(height,depth), height/std::max(height,depth));
    glVertex3f(x1, y1, z0);
    glTexCoord2d(0, height/std::max(height,depth));
    glVertex3f(x1, y1, z1);

    glNormal3f(0, 1, 0);
    glTexCoord2d(0, 0);
    glVertex3f(x0, y1, z1);
    glTexCoord2d(width/std::max(width,depth), 0);
    glVertex3f(x1, y1, z1);
    glTexCoord2d(width/std::max(width,depth), depth/std::max(width,depth));
    glVertex3f(x1, y1, z0);
    glTexCoord2d(0, depth/std::max(width,depth));
    glVertex3f(x0, y1, z0);

    glNormal3f(0, -1, 0);
    glTexCoord2d(0, 0);
    glVertex3f(x0, y0, z0);
    glTexCoord2d(width/std::max(width,depth), 0);
    glVertex3f(x1, y0, z0);
    glTexCoord2d(width/std::max(width,depth), depth/std::max(width,depth));
    glVertex3f(x1, y0, z1);
    glTexCoord2d(0, depth/std::max(width,depth));
    glVertex3f(x0, y0, z1);

    glEnd();
    glPopMatrix();

    glMatrixMode(GL_TEXTURE);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glPopAttrib();
    glDisable(GL_TEXTURE_2D);
}

static Point getRotatedPoint(const Cuboid &cuboid, float localX, float localY)
{
    const float radians = cuboid.rotZ * static_cast<float>(M_PI) / 180.0f;
    const float cosine = std::cos(radians);
    const float sine = std::sin(radians);

    return Point(
        cuboid.center.x + localX * cosine - localY * sine,
        cuboid.center.y + localX * sine + localY * cosine,
        cuboid.center.z + cuboid.depth / 2);
}

Point Cuboid::getTopLeftFacingVer()
{
    return getRotatedPoint(*this, -width / 2, height / 2);
}

Point Cuboid::getTopRightFacingVer()
{
    return getRotatedPoint(*this, width / 2, height / 2);
}

Point Cuboid::getMidLeftFacingVer(float ratio)
{
    ratio = std::max(std::min(ratio, 1.0f), 0.0f);
    return getRotatedPoint(*this, -width / 2, -height / 2 + height * ratio);
}

Point Cuboid::getMidRightFacingVer(float ratio)
{
    ratio = std::max(std::min(ratio, 1.0f), 0.0f);
    return getRotatedPoint(*this, width / 2, -height / 2 + height * ratio);
}