#include "Skybox.h"

#include <string>
#include "../../include/Texture.h"

Skybox::Skybox(const std::filesystem::path& folder, float size)
    : cuboid(size, size, size, Point()),
      front(0), back(0), left(0), right(0), top(0), bottom(0)
{
    const std::string frontPath = (folder / "px.png").string();
    const std::string backPath = (folder / "nx.png").string();
    const std::string rightPath = (folder / "nz.png").string();
    const std::string leftPath = (folder / "pz.png").string();
    const std::string topPath = (folder / "py.png").string();
    const std::string bottomPath = (folder / "ny.png").string();

    front = LoadTexture(frontPath);
    back = LoadTexture(backPath);
    left = LoadTexture(leftPath);
    right = LoadTexture(rightPath);
    top = LoadTexture(topPath);
    bottom = LoadTexture(bottomPath);
}

Skybox::~Skybox()
{
    const unsigned int textures[] = {front, back, left, right, top, bottom};
    glDeleteTextures(6, textures);
}

void Skybox::draw() const
{
    cuboid.drawSkybox(
        front,
        back,
        left,
        right,
        top,
        bottom);
}