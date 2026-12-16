#pragma once

#include "OOP/Component.h"
#include "OOP/Components/Transform/Transform.h"
#include "OOP/GameObject.h"

#include <glm/glm.hpp>
#include <cmath>

enum class LightType {
    Directional = 0,
    Point = 1,
    Spot = 2
};





class Light : public Component {
private:
    LightType type = LightType::Point;
    glm::vec3 ambient = glm::vec3(0.1f);
    glm::vec3 diffuse = glm::vec3(1.0f);
    glm::vec3 specular = glm::vec3(1.0f);
    float intensity = 1.0f;
    float range = 50.0f;
    float innerCutoff = 12.5f;
    float outerCutoff = 17.5f;

    static bool isValidColor(const glm::vec3& color) {
        return std::isfinite(color.x) && color.x >= 0.0f &&
               std::isfinite(color.y) && color.y >= 0.0f &&
               std::isfinite(color.z) && color.z >= 0.0f;
    }

public:
    bool setType(LightType value) {
        switch (value) {
        case LightType::Directional:
        case LightType::Point:
        case LightType::Spot:
            type = value;
            return true;
        }
        return false;
    }

    bool setAmbient(const glm::vec3& value) {
        if (!isValidColor(value))
            return false;
        ambient = value;
        return true;
    }

    bool setDiffuse(const glm::vec3& value) {
        if (!isValidColor(value))
            return false;
        diffuse = value;
        return true;
    }

    bool setSpecular(const glm::vec3& value) {
        if (!isValidColor(value))
            return false;
        specular = value;
        return true;
    }

    bool setIntensity(float value) {
        if (!std::isfinite(value) || value < 0.0f)
            return false;
        intensity = value;
        return true;
    }

    bool setRange(float value) {
        if (!std::isfinite(value) || value <= 0.0f)
            return false;
        range = value;
        return true;
    }

    bool setSpotCutoffs(float inner, float outer) {
        if (!std::isfinite(inner) || !std::isfinite(outer) ||
            inner < 0.0f || outer > 90.0f || inner > outer)
            return false;
        innerCutoff = inner;
        outerCutoff = outer;
        return true;
    }

    glm::vec3 getPosition() const {
        const GameObject* object = getGameObject();
        const Transform* transform = object ? object->getComponent<Transform>() : nullptr;
        return transform ? transform->getPosition() : glm::vec3(0.0f);
    }

    LightType getType() const {
        return type;
    }

    glm::vec3 getAmbient() const { return ambient; }
    glm::vec3 getDiffuse() const { return diffuse; }
    glm::vec3 getSpecular() const { return specular; }
    float getIntensity() const { return intensity; }
    float getRange() const { return range; }
    float getInnerCutoff() const { return innerCutoff; }
    float getOuterCutoff() const { return outerCutoff; }
};
