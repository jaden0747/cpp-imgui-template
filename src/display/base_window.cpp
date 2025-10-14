#include "display/base_window.hpp"
#include "log/log.h"
#include <iostream>

BaseWindow::BaseWindow()
{
}

BaseWindow::BaseWindow(int width, int height, std::string title)
{
    this->windowWidth  = width;
    this->windowHeight = height;
    this->windowTitle  = title;
}

int BaseWindow::Run()
{
    // Iniialize GLFW
    glfwInit();

    // Run initialisation logic
    Initialize();

    // Create GLFW Window
    windowHandle = glfwCreateWindow(this->windowWidth, this->windowHeight, this->windowTitle.c_str(), NULL, NULL);
    if (windowHandle == NULL)
    {
        LOG_ERROR("Failed to create GLFW window");
        glfwTerminate();
        return -1;
    }

    // Set opengl context
    glfwMakeContextCurrent(windowHandle);

    // Attempt to load using glad
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        LOG_ERROR("Failed to initialize GLAD");
        return -1;
    }
    LOG_INFO("Successfully initialized window");
    // Runs load content which might include stuff that requires an opengl context
    LoadContent();

    // Main game loop
    while (!glfwWindowShouldClose(windowHandle))
    {
        Update();
        Render();
    }

    // Unload and destroy
    Unload();
    glfwDestroyWindow(windowHandle);
    glfwTerminate();
    return 0;
}
