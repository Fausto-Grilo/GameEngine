#pragma once

#include "Renderer/Shader.h"
#include "Engine/Scene.h"
#include <glm/glm.hpp>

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

    virtual void bind(const RenderContext& context) const = 0;
};
