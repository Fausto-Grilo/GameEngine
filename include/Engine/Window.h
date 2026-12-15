#pragma once
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

class Window {
private:
    GLFWwindow* window = nullptr;

    int width;
    int height;

    Window(); // Construtor privado

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    static Window* instance;

    static void framebufferSizeCallback(
        GLFWwindow* window,
        int width,
        int height
    );

public:
    static Window& getInstance();

    void create(int width, int height, const char* title);

    int getWidth() const;
    int getHeight() const;

    float getAspectRatio() const;

    GLFWwindow* getNativeWindow() const;
};