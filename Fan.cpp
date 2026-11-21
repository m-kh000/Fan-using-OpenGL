#include "Fan.h"
#include "Helper.h"
#include "Cuboid.h"

Fan::Fan() : pivotFront(Point(0, 0, -1)), depthOfPetal(0.05), numOfPetals(12), openningAngle(140), maxOpenning(140), center(Point(0, 1, -1)), petalLength(10), petalWidth(0.3), fabricCutRadius(4) {}
Fan::Fan(Point pivot) : pivotFront(pivot), depthOfPetal(0.05), numOfPetals(12), openningAngle(140), maxOpenning(140), center(Point(0, 1, -1)), petalLength(10), petalWidth(0.3), fabricCutRadius(4)  {}

void Fan::drawHandle()
{
}

void Fan::drawPivot()
{
    Helper::drawCircleFacing(pivotFront, 0.1);
    Helper::drawCircleFacing(Point(pivotFront.x, pivotFront.y, pivotFront.z - depthOfPetal * (2 + numOfPetals)), 0.1);
}

void Fan::drawPetals()
{
    Cuboid petal = Cuboid(petalWidth, petalLength, depthOfPetal, Point(pivotFront.x, pivotFront.y + 4, pivotFront.z - 0.1));
    petal.draw();
    glPushMatrix();
    float maxBetweenTwoPetals = maxOpenning / (numOfPetals - 1);
    float openedTilNow = 0, remaining = maxBetweenTwoPetals;

    for (int i = 0; i < numOfPetals - 1; i++)
    {
        if (openedTilNow + remaining > openningAngle)
        {
            remaining = openningAngle - openedTilNow;
            openedTilNow = openningAngle;
        }
        else
        {
            openedTilNow += remaining;
        }
        glTranslated(0, 0, -depthOfPetal);
        glRotated(remaining, 0, 0, 1);
        petal.draw();
    }

    glPopMatrix();
}

void Fan::drawSurface()
{
    Cuboid petal = Cuboid(petalWidth, petalLength, depthOfPetal, Point(pivotFront.x, pivotFront.y + 4, pivotFront.z - 0.1));
    glBegin(GL_QUAD_STRIP);
    
    float maxBetweenTwoPetals = maxOpenning / (numOfPetals - 1);
    float openedTilNow = 0, remaining = maxBetweenTwoPetals;

    glNormal3f(0,0,1);
        Point p = petal.getTopRightFacingVer();
        glVertex3d(p.x,p.y,p.z+0.05);
        Point p2 = petal.getMidRightFacingVer(fabricCutRadius/petalLength);
        glVertex3d(p2.x,p2.y,p2.z+0.05);
        Point p3 = petal.getTopLeftFacingVer();
        glVertex3d(p3.x,p3.y,p3.z+0.05);
        Point p4 = petal.getMidLeftFacingVer(fabricCutRadius/petalLength);
        glVertex3d(p4.x,p4.y,p4.z+0.05);

    for (int i = 0; i < numOfPetals - 1; i++)
    {
        if (openedTilNow + remaining > openningAngle)
        {
            remaining = openningAngle - openedTilNow;
            openedTilNow = openningAngle;
        }
        else
        {
            openedTilNow += remaining;
        }
        petal.translate(0, 0, -depthOfPetal);
        petal.rotateZ(remaining);
    glNormal3f(-0.5,0,0.5);
        Point p = petal.getTopRightFacingVer();
        glVertex3d(p.x,p.y,p.z+0.05);
        Point p2 = petal.getMidRightFacingVer(fabricCutRadius/petalLength);
        glVertex3d(p2.x,p2.y,p2.z+0.05);
    glNormal3f(0,0,1);
        Point p3 = petal.getTopLeftFacingVer();
        glVertex3d(p3.x,p3.y,p3.z+0.05);
        Point p4 = petal.getMidLeftFacingVer(fabricCutRadius/petalLength);
        glVertex3d(p4.x,p4.y,p4.z+0.05);
        
    }
    glEnd();
}

void Fan::draw()
{
    // drawPivot();
    drawPetals();
    drawSurface();
}

void Fan::setOpenning(float angle)
{
    openningAngle = angle;
}