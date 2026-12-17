#include "Engine/Window.h"
#include <iostream>
#include <glad/glad.h>

Window& Window::getInstance() {
    static Window instance;
    return instance;
}

Window::Window() : width(800), height(600) {}

void Window::create(int width, int height, const char* title) {
    this->width = width;
    this->height = height;

    

    window = glfwCreateWindow(width, height, title, nullptr, nullptr);

    if (!window) {
        const char* description = nullptr;
        const int error = glfwGetError(&description);
        std::cerr << "Failed to create GLFW window";
        if (error != GLFW_NO_ERROR && description)
            std::cerr << ": " << description;
        std::cerr << '\n';
        return;
    }

    glfwSetWindowUserPointer(window, this);

    glfwSetFramebufferSizeCallback(
        window,
        framebufferSizeCallback
    );
}

void Window::framebufferSizeCallback(
    GLFWwindow* window,
    int width,
    int height
) {
    Window* instance = static_cast<Window*>(
        glfwGetWindowUserPointer(window)
    );

    instance->width = width;
    instance->height = height;

    glViewport(0, 0, width, height);
}

float Window::getAspectRatio() const {
    if (height == 0) return 1.0f;

    return static_cast<float>(width) / height;
}

int Window::getWidth() const {
    return width;
}

int Window::getHeight() const {
    return height;
}

GLFWwindow* Window::getNativeWindow() const {
    return window;
}