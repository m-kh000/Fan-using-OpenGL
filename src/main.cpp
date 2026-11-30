#include "gfx.h"
#include "Cuboid.h"
#include "Light.h"
#include "Fan.h"
#include "../include/Texture.h"

Fan fan = Fan();

float transX = 0, transY = 0, transZ = 0;
float rotX = 0, rotY = 0;
bool isOpenning = false, isClosing = false, withHandle = false, withLight = true;
float openning = fan.maxOpenning;
bool isDragging = false;
double lastMouseX = 0.0, lastMouseY = 0.0;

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
    GLFWwindow *window = glfwCreateWindow(800, 800, "Fan", nullptr, nullptr);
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

    Light::lightFirstInit();
    Light::setLightPos(-6, 6, -16);
    unsigned int x = LoadTexture("assets/textures/wood 5.jpg");
    unsigned int x2 = LoadTexture("assets/textures/fab50.jpg");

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
        gluPerspective(45.0, (double)width / (double)height, 0.1, 100.0);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        // move the camera back
        glTranslatef(transY, transX, transZ);
        Light::setLightPos(-6, 6, -16);
        // no traslations

        glTranslatef(0.0f, -3.0f, -20.0f);
        glPushMatrix();
        glTranslatef(fan.center.x, fan.center.y, fan.center.z);
        glRotatef(rotY, 1.0f, 0.0f, 0.0f);
        glRotatef(rotX, 0.0f, 1.0f, 0.0f);
        glTranslatef(-fan.center.x, -fan.center.y, -fan.center.z);

        // with translations
        if (isOpenning)
        {
            if (openning < fan.maxOpenning)
                openning++;
            else
                isOpenning = false;
        }
        if (isClosing)
        {
            if (openning > 0)
                openning--;
            else
                isClosing = false;
        }

        fan.setOpenning(openning);
        fan.draw(x, x2, withHandle);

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
        rotX += dx * 0.5f;
        rotY += dy;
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

void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    if (action != GLFW_PRESS && action != GLFW_REPEAT)
        return;

    if (key == GLFW_KEY_RIGHT)
        transY -= 0.5f;
    else if (key == GLFW_KEY_LEFT)
        transY += 0.5f;
    else if (key == GLFW_KEY_UP)
        transX -= 0.5f;
    else if (key == GLFW_KEY_DOWN)
        transX += 0.5f;
    else if (key == 87)
        transZ += 0.5;
    else if (key == 83)
        transZ -= 0.5;
    else if (key == 45)
        openning = std::max(openning - 3, 0.0f);
    else if (key == 61)
        openning = std::min(openning + 3, fan.maxOpenning);
    else if (key == 79)
    {
        isOpenning = true;
        isClosing = false;
    }
    else if (key == 67)
    {
        isClosing = true;
        isOpenning = false;
    }
    else if (key == 72)
        withHandle = !withHandle;
    else if (key == 76)
        toggleLight();
    else if (key == GLFW_KEY_ESCAPE)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    else
        std::cout << key;
}

void toggleLight()
{
    if (withLight)
    {
        withLight = false;
        Light::lightDisable();
    }
    else
    {
        withLight = true;
        Light::lightEnable();
    }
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