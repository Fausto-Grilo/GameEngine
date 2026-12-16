#pragma once

#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>

#include "OOP/Component.h"

#include <cmath>

class Transform : public Component {
private:
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 rotation = glm::vec3(0.0f);
    glm::vec3 scale = glm::vec3(1.0f);

    static bool isFiniteVector(const glm::vec3& value) {
        return std::isfinite(value.x) &&
               std::isfinite(value.y) &&
               std::isfinite(value.z);
    }

public:
    bool setPosition(const glm::vec3& value) {
        if (!isFiniteVector(value))
            return false;
        position = value;
        return true;
    }

    bool setRotation(const glm::vec3& value) {
        if (!isFiniteVector(value))
            return false;
        rotation = value;
        return true;
    }

    bool setScale(const glm::vec3& value) {
        if (!isFiniteVector(value))
            return false;
        scale = value;
        return true;
    }

    glm::vec3 getPosition() const {
        return position;
    }

    glm::vec3 getRotation() const {
        return rotation;
    }

    glm::vec3 getScale() const {
        return scale;
    }

    glm::mat4 getTransformMatrix() const {
        glm::mat4 transform(1.0f);
        transform = glm::translate(transform, position);
        transform = glm::rotate(transform, glm::radians(rotation.x), glm::vec3(1, 0, 0));
        transform = glm::rotate(transform, glm::radians(rotation.y), glm::vec3(0, 1, 0));
        transform = glm::rotate(transform, glm::radians(rotation.z), glm::vec3(0, 0, 1));
        return glm::scale(transform, scale);
    }

    glm::vec3 getForward() const {
        glm::mat4 rotationMatrix(1.0f);
        rotationMatrix = glm::rotate(rotationMatrix, glm::radians(rotation.x), glm::vec3(1, 0, 0));
        rotationMatrix = glm::rotate(rotationMatrix, glm::radians(rotation.y), glm::vec3(0, 1, 0));
        rotationMatrix = glm::rotate(rotationMatrix, glm::radians(rotation.z), glm::vec3(0, 0, 1));
        return glm::normalize(glm::vec3(rotationMatrix * glm::vec4(0, 0, -1, 0)));
    }

    glm::vec3 getRight() const {
        glm::mat4 rotationMatrix(1.0f);
        rotationMatrix = glm::rotate(rotationMatrix, glm::radians(rotation.x), glm::vec3(1, 0, 0));
        rotationMatrix = glm::rotate(rotationMatrix, glm::radians(rotation.y), glm::vec3(0, 1, 0));
        rotationMatrix = glm::rotate(rotationMatrix, glm::radians(rotation.z), glm::vec3(0, 0, 1));
        return glm::normalize(glm::vec3(rotationMatrix * glm::vec4(1, 0, 0, 0)));
    }
};