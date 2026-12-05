#include "Point.h"

Point::Point()
    : x(0) , y(0) , z(0){}

Point::Point(float x, float y, float z)
    : x(x) , y(y) , z(z){}

Point Point::copyPlus(float dx,float dy,float dz) const{
    return Point(x+dx,y+dy,z+dz);
}