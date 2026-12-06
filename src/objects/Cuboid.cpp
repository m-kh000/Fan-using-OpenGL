#include <random>
#include "../helpers/gfx.h"
#include "Cuboid.h"
#include "Point.h"
#include "../helpers/Color.h"
#include "../../include/Texture.h"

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

bool Cuboid::inside(const Point& p) const
{
    const float halfW = width / 2.0f;
    const float halfH = height / 2.0f;
    const float halfD = depth / 2.0f;
    return p.x >= center.x - halfW && p.x <= center.x + halfW &&
           p.y >= center.y - halfH && p.y <= center.y + halfH &&
           p.z >= center.z - halfD && p.z <= center.z + halfD;
}

void Cuboid::_draw() const
{
    glPushMatrix();
    glTranslatef(center.x, center.y, center.z);
    glRotatef(rotZ, 0.0f, 0.0f, 1.0f);

    const float x0 = -width / 2, x1 = width / 2;
    const float y0 = -height / 2, y1 = height / 2;
    const float z0 = -depth / 2, z1 = depth / 2;

    const float frontMax = std::max(width, height);
    const float frontU = width / frontMax;
    const float frontV = height / frontMax;
    const float sideMax = std::max(depth, height);
    const float sideU = depth / sideMax;
    const float sideV = height / sideMax;
    const float horizontalMax = std::max(width, depth);
    const float horizontalU = width / horizontalMax;
    const float horizontalV = depth / horizontalMax;

    glBegin(GL_QUADS);

    glNormal3f(0, 0, 1);
    glTexCoord2f(0, 0); glVertex3f(x0, y0, z1);
    glTexCoord2f(frontU, 0); glVertex3f(x1, y0, z1);
    glTexCoord2f(frontU, frontV); glVertex3f(x1, y1, z1);
    glTexCoord2f(0, frontV); glVertex3f(x0, y1, z1);

    glNormal3f(0, 0, -1);
    glTexCoord2f(0, 0); glVertex3f(x1, y0, z0);
    glTexCoord2f(frontU, 0); glVertex3f(x0, y0, z0);
    glTexCoord2f(frontU, frontV); glVertex3f(x0, y1, z0);
    glTexCoord2f(0, frontV); glVertex3f(x1, y1, z0);

    glNormal3f(-1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(x0, y0, z0);
    glTexCoord2f(sideU, 0); glVertex3f(x0, y0, z1);
    glTexCoord2f(sideU, sideV); glVertex3f(x0, y1, z1);
    glTexCoord2f(0, sideV); glVertex3f(x0, y1, z0);

    glNormal3f(1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(x1, y0, z1);
    glTexCoord2f(sideU, 0); glVertex3f(x1, y0, z0);
    glTexCoord2f(sideU, sideV); glVertex3f(x1, y1, z0);
    glTexCoord2f(0, sideV); glVertex3f(x1, y1, z1);

    glNormal3f(0, 1, 0);
    glTexCoord2f(0, 0); glVertex3f(x0, y1, z1);
    glTexCoord2f(horizontalU, 0); glVertex3f(x1, y1, z1);
    glTexCoord2f(horizontalU, horizontalV); glVertex3f(x1, y1, z0);
    glTexCoord2f(0, horizontalV); glVertex3f(x0, y1, z0);

    glNormal3f(0, -1, 0);
    glTexCoord2f(0, 0); glVertex3f(x0, y0, z0);
    glTexCoord2f(horizontalU, 0); glVertex3f(x1, y0, z0);
    glTexCoord2f(horizontalU, horizontalV); glVertex3f(x1, y0, z1);
    glTexCoord2f(0, horizontalV); glVertex3f(x0, y0, z1);

    glEnd();
    glPopMatrix();
}

void Cuboid::draw() const
{
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    glColor3f(1.0f, 1.0f, 1.0f);
    _draw();
}

void Cuboid::draw(const Color& color) const
{
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    glColor3f(color.r, color.g, color.b);
    _draw();
}

void Cuboid::draw(const Color& color, float alpha) const
{
    glDisable(GL_TEXTURE_2D);
    alpha = std::max(0.0f, std::min(1.0f, alpha));
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND);
    glColor4f(color.r, color.g, color.b, alpha);
    _draw();
    glDisable(GL_BLEND);
}

void Cuboid::draw(unsigned int woodTexture) const
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, woodTexture);
    glDisable(GL_BLEND);
    glColor3f(1.0f, 1.0f, 1.0f);
    _draw();
}

