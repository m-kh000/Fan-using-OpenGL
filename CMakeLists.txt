cmake_minimum_required(VERSION 3.16)
project(GraphicsProject CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)

include(FetchContent)
FetchContent_Declare(
    glfw
    URL https://github.com/glfw/glfw/archive/refs/tags/3.4.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glfw)

# Every .cpp file in the project goes in this list
add_executable(app
    src/main.cpp
    src/helpers/Camera.cpp
    src/helpers/Color.cpp
    src/helpers/Light.cpp
    src/helpers/Helper.cpp
    src/objects/Cuboid.cpp
    src/objects/Table.cpp
    src/objects/Bulb.cpp
    src/objects/Lamp.cpp
    src/objects/Skybox.cpp
    src/objects/Point.cpp
    src/objects/Plant.cpp
    src/objects/Food.cpp
    src/objects/Water.cpp
    src/objects/fish/FishTank.cpp
    src/objects/fish/Fish.cpp
    src/objects/fish/FishBody.cpp
    src/objects/fish/FishTail.cpp
    src/objects/fish/FishFin.cpp
    src/objects/rocks/Rock.cpp
    src/objects/rocks/RockLayer.cpp
    include/GLTexture.cpp
    include/Model_3DS.cpp
    include/Texture.cpp
)

target_link_libraries(app PRIVATE glfw OpenGL::GL OpenGL::GLU)
target_compile_definitions(app PRIVATE
    ASSET_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets"
)
set_target_properties(app PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>")