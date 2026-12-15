#pragma once

#include "OOP/Component.h"
#include "OOP/GameObject.h"
#include "OOP/Components/Transform/Transform.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera : public Component {

private:

    float fov = 45.0f;
    float nearPlane = 0.1f;
    float farPlane = 100.0f;


public:

    Camera(float fov = 45.0f,
           float nearPlane = 0.1f,
           float farPlane = 100.0f)
        : fov(fov),
          nearPlane(nearPlane),
          farPlane(farPlane) {}

    glm::mat4 getProjectionMatrix() const {

        float aspectRatio = Window::getInstance().getAspectRatio();


        return glm::perspective(
            glm::radians(fov),
            aspectRatio,
            nearPlane,
            farPlane
        );
    }

    glm::mat4 getViewMatrix() const {

        const GameObject* object = getGameObject();

        if (!object)
            return glm::mat4(1.0f);
            
        const Transform* transform = getGameObject()->getComponent<Transform>();

        if (!transform)
            return glm::mat4(1.0f);

        return glm::inverse(transform->getTransformMatrix());
    }

    glm::vec3 getPosition() const {
        const GameObject* object = getGameObject();
        if (!object)
            return glm::vec3(0.0f);

        const Transform* transform = object->getComponent<Transform>();
        return transform ? transform->position : glm::vec3(0.0f);
    }
    
};