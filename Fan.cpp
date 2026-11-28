#include "Fan.h"
#include "Helper.h"
#include "Cuboid.h"
#include "Light.h"
#include <vector>
#include "include/Texture.h"


Fan::Fan() : pivotFront(Point(0, 0, -1)), depthOfPetal(0.05), numOfPetals(12), openningAngle(140), maxOpenning(140), center(Point(0, 1, -1)), petalLength(10), petalWidth(0.3), fabricCutRadius(4), petalsColor(Color(0.6f, 0.5, 0.3)), fabricColor(Color(1.0f, 0.8, 0.7)), pivotColor(Color(0.4f, 0.3, 0.2)), handleColor(Color(0.6f, 0.5, 0.3)){}

void Fan::draw(unsigned int petalTexture,unsigned int fabricTexture, bool withHandle)
{
    if(withHandle)
        drawHandle();
    glPushMatrix();
    drawPivot();
    glRotated(-openningAngle/2,0,0,1);
    drawPetals(petalTexture);
    drawSurface(fabricTexture);
    glPopMatrix();
}

void Fan::drawHandle()
{
    glColor3f(handleColor.r,handleColor.g,handleColor.b);
    float r = 0.8, upperBaseAngle = M_PI/8, height = +r+6;
    std::vector<Point> upperTri = {Point(-r,0,0),Point(-0.1,0.6,0),Point(0.1,0.6,0),Point(r,0,0)};
    std::vector<Point> upperhalfCir;
    for(float i = 0 ; i <= M_PI+M_PI/15 ; i += M_PI/15){
        upperhalfCir.push_back(Point(r*cos(i),-r*1.2*sin(i),0));
    }
    std::vector<Point> upperBase = {
        Point(r*cos(M_PI/2-upperBaseAngle),-1.5*r*sin(M_PI/2-upperBaseAngle),0),
        Point(-r*cos(M_PI/2-upperBaseAngle),-1.5*r*sin(M_PI/2-upperBaseAngle),0)
    };
    std::vector<Point> lowerBase = {Point(-r,-height,0),Point(r,-height,0)};

    glPushMatrix();
    glTranslatef(pivotFront.x, pivotFront.y, pivotFront.z);

    //4 uppper sides
    uPartDrawAt(-depthOfPetal, upperTri, upperhalfCir,1);
    uPartDrawAt(-2*depthOfPetal+0.01, upperTri, upperhalfCir,-1);
    uPartDrawAt(-(2+numOfPetals)*depthOfPetal-0.01, upperTri, upperhalfCir,1);
    uPartDrawAt(-(3+numOfPetals)*depthOfPetal, upperTri, upperhalfCir,-1);

    //2 upper lining
    uPartLining(-2*depthOfPetal+0.01,-depthOfPetal, upperTri, upperhalfCir);
    uPartLining(-(2+numOfPetals)*depthOfPetal-0.01,-(3+numOfPetals)*depthOfPetal, upperTri, upperhalfCir);

    //2 lower sides
    lPartDrawAt(-depthOfPetal, upperhalfCir, upperBase, lowerBase, height,1);
    lPartDrawAt(-(3+numOfPetals)*depthOfPetal, upperhalfCir, upperBase, lowerBase, height,-1);

    //1 lower lining
    lPartLining(-depthOfPetal,-(3+numOfPetals)*depthOfPetal, upperhalfCir, upperBase, lowerBase, height);

    glPopMatrix();
}

void Fan::drawPivot()
{
    glColor3f(pivotColor.r, pivotColor.g, pivotColor.b);
    Light::semiGlossyMatInit();
    Helper::drawCircleFanFacing(pivotFront, 0.1, -0.3);
    Helper::drawCircleFanFacing(Point(pivotFront.x, pivotFront.y, pivotFront.z - depthOfPetal * (4 + numOfPetals)), 0.1, 0.3);
    Helper::drawCircleFacing(pivotFront, 0.1, 1);
    Helper::drawCircleFacing(Point(pivotFront.x, pivotFront.y, pivotFront.z - depthOfPetal * (4 + numOfPetals)), 0.1, -1);
}

void Fan::drawPetals(unsigned int texture)
{
    glColor3f(petalsColor.r, petalsColor.g, petalsColor.b);
    Light::semiGlossyMatInit();
    Cuboid petal = Cuboid(petalWidth, petalLength, depthOfPetal, Point(pivotFront.x, pivotFront.y + 4, pivotFront.z - 2.5*depthOfPetal));
    petal.draw(texture);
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
        petal.draw(texture);
    }

    glPopMatrix();
}

