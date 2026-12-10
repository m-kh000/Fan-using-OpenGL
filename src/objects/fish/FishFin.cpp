#include "FishFin.h"

#include <algorithm>
#include <cmath>

#include "../../helpers/gfx.h"

FishFin::FishFin(float length, float width, Point attachmentCenter)
    : length(length), width(width), attachmentCenter(attachmentCenter)
{
}

void FishFin::draw(float angle) const
{
    const float side = attachmentCenter.z <= 0.0f ? 1.0f : -1.0f;
    const float hingeHalfWidth = width / 6;

    glPushMatrix();
    glTranslatef(attachmentCenter.x, attachmentCenter.y, attachmentCenter.z);
    glRotatef(side * angle, 0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1 , 0.0f);
    glVertex3f( 0.0f,-hingeHalfWidth, 0.0f);
    glVertex3f( 0.0f,hingeHalfWidth, 0.0f);
    glVertex3f(length, width/2,0);
    glVertex3f(length, -width/2,0 );
    glEnd();
    glPopMatrix();
}
