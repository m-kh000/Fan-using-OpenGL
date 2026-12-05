#include "Camera.h"

#include <algorithm>

Camera::Camera(): positionX(0.0f), positionY(0.0f), positionZ(0.0f), yaw(0.0f), pitch(0.0f){}

void Camera::translateX(float amount)
{
    positionX += amount;
}

void Camera::translateY(float amount)
{
    positionY += amount;
}

void Camera::translateForward(float amount)
{
    const float radians = yaw * static_cast<float>(M_PI) / 180.0f;
    positionX += std::sin(radians) * amount;
    positionZ += -std::cos(radians) * amount;
}

void Camera::rotate(float deltaYaw, float deltaPitch)
{
    yaw += deltaYaw;
    pitch += deltaPitch;
    pitch = std::max(-89.0f, std::min(89.0f, pitch));
}

void Camera::apply() const
{
    glRotatef(-pitch, 1.0f, 0.0f, 0.0f);
    glRotatef(-yaw, 0.0f, 1.0f, 0.0f);
    glTranslatef(-positionX, -positionY, -positionZ);
}
