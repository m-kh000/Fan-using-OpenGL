#pragma once

#include <filesystem>
#include "Cuboid.h"

class Skybox
{
public:
    explicit Skybox(const std::filesystem::path& folder, float size = 150.0f);
    ~Skybox();

    Skybox(const Skybox&) = delete;
    Skybox& operator=(const Skybox&) = delete;

    void draw() const;

private:
    Cuboid cuboid;
    unsigned int front;
    unsigned int back;
    unsigned int left;
    unsigned int right;
    unsigned int top;
    unsigned int bottom;
};