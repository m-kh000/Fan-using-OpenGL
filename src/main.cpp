#include "helpers/gfx.h"
#include "objects/Cuboid.h"
#include "objects/Lamp.h"
#include "objects/Skybox.h"
#include "helpers/Light.h"
#include "helpers/Camera.h"
#include "../include/Texture.h"
#include "objects/fish/FishTank.h"
#include "objects/fish/FishBody.h"
#include "objects/fish/FishTail.h"
#include "objects/fish/Fish.h"
#include "objects/fish/FishFins.h"
#include "objects/Plant.h"
#include "objects/Food.h"
#include "objects/rocks/RockLayer.h"
#include "objects/Water.h"
#include <filesystem>
#include <random>
#include <vector>

FishTank ft(32.0f, 24.0f, 20.0f, Point(0.0f, 0.0f, 0.0f), 0.4, 0.1f);
Lamp lamp(Point(0.0f, -12.0f, 10.0f), Point(0.0f, 12.0f, 10.0f), 5.5f, 0.9f);
Cuboid sandFloor(31, 2, 19, Point(0.0f, -10.5f, 0.0f));
Cuboid rockBounds(31.1f, 20, 19.1f, Point(0.0f, 0, 0.0f));
Cuboid fishBounds(26.0f, 24.0f, 14.0f, Point(0.0f, 0.0f, 0.0f));
Water water(rockBounds, 0.6f, 10);
RockLayer rl(rockBounds,1);

Plant p1(15, 0.7, 0.3, 0.5, 20);
Plant p2(15, 1, 0.5, 1, 20);
Plant p3(8, 0.5, 0.2, 0.5, 10);
Plant p4(5, 0.3, 1, 1, 10);
Plant p5(8, 0.3, 0.5, 0.2, 10);

FishBody fb1(
    0.4f,
    {Point(3.5f, 0.45f, 0.0f), Point(3.0f, 0.65f, 0.0f), Point(2.5f, 0.85f, 0.0f), Point(1.9f, 1.00f, 0.0f), Point(1.3f, 1.05f, 0.0f), Point(0.8f, 0.90f, 0.0f), Point(0.3f, 0.60f, 0.0f), Point(0.0f, 0.25f, 0.0f), Point(0.2f, -0.15f, 0.0f), Point(0.6f, -0.55f, 0.0f), Point(1.2f, -0.85f, 0.0f), Point(1.9f, -0.90f, 0.0f), Point(2.6f, -0.70f, 0.0f), Point(3.1f, -0.50f, 0.0f), Point(3.5f, -0.35f, 0.0f)},
    Point(1.8f, 0.0f, 0.0f));
FishTail ft1(1.2f, 1.1f, 0.35f);
FishFins ff1(0.7f, 0.6f);
Fish f1(fb1, ft1, ff1, Color(0.9f, 0.18f, 0.12f));

FishBody fb2(
    0.3f,
    {Point(4.0f, 0.30f, 0.0f), Point(3.5f, 0.50f, 0.0f), Point(3.0f, 0.65f, 0.0f), Point(2.4f, 0.75f, 0.0f), Point(1.8f, 0.80f, 0.0f), Point(1.2f, 0.70f, 0.0f), Point(0.7f, 0.50f, 0.0f), Point(0.2f, 0.25f, 0.0f), Point(0.0f, 0.05f, 0.0f), Point(0.3f, -0.15f, 0.0f), Point(0.8f, -0.35f, 0.0f), Point(1.4f, -0.50f, 0.0f), Point(2.0f, -0.48f, 0.0f), Point(2.7f, -0.38f, 0.0f), Point(3.4f, -0.25f, 0.0f), Point(4.0f, -0.18f, 0.0f)},
    Point(2.0f, 0.0f, 0.0f));
FishTail ft2(1.4f, 0.9f, 0.15f);
FishFins ff2(0.5f, 0.35f);
Fish f2(fb2, ft2, ff2, Color(0.12f, 0.55f, 0.9f));

FishBody fb3(
    0.3f,
    {Point(3.2f, 0.35f, 0.0f), Point(2.8f, 0.65f, 0.0f), Point(2.3f, 1.05f, 0.0f), Point(1.8f, 1.40f, 0.0f), Point(1.3f, 1.55f, 0.0f), Point(0.8f, 1.45f, 0.0f), Point(0.4f, 1.10f, 0.0f), Point(0.1f, 0.65f, 0.0f), Point(0.0f, 0.15f, 0.0f), Point(0.2f, -0.35f, 0.0f), Point(0.5f, -0.90f, 0.0f), Point(1.0f, -1.35f, 0.0f), Point(1.5f, -1.45f, 0.0f), Point(2.0f, -1.20f, 0.0f), Point(2.5f, -0.75f, 0.0f), Point(2.9f, -0.40f, 0.0f), Point(3.2f, -0.25f, 0.0f)},
    Point(1.8f, 0.0f, 0.0f));
