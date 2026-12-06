
#include "Rock.h"

#include <cmath>
#include <algorithm>
#include <limits>
#include <GL/gl.h>

namespace
{
    constexpr float PI = 3.14159265358979323846f;
    float getIrregularity(float theta, float phi)
    {
        return 0.9f + 0.12f *
            (0.5f + 0.5f * std::sin(3.0f * theta + 2.0f * phi));
    }
}

Rock::Rock(float radius, const Point& center, int smoothness)
    : radius(std::max(0.1f, radius)),
      height(this->radius * 0.65f),
      center(center),
      slices(std::max(8, smoothness * 4)),
      stacks(std::max(4, smoothness * 2))
{
}

void Rock::drawFace(const std::vector<Point>& points)
{
    if (points.size() < 3)
        return;

    float nx = 0.0f;
    float ny = 0.0f;
    float nz = 0.0f;

    // Newell's method for calculating the polygon normal.
    for (std::size_t i = 0; i < points.size(); ++i)
    {
        const Point& current = points[i];
        const Point& next = points[(i + 1) % points.size()];

        nx += (current.y - next.y) * (current.z + next.z);
        ny += (current.z - next.z) * (current.x + next.x);
        nz += (current.x - next.x) * (current.y + next.y);
    }

    const float normalLength =
        std::sqrt(nx * nx + ny * ny + nz * nz);

    if (normalLength <= std::numeric_limits<float>::epsilon())
        return;

    nx /= normalLength;
    ny /= normalLength;
    nz /= normalLength;

    glNormal3f(nx, ny, nz);

    glBegin(GL_POLYGON);

    for (const Point& point : points)
        glVertex3f(point.x, point.y, point.z);

    glEnd();
}

void Rock::draw() const
{
    // Generate the horizontal rings of the ellipsoid.
    std::vector<std::vector<Point>> rings(stacks + 1);

    for (int i = 1; i < stacks; ++i)
    {
        float phi = PI * i / stacks;

        float ringRadius = radius * std::sin(phi);
        float y = center.y + height * std::cos(phi);

        rings[i].reserve(slices);

        for (int j = 0; j < slices; ++j)
        {
            float theta = 2.0f * PI * j / slices;

            float irregularity = getIrregularity(theta, phi);

            float r = ringRadius * irregularity;

            float x = center.x + r * std::cos(theta);
            float z = center.z + r * std::sin(theta);

            rings[i].emplace_back(x, y, z);
        }
    }

    // Top and bottom points.
    Point top(
        center.x,
        center.y + height,
        center.z
    );

    Point bottom(
        center.x,
        center.y - height,
        center.z
    );


    // ---------------- TOP ----------------

    for (int j = 0; j < slices; ++j)
    {
        int next = (j + 1) % slices;

        drawFace({
            top,
            rings[1][next],
            rings[1][j]
        });
    }

    // ---------------- MIDDLE ----------------

    for (int i = 1; i < stacks - 1; ++i)
    {
        for (int j = 0; j < slices; ++j)
        {
            int next = (j + 1) % slices;

            drawFace({
                rings[i][j],
                rings[i][next],
                rings[i + 1][next],
                rings[i + 1][j]
            });
        }
    }

    // ---------------- BOTTOM ----------------

    for (int j = 0; j < slices; ++j)
    {
        int next = (j + 1) % slices;

        drawFace({
            rings[stacks - 1][j],
            rings[stacks - 1][next],
            bottom
        });
    }
}
