#include "FishBody.h"
#include "../../helpers/Helper.h"
#include <algorithm>

FishBody::FishBody(float width, const std::vector<Point>& shape, Point centerOfFin)
    : centerOfFin(centerOfFin), center(), width(width), shape(shape)
{
    calculatePlacementPoints();
    calculateCenter();
}

void FishBody::calculatePlacementPoints()
{
    tailUpperPoint = shape.empty() ? Point() : shape.back();
    tailLowerPoint = shape.empty() ? Point() : shape.front();
}

void FishBody::calculateCenter()
{
    if (shape.empty())
    {
        center = Point();
        return;
    }

    float sumX = 0.0f;
    float sumY = 0.0f;

    for (const Point& point : shape)
    {
        sumX += point.x;
        sumY += point.y;
    }

    center = Point(sumX / static_cast<float>(shape.size()), sumY / static_cast<float>(shape.size()), centerOfFin.z);
}

Point FishBody::getTailUpperPoint() const
{
    return tailUpperPoint;
}

Point FishBody::getTailLowerPoint() const
{
    return tailLowerPoint;
}

Point FishBody::getMouthPoint() const
{
    if (shape.empty())
    {
        return Point();
    }

    return *std::min_element(shape.begin(), shape.end(), [](const Point& left, const Point& right)
    {
        return left.x < right.x;
    });
}

Point FishBody::getLeftFinCenter() const
{
    return centerOfFin.copyPlus(0, 0, width);
}

Point FishBody::getRightFinCenter() const
{
    return centerOfFin.copyPlus(0, 0, -width);
}

void FishBody::draw() const
{
    std::vector<Point> small = generateSmallerShape();
    std::vector<Point> reversedSmall(small.rbegin(), small.rend());
    glPushMatrix();
    glTranslated(0,0,width);
    Helper::fillFace(small);
    glTranslated(0,0,-2*width);
    Helper::fillFace(reversedSmall);
    glPopMatrix();
    for(int i = 1; i < shape.size() ; i++){
        Helper::fillFace({shape[i-1],shape[i],small[i].copyPlus(0,0,width),small[i-1].copyPlus(0,0,width)});
        Helper::fillFace({shape[i],shape[i-1],small[i-1].copyPlus(0,0,-width),small[i].copyPlus(0,0,-width)});
    }
    Helper::fillFace({shape.back(),shape.front(),small.front().copyPlus(0,0,width),small.back().copyPlus(0,0,width)});
    Helper::fillFace({shape.front(),shape.back(),small.back().copyPlus(0,0,-width),small.front().copyPlus(0,0,-width)});
    
}

std::vector<Point> FishBody::generateSmallerShape() const
{
    std::vector<Point> smallerShape;
    smallerShape.reserve(shape.size());

    for (const Point& point : shape)
    {
        smallerShape.emplace_back((point.x + center.x) / 2.0f, (point.y + center.y) / 2.0f, 0);
    }

    return smallerShape;
}
