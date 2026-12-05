#include "helpers/gfx.h"
#include "objects/Cuboid.h"
#include "objects/Skybox.h"
#include "helpers/Light.h"
#include "helpers/Camera.h"
#include "../include/Texture.h"
#include "objects/fish/FishTank.h"
#include "objects/fish/FishBody.h"
#include "objects/fish/FishTail.h"
#include "objects/fish/Fish.h"
#include "objects/fish/FishFins.h"
#include <filesystem>

FishTank ft(32.0f, 24.0f, 20.0f, Point(0.0f, 0.0f, 0.0f), 0.4 , 0.2f);



FishBody fb1(
    0.4f,
    {
        Point(3.5f,  0.45f, 0.0f),
        Point(3.0f,  0.65f, 0.0f),
        Point(2.5f,  0.85f, 0.0f),
        Point(1.9f,  1.00f, 0.0f),
        Point(1.3f,  1.05f, 0.0f),
        Point(0.8f,  0.90f, 0.0f),
        Point(0.3f,  0.60f, 0.0f),
        Point(0.0f,  0.25f, 0.0f),
        Point(0.2f, -0.15f, 0.0f),
        Point(0.6f, -0.55f, 0.0f),
        Point(1.2f, -0.85f, 0.0f),
        Point(1.9f, -0.90f, 0.0f),
        Point(2.6f, -0.70f, 0.0f),
        Point(3.1f, -0.50f, 0.0f),
        Point(3.5f, -0.35f, 0.0f)
    },
    Point(1.8f, 0.0f, 0.0f)
);

FishTail ft1(1.2f, 1.1f, 0.35f);
FishFins ff1(0.7f, 0.6f);
Fish f1(fb1, ft1, ff1, Color(0.9f, 0.18f, 0.12f));

FishBody fb2(
    0.3f,
    {
        Point(4.0f,  0.30f, 0.0f),
        Point(3.5f,  0.50f, 0.0f),
        Point(3.0f,  0.65f, 0.0f),
        Point(2.4f,  0.75f, 0.0f),
        Point(1.8f,  0.80f, 0.0f),
        Point(1.2f,  0.70f, 0.0f),
        Point(0.7f,  0.50f, 0.0f),
        Point(0.2f,  0.25f, 0.0f),
        Point(0.0f,  0.05f, 0.0f),
        Point(0.3f, -0.15f, 0.0f),
        Point(0.8f, -0.35f, 0.0f),
        Point(1.4f, -0.50f, 0.0f),
        Point(2.0f, -0.48f, 0.0f),
        Point(2.7f, -0.38f, 0.0f),
        Point(3.4f, -0.25f, 0.0f),
        Point(4.0f, -0.18f, 0.0f)
    },
    Point(2.0f, 0.0f, 0.0f)
);

FishTail ft2(1.4f, 0.9f, 0.15f);
FishFins ff2(0.5f, 0.35f);
Fish f2(fb2, ft2, ff2, Color(0.12f, 0.55f, 0.9f));
FishBody fb3(
    0.3f,
    {
        Point(3.2f,  0.35f, 0.0f),
        Point(2.8f,  0.65f, 0.0f),
        Point(2.3f,  1.05f, 0.0f),
        Point(1.8f,  1.40f, 0.0f),
        Point(1.3f,  1.55f, 0.0f),
        Point(0.8f,  1.45f, 0.0f),
        Point(0.4f,  1.10f, 0.0f),
        Point(0.1f,  0.65f, 0.0f),
        Point(0.0f,  0.15f, 0.0f),
        Point(0.2f, -0.35f, 0.0f),
        Point(0.5f, -0.90f, 0.0f),
        Point(1.0f, -1.35f, 0.0f),
        Point(1.5f, -1.45f, 0.0f),
        Point(2.0f, -1.20f, 0.0f),
        Point(2.5f, -0.75f, 0.0f),
        Point(2.9f, -0.40f, 0.0f),
        Point(3.2f, -0.25f, 0.0f)
    },
    Point(1.8f, 0.0f, 0.0f)
);

