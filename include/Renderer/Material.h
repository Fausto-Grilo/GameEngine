#pragma once

#include "Renderer/Shader.h"
#include <glm/glm.hpp>

struct MaterialRenderContext {
    glm::vec3 viewPosition = glm::vec3(0.0f);
    glm::vec3 lightPosition = glm::vec3(0.0f);
    glm::vec3 lightAmbient = glm::vec3(0.0f);
    glm::vec3 lightDiffuse = glm::vec3(0.0f);
    glm::vec3 lightSpecular = glm::vec3(0.0f);
};

class Material {
private:
    Shader* shader;

protected:
    explicit Material(Shader* shader) : shader(shader) {}

public:
    virtual ~Material() = default;

    Shader* getShader() const {
        return shader;
    }

    virtual void bind(const MaterialRenderContext& context) const = 0;
};
