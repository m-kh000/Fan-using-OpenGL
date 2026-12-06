
#pragma once

#include <GL/gl.h>

class Plant
{
public:
    Plant(
        float length,
        float width,
        float speed,
        float waveStrength,
        int numOfParts
    );
    void setTexture(unsigned int t) const;
    void draw(double angle) const;

private:
    float length;
    float width;
    float speed;
    float waveStrength;

    int numOfParts;
    static unsigned int texture;

    // Calculate the Z position of a point along the leaf.
    float getZ(float t, double angle) const;
};