FishTail ft3(0.8f, 0.7f, 0.15f);
FishFins ff3(1.0f, 1.1f);
Fish f3(fb3, ft3, ff3, Color(0.25f, 0.75f, 0.28f));

FishBody fb4(
    0.3f,
    {Point(3.0f, 0.35f, 0.0f), Point(2.7f, 0.60f, 0.0f), Point(2.3f, 0.80f, 0.0f), Point(1.8f, 0.95f, 0.0f), Point(1.3f, 0.98f, 0.0f), Point(0.9f, 0.85f, 0.0f), Point(0.6f, 0.65f, 0.0f), Point(0.3f, 0.45f, 0.0f), Point(0.0f, 0.20f, 0.0f), Point(0.2f, -0.10f, 0.0f), Point(0.5f, -0.40f, 0.0f), Point(0.9f, -0.65f, 0.0f), Point(1.4f, -0.75f, 0.0f), Point(1.9f, -0.70f, 0.0f), Point(2.4f, -0.55f, 0.0f), Point(2.8f, -0.35f, 0.0f), Point(3.0f, -0.20f, 0.0f)},
    Point(1.5f, 0.0f, 0.0f));
FishTail ft4(0.9f, 0.7f, 0.2f);
FishFins ff4(0.6f, 0.5f);
Fish f4(fb4, ft4, ff4, Color(0.95f, 0.62f, 0.12f));

FishBody fb5(
    0.4f,
    {Point(3.8f, 0.35f, 0.0f), Point(3.3f, 0.55f, 0.0f), Point(2.8f, 0.70f, 0.0f), Point(2.2f, 0.75f, 0.0f), Point(1.6f, 0.72f, 0.0f), Point(1.0f, 0.65f, 0.0f), Point(0.5f, 0.55f, 0.0f), Point(0.2f, 0.40f, 0.0f), Point(0.0f, 0.15f, 0.0f), Point(0.1f, -0.15f, 0.0f), Point(0.4f, -0.40f, 0.0f), Point(0.9f, -0.50f, 0.0f), Point(1.5f, -0.48f, 0.0f), Point(2.1f, -0.42f, 0.0f), Point(2.7f, -0.35f, 0.0f), Point(3.3f, -0.25f, 0.0f), Point(3.8f, -0.15f, 0.0f)},
    Point(1.8f, 0.0f, 0.0f));
FishTail ft5(1.0f, 0.8f, 0.2f);
FishFins ff5(0.7f, 0.5f);
Fish f5(fb5, ft5, ff5, Color(0.7f, 0.25f, 0.78f));

Camera camera;
float rotX = 0, rotY = 0;
bool isDragging = false;
double lastMouseX = 0.0, lastMouseY = 0.0;
double fishAngle = 0.0, fishAngle2 = 0.0, foodHeight = 10;
int lightCounter = 0;
Light mainLight;
std::vector<Food> foods;
const float floorHeight = sandFloor.getTopAngle1().y + 5;

void toggleLight();
void cursorPositionCallback(GLFWwindow *window, double xposition, double yposition);
void mouseButtonCallback(GLFWwindow *window, int button, int action, int mods);
void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);

