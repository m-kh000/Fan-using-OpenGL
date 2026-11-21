#include "Fan.h"
#include "Helper.h"

Fan::Fan():
    pivotFront(Point(0,0,-1)), depthOfPetal(0.05), numOfPetals(8), openningAngle(140), maxOpenning(140){}
Fan::Fan(Point pivot):
    pivotFront(pivot), depthOfPetal(0.05), numOfPetals(8), openningAngle(140), maxOpenning(140){}



void Fan::drawHandle(){

}

void Fan::drawPivot(){
    Helper::drawCircleFacing(pivotFront,1);
}