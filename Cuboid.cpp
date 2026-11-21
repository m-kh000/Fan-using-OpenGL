#include "Cuboid.h"
#include "Point.h"

Cuboid::Cuboid()
    : center(Point(0,0,0.5)), width(2), height(2), depth(2){}

Cuboid::Cuboid(float width, float height, float depth, Point center)
    : center(center), width(width), height(height), depth(depth){}

Cuboid::Cuboid(float diameter, Point center)
    : center(center), width(diameter), height(diameter), depth(diameter){}

void Cuboid::draw() const
{
    const float x0 = center.x - width  / 2, x1 = center.x + width  / 2;
    const float y0 = center.y - height / 2, y1 = center.y + height / 2;
    const float z0 = center.z - depth  / 2, z1 = center.z + depth  / 2;

    glBegin(GL_QUADS);
    glColor3f(0.6,0.5,0.3);
    // front 
    glNormal3f(0,0,1);
    glVertex3f(x0, y0, z1); glVertex3f(x1, y0, z1);
    glVertex3f(x1, y1, z1); glVertex3f(x0, y1, z1);

    // back 
    glNormal3f(0,0,-1);
    glVertex3f(x1, y0, z0); glVertex3f(x0, y0, z0);
    glVertex3f(x0, y1, z0); glVertex3f(x1, y1, z0);

    // left 
    glNormal3f(-1,0,0);
    glVertex3f(x0, y0, z0); glVertex3f(x0, y0, z1);
    glVertex3f(x0, y1, z1); glVertex3f(x0, y1, z0);

    // right 
    glNormal3f(1,0,0);
    glVertex3f(x1, y0, z1); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y1, z0); glVertex3f(x1, y1, z1);

    // top
    glNormal3f(0,1,0);
    glVertex3f(x0, y1, z1); glVertex3f(x1, y1, z1);
    glVertex3f(x1, y1, z0); glVertex3f(x0, y1, z0);

    // bottom 
    glNormal3f(0,-1,0);
    glVertex3f(x0, y0, z0); glVertex3f(x1, y0, z0);
    glVertex3f(x1, y0, z1); glVertex3f(x0, y0, z1);

    glEnd();
}