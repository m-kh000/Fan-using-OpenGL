#include "Point.h"
#include "Color.h"
class Fan{

public:

    Fan();

    const Point pivotFront, center;
    const float depthOfPetal;
    const int numOfPetals;
    const float maxOpenning;
    const float petalWidth;
    const float petalLength;
    const float fabricCutRadius;
    const Color petalsColor, fabricColor, pivotColor;
    float openningAngle;

    void draw();
    void setOpenning(float angle);

private:
    void drawHandle();
    void drawPivot();
    void drawPetals();
    void drawSurface();
};