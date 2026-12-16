#pragma once

#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

class InputSource {
public:
    virtual ~InputSource() = default;

    virtual void setCursorCaptured(bool captured) const = 0;
    virtual bool isKeyPressed(int key) const = 0;
    virtual bool isMouseButtonPressed(int button) const = 0;
    virtual glm::dvec2 getMousePosition() const = 0;
};

class InputSystem final : public InputSource {
private:
    GLFWwindow* window;
    InputSystem(const InputSystem&) = delete;
    InputSystem& operator=(const InputSystem&) = delete;

public:
    explicit InputSystem(GLFWwindow* window) : window(window) {}

    void setCursorCaptured(bool captured) const override {
        if (window)
            glfwSetInputMode(window, GLFW_CURSOR, captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    }

    bool isKeyPressed(int key) const override {
        return window && glfwGetKey(window, key) == GLFW_PRESS;
    }

    bool isMouseButtonPressed(int button) const override {
        return window && glfwGetMouseButton(window, button) == GLFW_PRESS;
    }

    glm::dvec2 getMousePosition() const override {
        if (!window)
            return glm::dvec2(0.0);

        glm::dvec2 position;
        glfwGetCursorPos(window, &position.x, &position.y);
        return position;
    }
};