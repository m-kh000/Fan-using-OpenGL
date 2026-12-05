#include "Helper.h"
#include <cmath>
#include <limits>

void Helper::drawCircleFacing(Point pivot, float radius, int face){

    glPushMatrix();
    glTranslated(pivot.x,pivot.y,pivot.z);
    glPointSize(5);
    glBegin(GL_POLYGON);
    glNormal3f(0,0,face);
        for(float i = 0 ; i < 2*M_PI ; i += 2*M_PI/20 ){
            glVertex3d(radius*cos(i),radius*sin(i),0);
        }

    glEnd();
    glPopMatrix();
}

void Helper::drawCircleFanFacing(Point pivot, float radius, float height){
    glPushMatrix();
    glTranslated(pivot.x,pivot.y,pivot.z);
    glBegin(GL_TRIANGLE_FAN);

    glVertex3d(0,0,height);
        for(float i = 0 ; i <= 2*M_PI + 2*M_PI/20 ; i += 2*M_PI/20 ){
            glNormal3f(radius*cos(i),radius*sin(i),0);
            glVertex3d(radius*cos(i),radius*sin(i),0);
        }


    glEnd();
    glPopMatrix();
}

void Helper::fillFace(const std::vector<Point>& points)
{
    if (points.size() < 3)
        return;

    float nx = 0.0f;
    float ny = 0.0f;
    float nz = 0.0f;

    for (std::size_t i = 0; i < points.size(); ++i)
    {
        const Point& current = points[i];
        const Point& next = points[(i + 1) % points.size()];

        nx += (current.y - next.y) * (current.z + next.z);
        ny += (current.z - next.z) * (current.x + next.x);
        nz += (current.x - next.x) * (current.y + next.y);
    }

    const float normalLength = std::sqrt(nx * nx + ny * ny + nz * nz);
    if (normalLength <= std::numeric_limits<float>::epsilon())
        return;

    nx /= normalLength;
    ny /= normalLength;
    nz /= normalLength;

    glNormal3f(nx, ny, nz);
    glBegin(GL_POLYGON);
    for (const Point& point : points)
        glVertex3f(point.x, point.y, point.z);
    glEnd();
}