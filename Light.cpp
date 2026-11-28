#include "Light.h"
#include "Cuboid.h"

GLfloat Light::pos[4] = {0, 0, 0, 1};

void Light::lightInit()
{
    static const GLfloat lightAmb[]  = {0.2, 0.2, 0.2, 1};
    static const GLfloat lightDiff[] = {0.8, 0.8, 0.8, 1};
    static const GLfloat lightSpec[] = {0.3, 0.3, 0.3, 1};

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpec);

    glLightfv(GL_LIGHT0, GL_POSITION, pos);

    semiGlossyMatInit();
}

void Light::setLightPos(float x,float y, float z){
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    pos[3] = 1;
}
void Light::setLightPos(Point p){
    setLightPos(p.x,p.y,p.z);
}

void Light::drawLightSource(){
    Cuboid c = Cuboid(0.1,0.1,0.1,Point(pos[0],pos[1],pos[2]));
    // c.draw(0);
}

void Light::semiGlossyMatInit()
{
    static const GLfloat matAmb[]  = {0.18f, 0.08f, 0.03f, 1};
    static const GLfloat matDiff[] = {0.8, 0.5, 0.7, 1};
    static const GLfloat matSpec[] = {0.3, 0.3, 0.2, 1};
    static const GLfloat matShn[]  = {45};

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, matAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, matDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, matShn);
}

void Light::matteMatInit()
{
    static const GLfloat matAmb[]  = {0.2, 0.2, 0.2, 1};
    static const GLfloat matDiff[] = {0.3, 0.3, 0.3, 1};
    static const GLfloat matSpec[] = {0.02, 0.02, 0.02, 1};
    static const GLfloat matShn[]  = {5};

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, matAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, matDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, matShn);
}