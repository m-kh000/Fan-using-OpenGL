#include "Light.h"
#include "../objects/Cuboid.h"

namespace
{
GLfloat mainLightPosition[] = {0.2f, 100.0f, 0.3f, 0.0f};
GLfloat bulbLightPosition[] = {0.0f, 0.0f, 0.0f, 1.0f};
GLfloat mainLightAmbient[] = {0.13f, 0.12f, 0.1f, 1.0f};
GLfloat mainLightDiffuse[] = {0.5f, 0.5f, 0.5f, 1.0f};
GLfloat mainLightSpecular[] = {0.4f, 0.4f, 0.4f, 1.0f};
GLfloat bulbLightAmbient[] = {0.04f, 0.025f, 0.01f, 1.0f};
GLfloat bulbLightDiffuse[] = {1.0f, 0.72f, 0.38f, 1.0f};
GLfloat bulbLightSpecular[] = {1.0f, 0.8f, 0.55f, 1.0f};
}

void Light::lightFirstInit()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, mainLightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, mainLightDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, mainLightSpecular);
    glLightfv(GL_LIGHT0, GL_POSITION, mainLightPosition);

    glEnable(GL_LIGHT1);
    glLightfv(GL_LIGHT1, GL_AMBIENT, bulbLightAmbient);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, bulbLightDiffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, bulbLightSpecular);
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION, 0.02f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.002f);

    semiGlossyMatInit();
}
void Light::lightEnable(){
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
}
void Light::lightDisable(){
    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHT1);
}

void Light::setLightPos(float x,float y, float z){
    bulbLightPosition[0] = x;
    bulbLightPosition[1] = y;
    bulbLightPosition[2] = z;
    glLightfv(GL_LIGHT1, GL_POSITION, bulbLightPosition);
}

void Light::setLightPosAway(){
    GLfloat tmp[4] = {0, 1000, 0, 1};
    glLightfv(GL_LIGHT1, GL_POSITION,tmp);
}

void Light::semiGlossyMatInit()
{
    GLfloat matAmb[]  = {0.18f, 0.08f, 0.03f, 1};
    GLfloat matDiff[] = {0.8, 0.6, 0.7, 1};
    GLfloat matSpec[] = {0.5, 0.5, 0.5, 1};
    GLfloat matShn[]  = {100};

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, matAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, matDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, matShn);
}

void Light::matteMatInit()
{
    GLfloat matAmb[]  = {0.1, 0.1, 0.1, 1};
    GLfloat matDiff[] = {0.6, 0.6, 0.6, 1};
    GLfloat matSpec[] = {0.2, 0.2, 0.2, 1};
    GLfloat matShn[]  = {15};

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, matAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, matDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, matShn);
}

void Light::setLightColor(float r, float g, float b)
{
    GLfloat ambient[]  = {r * 0.2f, g * 0.2f, b * 0.2f, 1.0f};
    GLfloat diffuse[]  = {r, g, b, 1.0f};
    GLfloat specular[] = {r, g, b, 1.0f};

    glLightfv(GL_LIGHT1, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, specular);
}