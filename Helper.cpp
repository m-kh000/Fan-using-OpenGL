#include "Helper.h"
#include <cmath>

void Helper::drawCircleFacing(Point pivot, float radius){

    glPushMatrix();
    glTranslated(pivot.x,pivot.y,pivot.z);
    glBegin(GL_POLYGON);

        for(float i = 0 ; i < 360 ; i += 12 ){
            glVertex3d(radius*cos(i),radius*sin(i),0);
        }

    glEnd();
    glPopMatrix();
}