#include "Fan.h"
#include "Helper.h"
#include "Cuboid.h"

Fan::Fan():
    pivotFront(Point(0,0,-1)), depthOfPetal(0.05), numOfPetals(12), openningAngle(140), maxOpenning(140){}
Fan::Fan(Point pivot):
    pivotFront(pivot), depthOfPetal(0.05), numOfPetals(8), openningAngle(140), maxOpenning(140){}



void Fan::drawHandle(){

}

void Fan::drawPivot(){
    Helper::drawCircleFacing(pivotFront,0.1);
    Helper::drawCircleFacing(Point(pivotFront.x,pivotFront.y,pivotFront.z-depthOfPetal*(2+numOfPetals)),0.1);
}

void Fan::drawPetalsAndSurface(){
    Cuboid petal = Cuboid(0.3,10,0.1,Point(pivotFront.x,pivotFront.y+4,pivotFront.z-0.1));
    petal.draw();
    glPushMatrix();
    float maxBetweenTwoPetals = maxOpenning/(numOfPetals - 1);
    float openedTilNow = 0, remaining = maxBetweenTwoPetals;

    for(int i = 0 ; i < numOfPetals - 1 ; i++){
    if(openedTilNow + remaining > openningAngle){
        remaining = openningAngle - openedTilNow;
        openedTilNow = openningAngle;
    }else{
        openedTilNow += remaining;
    }
    glTranslated(0,0,-depthOfPetal);
    glRotated(remaining,0,0,1);
    petal.draw();
    }


    glPopMatrix();

}

void Fan::draw(){
    drawPivot();
    drawPetalsAndSurface();
}

void Fan::setOpenning(float angle){
    openningAngle = angle;
}