#include "Helper.h"
#include <cmath>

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