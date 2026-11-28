#include "Point.h"
#include "Color.h"
#include <vector>

class Fan{

public:

    Fan();

    void draw(unsigned int texture, bool withHandle);

    const Point pivotFront, center;
    const float depthOfPetal;
    const int numOfPetals;
    const float maxOpenning;
    const float petalWidth;
    const float petalLength;
    const float fabricCutRadius;
    const Color petalsColor, fabricColor, pivotColor, handleColor;
    float openningAngle;

    void draw(unsigned int petalTexture, unsigned int fabricTexture, bool withHandle);

    void setOpenning(float angle);


private:
    void drawHandle();
    void drawPivot();
    void drawPetals(unsigned int texture);
    void drawPetals();
    void drawSurface(unsigned int texture);
    void drawSurface();
    void uPartDrawAt(float z, const std::vector<Point> &upperTri, const std::vector<Point> &upperhalfCir, int face);
    void lPartDrawAt(float z, const std::vector<Point> &upperhalfCir, const std::vector<Point> &upperBase, const std::vector<Point> &lowerBase, float height, int face);
    void uPartLining(float z1, float z2, const std::vector<Point>& upperTri, const std::vector<Point>& upperhalfCir);
    void lPartLining(float z1, float z2, const std::vector<Point>& upperhalfCir, const std::vector<Point>& upperBase, const std::vector<Point>& lowerBase, float height);
};