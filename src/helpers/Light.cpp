#include "Light.h"
#include "../objects/Cuboid.h"

GLfloat Light::pos[4] = {0, 0, 0, 1};
static const GLfloat lightAmb[]  = {0.1, 0.1, 0.1, 1};
static const GLfloat lightDiff[] = {0.9, 0.9, 0.9, 1};
static const GLfloat lightSpec[] = {0.3, 0.3, 0.3, 1};

void Light::lightFirstInit()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpec);

    glLightfv(GL_LIGHT0, GL_POSITION, pos);

    semiGlossyMatInit();
}
void Light::lightEnable(){
    glEnable(GL_LIGHT0);
}
void Light::lightDisable(){
    glDisable(GL_LIGHT0);
}

void Light::setLightPos(float x,float y, float z){
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    pos[3] = 1;
    glLightfv(GL_LIGHT0, GL_POSITION, pos);
}
void Light::setLightPosAway(){
    GLfloat tmp[4] = {0, 1000, 0, 1};
    glLightfv(GL_LIGHT0, GL_POSITION,tmp);
}

void Light::semiGlossyMatInit()
{
    static const GLfloat matAmb[]  = {0.18f, 0.08f, 0.03f, 1};
    static const GLfloat matDiff[] = {0.8, 0.6, 0.7, 1};
    static const GLfloat matSpec[] = {0.5, 0.5, 0.5, 1};
    static const GLfloat matShn[]  = {100};

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, matAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, matDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, matShn);
}

void Light::matteMatInit()
{
    static const GLfloat matAmb[]  = {0.1, 0.1, 0.1, 1};
    static const GLfloat matDiff[] = {0.6, 0.6, 0.6, 1};
    static const GLfloat matSpec[] = {0.2, 0.2, 0.2, 1};
    static const GLfloat matShn[]  = {15};

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, matAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, matDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, matShn);
}