#include "Point.h"
class Fan{

public:

    Fan();
    Fan(Point pivot);

    const Point pivotFront;
    const float depthOfPetal;
    const int numOfPetals;
    float openningAngle;
    const float maxOpenning;

    void draw();
    void setOpenning(float angle);

private:
    void drawHandle();
    void drawPivot();
    void drawPetalsAndSurface();
};