FishTail ft3(0.8f, 0.7f, 0.15f);
FishFins ff3(1.0f, 1.1f);
Fish f3(fb3, ft3, ff3, Color(0.25f, 0.75f, 0.28f));
FishBody fb4(
    0.3f,
    {
        Point(3.0f,  0.35f, 0.0f),
        Point(2.7f,  0.60f, 0.0f),
        Point(2.3f,  0.80f, 0.0f),
        Point(1.8f,  0.95f, 0.0f),
        Point(1.3f,  0.98f, 0.0f),
        Point(0.9f,  0.85f, 0.0f),
        Point(0.6f,  0.65f, 0.0f),
        Point(0.3f,  0.45f, 0.0f),
        Point(0.0f,  0.20f, 0.0f),
        Point(0.2f, -0.10f, 0.0f),
        Point(0.5f, -0.40f, 0.0f),
        Point(0.9f, -0.65f, 0.0f),
        Point(1.4f, -0.75f, 0.0f),
        Point(1.9f, -0.70f, 0.0f),
        Point(2.4f, -0.55f, 0.0f),
        Point(2.8f, -0.35f, 0.0f),
        Point(3.0f, -0.20f, 0.0f)
    },
    Point(1.5f, 0.0f, 0.0f)
);

FishTail ft4(0.9f, 0.7f, 0.2f);
FishFins ff4(0.6f, 0.5f);
Fish f4(fb4, ft4, ff4, Color(0.95f, 0.62f, 0.12f));
FishBody fb5(
    0.4f,
    {
        Point(3.8f,  0.35f, 0.0f),
        Point(3.3f,  0.55f, 0.0f),
        Point(2.8f,  0.70f, 0.0f),
        Point(2.2f,  0.75f, 0.0f),
        Point(1.6f,  0.72f, 0.0f),
        Point(1.0f,  0.65f, 0.0f),
        Point(0.5f,  0.55f, 0.0f),
        Point(0.2f,  0.40f, 0.0f),
        Point(0.0f,  0.15f, 0.0f),
        Point(0.1f, -0.15f, 0.0f),
        Point(0.4f, -0.40f, 0.0f),
        Point(0.9f, -0.50f, 0.0f),
        Point(1.5f, -0.48f, 0.0f),
        Point(2.1f, -0.42f, 0.0f),
        Point(2.7f, -0.35f, 0.0f),
        Point(3.3f, -0.25f, 0.0f),
        Point(3.8f, -0.15f, 0.0f)
    },
    Point(1.8f, 0.0f, 0.0f)
);

FishTail ft5(1.0f, 0.8f, 0.2f);
FishFins ff5(0.7f, 0.5f);
Fish f5(fb5, ft5, ff5, Color(0.7f, 0.25f, 0.78f));










Camera camera;
float rotX=0,rotY=0;
bool isDragging = false;
double lastMouseX = 0.0, lastMouseY = 0.0;
double fishAngle = 0.0;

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

    Light::lightFirstInit();
    Light::setLightPos(-6, 6, -16);
    camera.translateForward(-70);
    unsigned int woodTexture = LoadTexture((std::filesystem::path(ASSET_DIR) / "textures/wood 5.jpg").string());
    unsigned int fabricTexture = LoadTexture((std::filesystem::path(ASSET_DIR) / "textures/fab50.jpg").string());

    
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

        skybox.draw();

        glPushMatrix();
        fishAngle += 0.07;
        glTranslated(0,-7,0);
        f1.draw(fishAngle,Cuboid(26.0f, 24.0f, 14.0f, Point(0.0f, 0.0f, 0.0f)));
        glTranslated(0,4,0);
        f2.draw(fishAngle,Cuboid(26.0f, 24.0f, 14.0f, Point(0.0f, 0.0f, 0.0f)));
        glTranslated(0,4,0);
        f3.draw(fishAngle,Cuboid(26.0f, 24.0f, 14.0f, Point(0.0f, 0.0f, 0.0f)));
        glTranslated(0,4,0);
        f4.draw(fishAngle,Cuboid(26.0f, 24.0f, 14.0f, Point(0.0f, 0.0f, 0.0f)));
        glTranslated(0,4,0);
        f5.draw(fishAngle,Cuboid(26.0f, 24.0f, 14.0f, Point(0.0f, 0.0f, 0.0f)));
        glPopMatrix();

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
    // else if (key == 76)
        // toggleLight();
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