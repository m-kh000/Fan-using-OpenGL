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
    src/Cuboid.cpp
    src/Point.cpp
    src/Color.cpp
    src/Light.cpp
    src/Helper.cpp
    src/Fan.cpp
    include/GLTexture.cpp
    include/Model_3DS.cpp
    include/Texture.cpp
)

target_link_libraries(app PRIVATE glfw OpenGL::GL OpenGL::GLU)
set_target_properties(app PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}/bin>")