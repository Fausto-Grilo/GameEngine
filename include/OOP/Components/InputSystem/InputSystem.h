#pragma once

#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

class InputSystem final {
private:
    GLFWwindow* window = nullptr;

    InputSystem() = default;
    InputSystem(const InputSystem&) = delete;
    InputSystem& operator=(const InputSystem&) = delete;

public:
    static InputSystem& getInstance() {
        static InputSystem instance;
        return instance;
    }

    void initialize(GLFWwindow* window) {
        this->window = window;
    }

    void setCursorCaptured(bool captured) const {
        if (window)
            glfwSetInputMode(window, GLFW_CURSOR, captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    }

    bool isKeyPressed(int key) const {
        return window && glfwGetKey(window, key) == GLFW_PRESS;
    }

    bool isMouseButtonPressed(int button) const {
        return window && glfwGetMouseButton(window, button) == GLFW_PRESS;
    }

    glm::dvec2 getMousePosition() const {
        if (!window)
            return glm::dvec2(0.0);

        glm::dvec2 position;
        glfwGetCursorPos(window, &position.x, &position.y);
        return position;
    }
};