#pragma once

#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>

#include "OOP/Component.h"

class Transform : public Component{
    public:
        glm::vec3 position = glm::vec3(0);
        glm::vec3 rotation = glm::vec3(0);
        glm::vec3 scale = glm::vec3(1);

        glm::mat4 getTransformMatrix() const {

            glm::mat4 transform = glm::mat4(1.0f);

            transform = glm::translate(transform, position);

            transform = glm::rotate(transform, glm::radians(rotation.x), glm::vec3(1, 0, 0));
            transform = glm::rotate(transform, glm::radians(rotation.y), glm::vec3(0, 1, 0));
            transform = glm::rotate(transform, glm::radians(rotation.z), glm::vec3(0, 0, 1));

            transform = glm::scale(transform, scale);

            return transform;
        }

        glm::vec3 getForward() const {
            glm::mat4 rotationMatrix(1.0f);

            rotationMatrix = glm::rotate(rotationMatrix, glm::radians(this->rotation.x), glm::vec3(1, 0, 0));
            rotationMatrix = glm::rotate(rotationMatrix, glm::radians(this->rotation.y), glm::vec3(0, 1, 0));
            rotationMatrix = glm::rotate(rotationMatrix, glm::radians(this->rotation.z), glm::vec3(0, 0, 1));

            return glm::normalize(glm::vec3(rotationMatrix * glm::vec4(0, 0, -1, 0)));
        }

        glm::vec3 getRight() const {
            glm::mat4 rotationMatrix(1.0f);

            rotationMatrix = glm::rotate(rotationMatrix, glm::radians(this->rotation.x), glm::vec3(1, 0, 0));
            rotationMatrix = glm::rotate(rotationMatrix, glm::radians(this->rotation.y), glm::vec3(0, 1, 0));
            rotationMatrix = glm::rotate(rotationMatrix, glm::radians(this->rotation.z), glm::vec3(0, 0, 1));

            return glm::normalize(glm::vec3(rotationMatrix * glm::vec4(1, 0, 0, 0)));
        }

        glm::vec3 getPosition() const{
            return position;
        }
};