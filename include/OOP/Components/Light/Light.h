#pragma once

#include "OOP/Component.h"
#include "OOP/Components/Transform/Transform.h"
#include "OOP/GameObject.h"

#include <glm/glm.hpp>

enum class LightType {
    Directional = 0,
    Point = 1,
    Spot = 2
};





class Light : public Component {
public:

    LightType type;

    glm::vec3 ambient = glm::vec3(0.1f);
    glm::vec3 diffuse = glm::vec3(1.0f);
    glm::vec3 specular = glm::vec3(1.0f);
    float intensity = 1.0f;
    float range = 50.0f;
    float innerCutoff = 12.5f;
    float outerCutoff = 17.5f;

    glm::vec3 getPosition() const {
        const GameObject* object = getGameObject();
        const Transform* transform = object ? object->getComponent<Transform>() : nullptr;
        return transform ? transform->position : glm::vec3(0.0f);
    }

    LightType getType(){
        return type;
    }

    glm::vec3 getAmbient(){return ambient;}
    glm::vec3 getDiffuse(){return diffuse;}
    glm::vec3 getSpecular(){return specular;}


};
