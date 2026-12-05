#pragma once

#include "gfx.h"

class Camera
{
public:
    Camera();

    void translateX(float amount);
    void translateY(float amount);
    void translateForward(float amount);
    void rotate(float deltaYaw, float deltaPitch);

    void apply() const;

private:
    float positionX;
    float positionY;
    float positionZ;
    float yaw;
    float pitch;
};
