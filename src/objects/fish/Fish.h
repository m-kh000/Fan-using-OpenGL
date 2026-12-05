#pragma once
#include <iostream>
#include <random>
#include "FishBody.h"
#include "FishTail.h"
#include "FishFins.h"
#include "../Point.h"
#include "../Cuboid.h"
#include "../../helpers/Color.h"

class Fish
{
public:
    Fish(const FishBody& body, const FishTail& tail, const FishFins& fins, const Color& color);

    void draw(double angle, Cuboid bounds);

private:
    FishBody body;
    FishTail tail;
    FishFins fins;
    Color color;
    Point pos;
    float rotation, turnAngle;

    private:
    static float random01()
    {
        static std::random_device rd;
        static std::mt19937 gen{rd()};
        static std::uniform_real_distribution<float> dist{0.0f, 1.0f};

        return dist(gen);
    }
};
