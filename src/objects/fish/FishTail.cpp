#include <iostream>
#include "FishTail.h"
#include "../../helpers/Helper.h"
#include "../Point.h"

FishTail::FishTail(float length, float width, float slit): length(length), width(width), slit(slit){
    slit = std::max(0.0f,std::min(length,slit));
}

void FishTail::draw(Point p1, Point p2, float angle) const
{
    float exwidth = (width - p1.y + p2.y)/2;
    float solidLength = length-slit;
    Point upperWide = p2.copyPlus(solidLength,exwidth,solidLength*sin(angle-0.1));
    Point lowerWide = p1.copyPlus(solidLength,-exwidth,solidLength*sin(angle-0.1));
    Point midpoint = Point::midPoint(lowerWide,upperWide);
    Helper::fillFace({upperWide,lowerWide,p1,p2});
    Helper::fillFace({lowerWide,
                    Point::midPoint(lowerWide,upperWide),
                    lowerWide.copyPlus(slit,exwidth*2/3,1.3*slit*sin(angle-0.8)),
                    });
    Helper::fillFace({upperWide,
                    upperWide.copyPlus(slit,-exwidth*2/3,1.3*slit*sin(angle-0.8)),
                    Point::midPoint(lowerWide,upperWide),
                    });
    glTranslated(0,0,0.01);
    Helper::fillFace({p1,lowerWide,upperWide,p2});
    Helper::fillFace({lowerWide,
                    lowerWide.copyPlus(slit,exwidth*2/3,1.3*slit*sin(angle-0.8)),
                    Point::midPoint(lowerWide,upperWide),
                    });
    Helper::fillFace({upperWide,
                    Point::midPoint(lowerWide,upperWide),
                    upperWide.copyPlus(slit,-exwidth*2/3,1.3*slit*sin(angle-0.8)),
                    });
    glTranslated(0,0,-0.01);
}