void Cuboid::drawSkybox(unsigned int front, unsigned int back, unsigned int left,
                        unsigned int right, unsigned int top, unsigned int bottom) const
{
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glDisable(GL_LIGHTING);
    glDisable(GL_CULL_FACE);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LEQUAL);
    glColor3f(1.0f, 1.0f, 1.0f);

    glPushMatrix();
    glTranslatef(center.x, center.y, center.z);
    glRotatef(rotZ, 0.0f, 0.0f, 1.0f);

    const float x0 = -width / 2, x1 = width / 2;
    const float y0 = -height / 2, y1 = height / 2;
    const float z0 = -depth / 2, z1 = depth / 2;

    const float frontMax = std::max(width, height);
    const float frontU = width / frontMax;
    const float frontV = height / frontMax;
    const float sideMax = std::max(depth, height);
    const float sideU = depth / sideMax;
    const float sideV = height / sideMax;
    const float horizontalMax = std::max(width, depth);
    const float horizontalU = depth / horizontalMax;
    const float horizontalV = width / horizontalMax;

    glBindTexture(GL_TEXTURE_2D, front);
    glBegin(GL_QUADS);
    glTexCoord2f(frontU, frontV); glVertex3f(x0, y0, z1);
    glTexCoord2f(0, frontV); glVertex3f(x1, y0, z1);
    glTexCoord2f(0, 0); glVertex3f(x1, y1, z1);
    glTexCoord2f(frontU, 0); glVertex3f(x0, y1, z1);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, back);
    glBegin(GL_QUADS);
    glTexCoord2f(frontU, frontV); glVertex3f(x1, y0, z0);
    glTexCoord2f(0, frontV); glVertex3f(x0, y0, z0);
    glTexCoord2f(0, 0); glVertex3f(x0, y1, z0);
    glTexCoord2f(frontU, 0); glVertex3f(x1, y1, z0);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, right);
    glBegin(GL_QUADS);
    glTexCoord2f(sideU, sideV); glVertex3f(x0, y0, z0);
    glTexCoord2f(0, sideV); glVertex3f(x0, y0, z1);
    glTexCoord2f(0, 0); glVertex3f(x0, y1, z1);
    glTexCoord2f(sideU, 0); glVertex3f(x0, y1, z0);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, left);
    glBegin(GL_QUADS);
    glTexCoord2f(sideU, sideV); glVertex3f(x1, y0, z1);
    glTexCoord2f(0, sideV); glVertex3f(x1, y0, z0);
    glTexCoord2f(0, 0); glVertex3f(x1, y1, z0);
    glTexCoord2f(sideU, 0); glVertex3f(x1, y1, z1);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, top);
    glBegin(GL_QUADS);
    glTexCoord2f(horizontalU, 0); glVertex3f(x0, y1, z1);
    glTexCoord2f(horizontalU, horizontalV); glVertex3f(x1, y1, z1);
    glTexCoord2f(0, horizontalV); glVertex3f(x1, y1, z0);
    glTexCoord2f(0, 0); glVertex3f(x0, y1, z0);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, bottom);
    glBegin(GL_QUADS);
    glTexCoord2f(horizontalU, horizontalV); glVertex3f(x0, y0, z0);
    glTexCoord2f(0, horizontalV); glVertex3f(x1, y0, z0);
    glTexCoord2f(0, 0); glVertex3f(x1, y0, z1);
    glTexCoord2f(horizontalU, 0); glVertex3f(x0, y0, z1);
    glEnd();

    glPopMatrix();
    glPopAttrib();
}

static Point getRotatedPoint(const Cuboid &cuboid, float localX, float localY, float localZ)
{
    const float radians = cuboid.rotZ * static_cast<float>(M_PI) / 180.0f;
    const float cosine = std::cos(radians);
    const float sine = std::sin(radians);

    return Point(
        cuboid.center.x + localX * cosine - localY * sine,
        cuboid.center.y + localX * sine + localY * cosine,
        cuboid.center.z + localZ);
}

Point Cuboid::getTopLeftFacingVer()
{
    return getRotatedPoint(*this, -width / 2, height / 2, depth / 2);
}

Point Cuboid::getTopRightFacingVer()
{
    return getRotatedPoint(*this, width / 2, height / 2, depth / 2);
}

Point Cuboid::getTopAngle1() const
{
    return getRotatedPoint(*this, -width / 2, height / 2, depth / 2);
}

Point Cuboid::getTopAngle2() const
{
    return getRotatedPoint(*this, width / 2, height / 2, depth / 2);
}

Point Cuboid::getTopAngle3() const
{
    return getRotatedPoint(*this, width / 2, height / 2, -depth / 2);
}

Point Cuboid::getTopAngle4() const
{
    return getRotatedPoint(*this, -width / 2, height / 2, -depth / 2);
}

Point Cuboid::getMidLeftFacingVer(float ratio)
{
    ratio = std::max(std::min(ratio, 1.0f), 0.0f);
    return getRotatedPoint(*this, -width / 2, -height / 2 + height * ratio, depth / 2);
}

Point Cuboid::getMidRightFacingVer(float ratio)
{
    ratio = std::max(std::min(ratio, 1.0f), 0.0f);
    return getRotatedPoint(*this, width / 2, -height / 2 + height * ratio, depth / 2);
}