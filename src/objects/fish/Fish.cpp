#include "Fish.h"

#include <cmath>
#include <limits>
#include <vector>

Fish::Fish(const FishBody &body, const FishTail &tail, const FishFin &leftFin, const FishFin &rightFin, const Color &color)
    : body(body), tail(tail), leftFin(leftFin), rightFin(rightFin), color(color), pos(Point()), mouthOffset(body.getMouthPoint().copyPlus(-1.5,0,0)), rotationAroundY(M_PI - 3 * random01()), rotationAroundZ(0), turnAngle(0), finOpening(1), ocfin(1), maxFinOpening(40), reverse(false) {}

void Fish::draw(double angle, Cuboid bounds, std::vector<Food> &foods)
{
    const Point mouth = getMouthPosition(angle);
    for (auto food = foods.begin(); food != foods.end();)
    {
        const float dx = food->pos.x - mouth.x;
        const float dy = food->pos.y - mouth.y;
        const float dz = food->pos.z - mouth.z;
        const float distance = std::sqrt(dx * dx + dy * dy + dz * dz);

        if (distance < 0.1f)
        {
            food = foods.erase(food);
        }
        else
        {
            ++food;
        }
    }

    if (foods.empty())
    {
        draw(angle, bounds);
        return;
    }

    std::size_t closestIndex = 0;
    float closestDistance = std::numeric_limits<float>::infinity();

    for (std::size_t i = 0; i < foods.size(); ++i)
    {
        const float dx = foods[i].pos.x - mouth.x;
        const float dy = foods[i].pos.y - mouth.y;
        const float dz = foods[i].pos.z - mouth.z;
        const float distance = std::sqrt(dx * dx + dy * dy + dz * dz);

        if (distance < closestDistance)
        {
            closestDistance = distance;
            closestIndex = i;
        }
    }

    draw(angle, bounds, foods[closestIndex].pos);
}

void Fish::draw(double angle, Cuboid bounds, Point follow)
{
    updateFinOpening();
    const Point mouth = getMouthPosition(angle);
    const float dx = follow.x - mouth.x;
    const float dy = follow.y - mouth.y;
    const float dz = follow.z - mouth.z;
    const float distance = std::sqrt(dx * dx + dy * dy + dz * dz);

    if (distance >= 0.0001f)
    {
        const float targetYaw = std::atan2(dx, dz);
        const float targetPitch = std::atan2(dy, std::sqrt(dx * dx + dz * dz));
        const float yawDifference = std::remainder(targetYaw - rotationAroundY, 2.0f * static_cast<float>(M_PI));
        constexpr float turnRate = 0.01f;
        rotationAroundY += yawDifference * turnRate;
        rotationAroundZ += (targetPitch - rotationAroundZ) * turnRate;

        constexpr float wait = 40.0f;
        const auto axisStep = [](float delta)
        {
            const float magnitude = (1.0f - std::exp(-wait * std::abs(delta))) / wait;
            return std::copysign(magnitude, delta);
        };
        pos = pos.copyPlus(axisStep(dx), axisStep(dy), axisStep(dz));
    }

    glColor3f(color.r, color.g, color.b);
    glPushMatrix();
    glTranslated(pos.x, pos.y+2, pos.z);
    glRotated(rotationAroundY * 180.0f / M_PI - 90.0f, 0, 1, 0);
    glRotated(rotationAroundZ * 180.0f / M_PI + 180.0f, 0, 0, 1);
    glRotated(std::sin(angle) * 30.0f / M_PI, 0, 1, 0);
    glTranslated(-1.5, 0, 0);
    body.draw();
    leftFin.draw(finOpening);
    rightFin.draw(finOpening);
    tail.draw(body.getTailUpperPoint(), body.getTailLowerPoint(), angle);
    glPopMatrix();
}

void Fish::draw(double angle, Cuboid bounds)
{
    updateFinOpening();
    rotationAroundZ -= rotationAroundZ * 0.01f;
    pos = pos.copyPlus(0.05f * std::sin(rotationAroundY), 0, 0.05f * std::cos(rotationAroundY));

    if (!bounds.inside(pos) || (turnAngle > 0 && turnAngle < M_PI * 0.7))
    {
        turnAngle += 0.1f;
        rotationAroundY += 0.1f;
    }
    else
    {
        turnAngle = 0;
    }

    glColor3f(color.r, color.g, color.b);
    glPushMatrix();
    glTranslated(pos.x, pos.y+2, pos.z);
    glRotated(rotationAroundY * 180.0f / M_PI - 90.0f, 0, 1, 0);
    glRotated(rotationAroundZ * 180.0f / M_PI + 180.0f, 0, 0, 1);
    glRotated(std::sin(angle) * 30.0f / M_PI, 0, 1, 0);
    glTranslated(-1.5, 0, 0);
    body.draw();
    leftFin.draw(finOpening);
    rightFin.draw(finOpening);
    tail.draw(body.getTailUpperPoint(), body.getTailLowerPoint(), angle);
    glPopMatrix();
}

void Fish::setPos(const Point &p)
{
    pos = p;
}

void Fish::updateFinOpening()
{
    if (reverse)
    {
        finOpening -= ocfin;
        if (finOpening <= 0.1f)
        {
            finOpening = 0.0f;
            reverse = false;
        }
    }
    else
    {
        finOpening += ocfin;
        if (finOpening >= maxFinOpening)
        {
            finOpening = maxFinOpening;
            reverse = true;
        }
    }
}

Point Fish::getMouthPosition(double angle) const
{
    const float yaw = rotationAroundY - static_cast<float>(M_PI) / 2.0f;
    const float pitch = rotationAroundZ + static_cast<float>(M_PI);
    const float wag = static_cast<float>(std::sin(angle) * 30.0 * M_PI / 180.0);

    const float waggedX = mouthOffset.x * std::cos(wag) + mouthOffset.z * std::sin(wag);
    const float waggedZ = -mouthOffset.x * std::sin(wag) + mouthOffset.z * std::cos(wag);
    const float pitchedX = waggedX * std::cos(pitch) - mouthOffset.y * std::sin(pitch);
    const float pitchedY = waggedX * std::sin(pitch) + mouthOffset.y * std::cos(pitch);
    const float x = pitchedX * std::cos(yaw) + waggedZ * std::sin(yaw);
    const float y = pitchedY;
    const float z = -pitchedX * std::sin(yaw) + waggedZ * std::cos(yaw);

    return pos.copyPlus(x, y, z);
}