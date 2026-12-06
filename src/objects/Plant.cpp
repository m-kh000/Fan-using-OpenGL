
#include "Plant.h"
#include "../helpers/Helper.h"
#include <cmath>
#include <algorithm>

unsigned int Plant::texture = 0;

Plant::Plant(
    float length,
    float width,
    float speed,
    float waveStrength,
    int numOfParts
): length(length),
      width(width),
      speed(speed),
      waveStrength(waveStrength),
    numOfParts(std::max(1, numOfParts))
{
}

float Plant::getZ(float t, double angle) const
{
    float phase = angle * speed + t * 2.0f * 3.14159265f;
    return waveStrength * t * std::cos(phase);
}

void Plant::setTexture(unsigned int t) const{
    texture = t;
}


void Plant::draw(double angle) const
{
    glPushAttrib(GL_ALL_ATTRIB_BITS);

    glDisable(GL_LIGHTING);
    glDisable(GL_CULL_FACE);
    glEnable(GL_TEXTURE_2D);

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LEQUAL);

    glColor3f(1.0f, 1.0f, 1.0f);

    const float depth = 0.4f;

    const float zFrontOffset = depth / 2.0f;
    const float zBackOffset = -depth / 2.0f;

    // Prevent division by zero when the leaf is extremely narrow.
    const float textureMax = std::max(length, width);

    const float frontU = width / textureMax;
    const float frontV = length / textureMax;

    const float sideMax = std::max(length, depth);
    const float sideU = depth / sideMax;
    const float sideV = length / sideMax;

    const float horizontalMax = std::max(width, depth);
    const float horizontalU = width / horizontalMax;
    const float horizontalV = depth / horizontalMax;

    // Bind the plant texture.
    if (texture != 0)
        glBindTexture(GL_TEXTURE_2D, texture);

    for (int i = 0; i < numOfParts; i++)
    {
        float t1 = (float)i / numOfParts;
        float t2 = (float)(i + 1) / numOfParts;

        float w1 = width * (1.0f - t1);
        float w2 = width * (1.0f - t2);

        float y1 = length * t1;
        float y2 = length * t2;

        float z1 = getZ(t1, angle);
        float z2 = getZ(t2, angle);

        // Four corners of the front surface.
        float frontZ1 = z1 + zFrontOffset;
        float frontZ2 = z2 + zFrontOffset;

        // Four corners of the back surface.
        float backZ1 = z1 + zBackOffset;
        float backZ2 = z2 + zBackOffset;

        // ---------------- FRONT ----------------

        glBegin(GL_QUADS);

        glNormal3f(0.0f, 0.0f, 1.0f);

        glTexCoord2f(frontU, frontV * t1);
        glVertex3f(-w1, y1, frontZ1);

        glTexCoord2f(0.0f, frontV * t1);
        glVertex3f(w1, y1, frontZ1);

        glTexCoord2f(0.0f, frontV * t2);
        glVertex3f(w2, y2, frontZ2);

        glTexCoord2f(frontU, frontV * t2);
        glVertex3f(-w2, y2, frontZ2);

        glEnd();

        // ---------------- BACK ----------------

        glBegin(GL_QUADS);

        glNormal3f(0.0f, 0.0f, -1.0f);

        glTexCoord2f(frontU, frontV * t1);
        glVertex3f(w1, y1, backZ1);

        glTexCoord2f(0.0f, frontV * t1);
        glVertex3f(-w1, y1, backZ1);

        glTexCoord2f(0.0f, frontV * t2);
        glVertex3f(-w2, y2, backZ2);

        glTexCoord2f(frontU, frontV * t2);
        glVertex3f(w2, y2, backZ2);

        glEnd();

        // ---------------- RIGHT EDGE ----------------

        glBegin(GL_QUADS);

        glNormal3f(1.0f, 0.0f, 0.0f);

        glTexCoord2f(sideU, sideV * t1);
        glVertex3f(w1, y1, backZ1);

        glTexCoord2f(0.0f, sideV * t1);
        glVertex3f(w1, y1, frontZ1);

        glTexCoord2f(0.0f, sideV * t2);
        glVertex3f(w2, y2, frontZ2);

        glTexCoord2f(sideU, sideV * t2);
        glVertex3f(w2, y2, backZ2);

        glEnd();

        // ---------------- LEFT EDGE ----------------

        glBegin(GL_QUADS);

        glNormal3f(-1.0f, 0.0f, 0.0f);

        glTexCoord2f(sideU, sideV * t1);
        glVertex3f(-w1, y1, frontZ1);

        glTexCoord2f(0.0f, sideV * t1);
        glVertex3f(-w1, y1, backZ1);

        glTexCoord2f(0.0f, sideV * t2);
        glVertex3f(-w2, y2, backZ2);

        glTexCoord2f(sideU, sideV * t2);
        glVertex3f(-w2, y2, frontZ2);

        glEnd();

        // ---------------- BOTTOM EDGE ----------------
        // Only draw this on the first section.

        if (i == 0)
        {
            glBegin(GL_QUADS);

            glNormal3f(0.0f, -1.0f, 0.0f);

            glTexCoord2f(horizontalU, horizontalV);
            glVertex3f(-w1, y1, backZ1);

            glTexCoord2f(0.0f, horizontalV);
            glVertex3f(w1, y1, backZ1);

            glTexCoord2f(0.0f, 0.0f);
            glVertex3f(w1, y1, frontZ1);

            glTexCoord2f(horizontalU, 0.0f);
            glVertex3f(-w1, y1, frontZ1);

            glEnd();
        }
    }

    glPopAttrib();
}
