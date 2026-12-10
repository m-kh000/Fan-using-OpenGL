#include "Food.h"
#include "rocks/Rock.h"

#include <algorithm>

Food::Food()
    : pos(), floor(-6), eaten(false)
{
}

Food::Food(const Point& pos)
    : pos(pos), floor(-6), eaten(false)
{
}

Food::Food(const Point& pos, float floor)
    : pos(pos), floor(floor), eaten(false)
{
}

void Food::goDown()
{
    if (pos.y > floor)
    {
        pos.y -= 0.02f ;
    }
}

void Food::draw(Point place,unsigned int texture){
    
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexCoord2f(0.309f, 0.5f);

    Rock rock(0.4,place,10);
    rock.draw();

    glPopAttrib();
}