int main()
{
    if (!glfwInit())
        return EXIT_FAILURE;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    GLFWwindow *window = glfwCreateWindow(800, 800, "c", nullptr, nullptr);
    if (!window)
    {
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glfwSetCursorPosCallback(window, cursorPositionCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetKeyCallback(window, keyCallback);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    mainLight.lightFirstInit();
    camera.translateForward(-40);
    unsigned int leafTexture = LoadTexture((std::filesystem::path(ASSET_DIR) / "textures/leaf 3.jpg").string());
    unsigned int sandTexture = LoadTexture((std::filesystem::path(ASSET_DIR) / "textures/sand 3.jpg").string());
    p1.setTexture(leafTexture);

    f1.setPos(Point());
    f2.setPos(Point(-5,-5,-5));
    f3.setPos(Point(1,5,-6));
    Skybox skybox(std::filesystem::path(ASSET_DIR) / "skybox" / "s2");
    while (!glfwWindowShouldClose(window))
    {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        if (height == 0)
            height = 1;

        glViewport(0, 0, width, height);
        glClearColor(0.06f, 0.07f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(45.0, (double)width / (double)height, 0.1, 300.0);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        // move the camera
        camera.apply();
        glPushMatrix();

        glRotatef(rotY, 1.0f, 0.0f, 0.0f);
        glRotatef(rotX, 0.0f, 1.0f, 0.0f);

        // lamp.draw();
        skybox.draw();
        sandFloor.draw(sandTexture);
        rl.draw(sandTexture);

        const Point plantCorners[] = {
            sandFloor.getTopAngle1(), sandFloor.getTopAngle2(), sandFloor.getTopAngle3(), sandFloor.getTopAngle4()};
        Plant *plants[] = {&p1, &p2, &p1, &p4, &p3, &p4, &p2, &p3, &p1, &p2, &p3, &p4, &p1, &p2, &p3, &p4, &p1};
        for (int i = 0; i < 4; ++i)
        {
            const float insetX = plantCorners[i].x < sandFloor.center.x ? 4 : -4;
            const float insetZ = plantCorners[i].z < sandFloor.center.z ? 1.7f : -1.7f;
            glPushMatrix();
            glTranslated(plantCorners[i].x + 0.25 * insetX, plantCorners[i].y, plantCorners[i].z + 0.5 * insetZ);
            p5.draw(fishAngle);
            glTranslated(insetX, 0.01f, insetZ);
            plants[i]->draw(fishAngle);
            glRotated(30, 0, 1, 0);
            glTranslated(0.3, 0, 1);
            plants[i + 4]->draw(fishAngle);
            glRotated(-20, 0, 1, 0);
            glTranslated(1, 0, 0.1);
            plants[i + 8]->draw(fishAngle);
            glRotated(-20, 0, 1, 0);
            glTranslated(1, 0, 0.1);
            plants[i + 12]->draw(fishAngle);
            glPopMatrix();
        }
        glPushMatrix();
        fishAngle += 0.1;
        fishAngle2 += 0.05;

        for (Food& food : foods)
        {
            food.goDown();
            food.draw(food.pos, leafTexture);
        }

        glTranslated(0, -2, 0);
        f1.draw(fishAngle2, fishBounds, foods);
        f2.draw(fishAngle, fishBounds, foods);
        f3.draw(fishAngle, fishBounds, foods);
        // f4.draw(fishAngle,fishBounds);
        // f5.draw(fishAngle,fishBounds);
        glPopMatrix();

        water.draw(fishAngle);
        ft.draw();

        glPopMatrix();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return EXIT_SUCCESS;
}

void cursorPositionCallback(GLFWwindow *window, double xposition, double yposition)
{
    if (isDragging)
    {
        float dx = static_cast<float>(xposition - lastMouseX);
        float dy = static_cast<float>(yposition - lastMouseY);
        rotX += dx;
        rotY += dy;
        // camera.rotate(dx * 0.5f, dy * 0.5f);
    }
    lastMouseX = xposition;
    lastMouseY = yposition;
}

void mouseButtonCallback(GLFWwindow *window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        if (action == GLFW_PRESS)
            isDragging = true;
        else if (action == GLFW_RELEASE)
            isDragging = false;
    }
}

void toggleLight(){
    lightCounter++;
    int tmp = lightCounter%5;
    switch (tmp)
    {
    case 0 :
        mainLight.setLightColor(1,1,1);
        break;
    case 1 :
        mainLight.setLightColor(1,0,0);
        break;
    case 2 :
        mainLight.setLightColor(0,1,0);
        break;
    case 3 :
        mainLight.setLightColor(0,0,1);
        break;
    case 4 :
        mainLight.setLightColor(0,0,0);
        break;
    default:
        break;
    }
}

void throwFood(){
    static std::random_device randomDevice;
    static std::mt19937 generator(randomDevice());
    static std::uniform_int_distribution<int> xMagnitude(4, 10);
    static std::uniform_int_distribution<int> zMagnitude(1, 6);
    static std::uniform_int_distribution<int> sign(0, 1);

    for (const float y : {5.0f, 10.0f, 6.0f, 10.0f})
    {
        const float x = static_cast<float>(xMagnitude(generator) * (sign(generator) == 0 ? -1 : 1));
        const float z = static_cast<float>(zMagnitude(generator) * (sign(generator) == 0 ? -1 : 1));
        foods.push_back(Food(Point(x, y, z), floorHeight));
    }
}

void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    if (action != GLFW_PRESS && action != GLFW_REPEAT)
        return;

    if (key == GLFW_KEY_RIGHT)
        camera.translateX(-0.5f);
    else if (key == GLFW_KEY_LEFT)
        camera.translateX(0.5f);
    else if (key == GLFW_KEY_UP)
        camera.translateY(0.5f);
    else if (key == GLFW_KEY_DOWN)
        camera.translateY(-0.5f);
    else if (key == GLFW_KEY_W)
        camera.translateForward(0.5f);
    else if (key == GLFW_KEY_S)
        camera.translateForward(-0.5f);
    else if (key == GLFW_KEY_L)
        toggleLight();
    else if (key == GLFW_KEY_F)
        throwFood();
    else if (key == GLFW_KEY_ESCAPE)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    else
        std::cout << key;
}

/*
#Remove the old build folder:
    rm -rf build

#Generate a fresh build configuration:
    cmake -S . -B build


#Compile:
    cmake --build build -j$(nproc)

#Run:
    ./build/bin/app
*/

/*
cmake --build build && ./build/bin/app
*/