void Fan::drawSurface(unsigned int texture)
{
    glColor4f(fabricColor.r, fabricColor.g, fabricColor.b, 0.5);
    Light::matteMatInit();
    Cuboid petal = Cuboid(petalWidth, petalLength, depthOfPetal, Point(pivotFront.x, pivotFront.y + 4, pivotFront.z - 0.1));
    glBegin(GL_QUAD_STRIP);

    float maxBetweenTwoPetals = maxOpenning / (numOfPetals - 1);
    float openedTilNow = 0, remaining = maxBetweenTwoPetals;

    glNormal3f(0, 0, 1);
    Point p = petal.getTopRightFacingVer();
    glVertex3d(p.x, p.y, p.z + 0.01);
    Point p2 = petal.getMidRightFacingVer(fabricCutRadius / petalLength);
    glVertex3d(p2.x, p2.y, p2.z + 0.01);
    Point p3 = petal.getTopLeftFacingVer();
    glVertex3d(p3.x, p3.y, p3.z + 0.01);
    Point p4 = petal.getMidLeftFacingVer(fabricCutRadius / petalLength);
    glVertex3d(p4.x, p4.y, p4.z + 0.01);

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
        glNormal3f(-0.5 * maxBetweenTwoPetals / remaining, 0, 1);
        Point p = petal.getTopRightFacingVer();
        glVertex3d(p.x, p.y, p.z + 0.01);
        Point p2 = petal.getMidRightFacingVer(fabricCutRadius / petalLength);
        glVertex3d(p2.x, p2.y, p2.z + 0.01);
        glNormal3f(0, 0, 1);
        Point p3 = petal.getTopLeftFacingVer();
        glVertex3d(p3.x, p3.y, p3.z + 0.01);
        Point p4 = petal.getMidLeftFacingVer(fabricCutRadius / petalLength);
        glVertex3d(p4.x, p4.y, p4.z + 0.01);
    }
    glEnd();
}

void Fan::setOpenning(float angle)
{
    openningAngle = angle;
}

void Fan::uPartDrawAt(float z, const std::vector<Point>& upperTri, const std::vector<Point>& upperhalfCir, int face){

    glBegin(GL_POLYGON);
    glNormal3f(0,0,face);
    for (const Point& p : upperTri)
        glVertex3f(p.x, p.y, z);
    glEnd();

    glBegin(GL_POLYGON);
    glNormal3f(0,0,face);
    for (const Point& p : upperhalfCir)
        glVertex3f(p.x, p.y*1.25, z);
    glEnd();
}

void Fan::lPartDrawAt(float z, const std::vector<Point>& upperhalfCir,const std::vector<Point>& upperBase, const std::vector<Point>& lowerBase, float height, int face){
    
    glBegin(GL_POLYGON);
    glNormal3f(0,0,face);
    for (const Point& p : upperBase)
        glVertex3f(p.x, p.y, z);
    for (const Point& p : lowerBase)
        glVertex3f(p.x, p.y, z);
    glEnd();

    glBegin(GL_POLYGON);
    glNormal3f(0,0,face);
    for (const Point& p : upperhalfCir)
        glVertex3f(p.x, p.y-height, z);
    glEnd();

}

void Fan::uPartLining(float z1, float z2, const std::vector<Point>& upperTri, const std::vector<Point>& upperhalfCir){
    glBegin(GL_QUAD_STRIP);

    Point p = upperTri[0];
    glVertex3f(p.x, p.y, z1);
    glVertex3f(p.x, p.y, z2);
    glNormal3f(-1,1,0);
    p = upperTri[1];
    glVertex3f(p.x, p.y, z1);
    glVertex3f(p.x, p.y, z2);
    glNormal3f(1,1,0);
    p = upperTri[2];
    glVertex3f(p.x, p.y, z1);
    glVertex3f(p.x, p.y, z2);
    glNormal3f(0,1,0);
    p = upperTri[3];
    glVertex3f(p.x, p.y, z1);
    glVertex3f(p.x, p.y, z2);
    glNormal3f(1,1,0);

    for (Point p : upperhalfCir)
    {
        glVertex3f(p.x, p.y, z1);
        glVertex3f(p.x, p.y, z2);
        glNormal3f(p.x,p.y,0);
    }
    p = upperTri[0];
    glVertex3f(p.x, p.y, z1);
    glVertex3f(p.x, p.y, z2);
    glEnd();
}

void Fan::lPartLining(float z1, float z2, const std::vector<Point>& upperhalfCir,const std::vector<Point>& upperBase, const std::vector<Point>& lowerBase, float height){
    
    glBegin(GL_QUAD_STRIP);

    glVertex3f(upperBase[0].x, upperBase[0].y, z1);
    glVertex3f(upperBase[0].x, upperBase[0].y, z2);
    glNormal3f(1, 0.5, 0);
    glVertex3f(lowerBase[1].x, lowerBase[1].y, z1);
    glVertex3f(lowerBase[1].x, lowerBase[1].y, z2);

    for (Point p : upperhalfCir)
    {
        glNormal3f(p.x,p.y,0);
        glVertex3f(p.x, p.y-height, z1);
        glVertex3f(p.x, p.y-height, z2);
    }

    glNormal3f(-1, 0.5, 0);
    glVertex3f(lowerBase[0].x, lowerBase[0].y, z1);
    glVertex3f(lowerBase[0].x, lowerBase[0].y, z2);
    glNormal3f(0,1,0);
    glVertex3f(upperBase[1].x, upperBase[1].y, z1);
    glVertex3f(upperBase[1].x, upperBase[1].y, z2);
    glVertex3f(upperBase[0].x, upperBase[0].y, z1);
    glVertex3f(upperBase[0].x, upperBase[0].y, z2);

    glEnd();

}