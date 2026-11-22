#include "Fan.h"
#include "Helper.h"
#include "Cuboid.h"
#include "Light.h"

Fan::Fan() : pivotFront(Point(0, 0, -1)), depthOfPetal(0.05), numOfPetals(12), openningAngle(140), maxOpenning(140), center(Point(0, 1, -1)), petalLength(10), petalWidth(0.3), fabricCutRadius(4), petalsColor(Color(0.6f,0.5,0.3)),fabricColor(Color(1.0f,0.8,0.7)),pivotColor(Color(0.4f,0.3,0.2)) {}

void Fan::drawHandle()
{
}

void Fan::drawPivot()
{
    glColor3f(pivotColor.r,pivotColor.g,pivotColor.b);
    Light::semiGlossyMatInit();
    Helper::drawCircleFanFacing(pivotFront, 0.1,-0.15);
    Helper::drawCircleFanFacing(Point(pivotFront.x, pivotFront.y, pivotFront.z - depthOfPetal * (3 + numOfPetals)), 0.1,0.15);
    Helper::drawCircleFacing(pivotFront, 0.1,1);
    Helper::drawCircleFacing(Point(pivotFront.x, pivotFront.y, pivotFront.z - depthOfPetal * (3 + numOfPetals)), 0.1,-1);
}

void Fan::drawPetals()
{
    glColor3f(petalsColor.r,petalsColor.g,petalsColor.b);
    Light::semiGlossyMatInit();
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
    glColor4f(fabricColor.r,fabricColor.g,fabricColor.b,0.5);
    Light::matteMatInit();
    Cuboid petal = Cuboid(petalWidth, petalLength, depthOfPetal, Point(pivotFront.x, pivotFront.y + 4, pivotFront.z - 0.1));
    glBegin(GL_QUAD_STRIP);
    
    float maxBetweenTwoPetals = maxOpenning / (numOfPetals - 1);
    float openedTilNow = 0, remaining = maxBetweenTwoPetals;

    glNormal3f(0,0,1);
        Point p = petal.getTopRightFacingVer();
        glVertex3d(p.x,p.y,p.z+0.01);
        Point p2 = petal.getMidRightFacingVer(fabricCutRadius/petalLength);
        glVertex3d(p2.x,p2.y,p2.z+0.01);
        Point p3 = petal.getTopLeftFacingVer();
        glVertex3d(p3.x,p3.y,p3.z+0.01);
        Point p4 = petal.getMidLeftFacingVer(fabricCutRadius/petalLength);
        glVertex3d(p4.x,p4.y,p4.z+0.01);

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
    glNormal3f(-0.5*maxBetweenTwoPetals/remaining,0,1);
        Point p = petal.getTopRightFacingVer();
        glVertex3d(p.x,p.y,p.z+0.01);
        Point p2 = petal.getMidRightFacingVer(fabricCutRadius/petalLength);
        glVertex3d(p2.x,p2.y,p2.z+0.01);
    glNormal3f(0,0,1);
        Point p3 = petal.getTopLeftFacingVer();
        glVertex3d(p3.x,p3.y,p3.z+0.01);
        Point p4 = petal.getMidLeftFacingVer(fabricCutRadius/petalLength);
        glVertex3d(p4.x,p4.y,p4.z+0.01);
        
    }
    glEnd();
}

void Fan::draw()
{
    drawPivot();
    drawPetals();
    drawSurface();
}

void Fan::setOpenning(float angle)
{
    openningAngle = angle;
}