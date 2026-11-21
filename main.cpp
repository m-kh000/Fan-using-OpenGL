#include "gfx.h"
#include "Cuboid.h"
#include "Light.h"
#include "Fan.h"
#include <cstdlib>
#include <iostream>

Fan fan = Fan();

float rotX = 0,o=140;
float rotY = 0;
float further = 0;
bool   isDragging = false;
double lastMouseX = 0.0, lastMouseY = 0.0;

void cursorPositionCallback(GLFWwindow* window, double xposition, double yposition)
{
    if (isDragging)
    {
        float dx = static_cast<float>(xposition - lastMouseX);
        float dy = static_cast<float>(yposition - lastMouseY);
        rotY += dx * 0.5f;
        rotX += dy * 0.5f;
    }
    lastMouseX = xposition;
    lastMouseY = yposition;
}

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        if (action == GLFW_PRESS)        isDragging = true;
        else if (action == GLFW_RELEASE) isDragging = false;
    }
}

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (action != GLFW_PRESS && action != GLFW_REPEAT)
        return;

    if      (key == GLFW_KEY_RIGHT)  rotY += 5.0f;
    else if (key == GLFW_KEY_LEFT)   rotY -= 5.0f;
    else if (key == GLFW_KEY_UP)     rotX -= 5.0f;
    else if (key == GLFW_KEY_DOWN)   rotX += 5.0f;
    else if (key == 79)   o-=3;
    else if (key == 79)   o+=3;
    else if (key == 87)   further -= 0.4;
    else if (key == 83)   further += 0.4;
    else if (key == GLFW_KEY_ESCAPE) glfwSetWindowShouldClose(window, GLFW_TRUE);
    else std::cout<<key;
}

int main()
{
    if (!glfwInit())
        return EXIT_FAILURE;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    GLFWwindow* window = glfwCreateWindow(800, 800, "Cuboid", nullptr, nullptr);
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


    Light::setLightPos(0,1,-4);
    Light::lightInit();

    while (!glfwWindowShouldClose(window))
    {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        if (height == 0) height = 1;

        glViewport(0, 0, width, height);
        glClearColor(0.06f, 0.07f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(45.0, (double)width / (double)height, 0.1, 100.0);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glTranslatef(0.0f, 0.0f, -30.0f);            // move the camera back

        //no traslations
        Light::drawLightSource();

        // glTranslatef(cuboid.center.x, cuboid.center.y, cuboid.center.z);
        // glRotatef(10, 1.0f, 0.0f, 0.0f);
        // glRotatef(20, 0.0f, 1.0f, 0.0f);
        // glTranslatef(-cuboid.center.x, -cuboid.center.y, -cuboid.center.z);

        glTranslatef(rotY/100,-rotX/100,further);
        
        //with translations
        fan.setOpenning(o);
        fan.draw();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return EXIT_SUCCESS;
}

/*
cmake --build build && ./build/bin/app
*/