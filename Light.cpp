#include "Light.h"
#include "Cuboid.h"

GLfloat Light::pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};

void Light::lightInit()
{
    static const GLfloat lightAmb[]  = {0.4, 0.4, 0.4, 1.0};
    static const GLfloat lightDiff[] = {0.9, 0.9, 0.9, 1.0};
    static const GLfloat lightSpec[] = {0.5, 0.5, 0.5, 1.0};

    static const GLfloat matAmb[]  = {0.0, 0.2, 0.0, 1.0};
    static const GLfloat matDiff[] = {0.0, 0.8, 0.0, 1.0};
    static const GLfloat matSpec[] = {1.0, 1.0, 1.0, 1.0};
    static const GLfloat matShn[]  = {20};

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiff);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpec);

    glEnable(GL_COLOR_MATERIAL);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, matAmb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, matDiff);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, matSpec);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, matShn);

    glLightfv(GL_LIGHT0, GL_POSITION, pos);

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
    c.draw();
}