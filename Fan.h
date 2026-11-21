#include "Point.h"
class Fan{

public:

    Fan();
    Fan(Point pivot);

    const Point pivotFront, center;
    const float depthOfPetal;
    const int numOfPetals;
    const float maxOpenning;
    const float petalWidth;
    const float petalLength;
    const float fabricCutRadius;
    float openningAngle;

    void draw();
    void setOpenning(float angle);

private:
    void drawHandle();
    void drawPivot();
    void drawPetals();
    void drawSurface();
};