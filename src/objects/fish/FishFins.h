#pragma once

class FishFins
{
public:
    FishFins(float length, float width);

    void draw(float angle) const;

private:
    float length;
    float width;
};
