#pragma once

class Bulb
{
public:
    explicit Bulb(float size);

    void draw() const;

private:
    float size;
};