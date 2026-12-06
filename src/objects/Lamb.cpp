#include "Lamb.h"

#include "Cuboid.h"
#include "../helpers/Color.h"

Lamb::Lamb(float size)
    : size(size > 0.0f ? size : 0.1f)
{
}

void Lamb::draw() const
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glDisable(GL_TEXTURE_2D);

    Cuboid shade(size * 1.8f, size * 0.45f, size * 1.5f,
                 Point(0.0f, size * 0.25f, 0.0f));
    shade.draw(Color(0.18f, 0.20f, 0.22f));

    glPushMatrix();
    glTranslatef(0.0f, -size * 0.05f, 0.0f);
    glColor3f(1.0f, 0.88f, 0.48f);
    GLUquadric* bulb = gluNewQuadric();
    if (bulb)
    {
        gluSphere(bulb, size * 0.38f, 16, 12);
        gluDeleteQuadric(bulb);
    }
    glPopMatrix();

    glPopAttrib();
}