#include "Bulb.h"
#include "../helpers/Light.h"
#include "Cuboid.h"
#include "../helpers/Color.h"

Bulb::Bulb(float size)
    : size(size > 0.0f ? size : 0.1f)
{
}

void Bulb::draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glDisable(GL_TEXTURE_2D);
    glColor3f(1,1,1);

    glPushMatrix();
    GLUquadric* bulb = gluNewQuadric();

        Light::setLightPos(0.0f, -size/2, 0);
    if (bulb)
    {
        gluSphere(bulb, size * 0.38f, 16, 12);
        gluDeleteQuadric(bulb);
    }
    glPopMatrix();

    glPopAttrib();
}