#pragma once

#include "OOP/Component.h"
#include "OOP/GameObject.h"
#include "OOP/Components/InputSystem/InputSystem.h"
#include "OOP/Components/Transform/Transform.h"

#include <glm/glm.hpp>

class CameraMovement final : public Component {
private:
    float moveSpeed;
    float mouseSensitivity;
    glm::dvec2 lastMousePosition = glm::dvec2(0.0);
    bool hasLastMousePosition = false;

public:
    explicit CameraMovement(float moveSpeed = 5.0f, float mouseSensitivity = 0.1f)
        : moveSpeed(moveSpeed), mouseSensitivity(mouseSensitivity) {}

    void start() override {
        InputSystem& input = InputSystem::getInstance();
        input.setCursorCaptured(true);
        lastMousePosition = input.getMousePosition();
        hasLastMousePosition = true;
    }

    void update(float dt) override {
        GameObject* gameObject = getGameObject();
        if (!gameObject)
            return;

        Transform* transform = gameObject->getComponent<Transform>();
        if (!transform)
            return;

        const InputSystem& input = InputSystem::getInstance();
        const glm::dvec2 mousePosition = input.getMousePosition();
        if (hasLastMousePosition) {
            const glm::dvec2 mouseDelta = mousePosition - lastMousePosition;
            transform->rotation.y -= static_cast<float>(mouseDelta.x) * mouseSensitivity;
            transform->rotation.x = glm::clamp(
                transform->rotation.x - static_cast<float>(mouseDelta.y) * mouseSensitivity,
                -89.0f,
                89.0f
            );
        }
        lastMousePosition = mousePosition;
        hasLastMousePosition = true;

        

        glm::vec3 forward = transform->getForward();
        glm::vec3 right = transform->getRight();

        glm::vec3 movement(0.0f);
        if (input.isKeyPressed(GLFW_KEY_W))
            movement += forward;
        if (input.isKeyPressed(GLFW_KEY_S))
            movement -= forward;
        if (input.isKeyPressed(GLFW_KEY_D))
            movement += right;
        if (input.isKeyPressed(GLFW_KEY_A))
            movement -= right;
        if (input.isKeyPressed(GLFW_KEY_SPACE))
            movement.y += 1.0f;
        if (input.isKeyPressed(GLFW_KEY_LEFT_CONTROL))
            movement.y -= 1.0f;

        const float movementLength = glm::length(movement);
        if (movementLength > 0.0f)
            transform->position += movement / movementLength * moveSpeed * dt;
    }
};