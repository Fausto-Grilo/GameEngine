#pragma once

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <string>

class Window
{
private:
    GLFWwindow *window;
    int width;
    int height;
    std::string title;

public:
    Window(int width, int height, const char *title);
    ~Window();
    GLFWwindow *getWindow();
};
