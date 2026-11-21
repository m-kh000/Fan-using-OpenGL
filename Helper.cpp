#include "Helper.h"
#include <cmath>

void Helper::drawCircleFacing(Point pivot, float radius){

    glPushMatrix();
    glTranslated(pivot.x,pivot.y,pivot.z);
    glPointSize(5);
    glBegin(GL_POLYGON);

        for(float i = 0 ; i < 2*M_PI ; i += 2*M_PI/20 ){
            glVertex3d(radius*cos(i),radius*sin(i),0);
        }

    glEnd();
    glPopMatrix();
}