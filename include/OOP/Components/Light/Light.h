#pragma once

#include "OOP/Component.h"
#include "OOP/Components/Transform/Transform.h"
#include "OOP/GameObject.h"

#include <glm/glm.hpp>

class Light : public Component {
public:
    glm::vec3 color = glm::vec3(1.0f);
    float intensity = 1.0f;

    glm::vec3 getPosition() const {
        const GameObject* object = getGameObject();
        const Transform* transform = object ? object->getComponent<Transform>() : nullptr;
        return transform ? transform->position : glm::vec3(0.0f);
    }
};
