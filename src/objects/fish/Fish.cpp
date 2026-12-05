#include "Fish.h"

Fish::Fish(const FishBody& body, const FishTail& tail, const FishFins& fins, const Color& color)
    : body(body), tail(tail), fins(fins), color(color), pos(Point()), rotation(3 * random01()), turnAngle(0) {}

void Fish::draw(double angle , Cuboid bounds)
{
    glColor3f(color.r,color.g,color.b);
    glPushMatrix();

    pos = pos.copyPlus(-0.05*cos(rotation),0,0.05*sin(rotation));
    if(!bounds.inside(pos) || (turnAngle > 0 && turnAngle < M_PI*0.7)){
        turnAngle += 0.1;
        rotation += 0.1;
    }else{
        turnAngle = -0.1;
    }
    glTranslated(pos.x,0,pos.z);
    glRotated(rotation*180/M_PI,0,1,0);
    glRotated(sin(angle)*30/M_PI, 0, 1, 0);
    glTranslated(-1.5,0,0);
    body.draw();
    tail.draw(body.getTailUpperPoint(), body.getTailLowerPoint(), angle);
    glPopMatrix();
}
