#pragma once
#include "Renderer/Shader.h"
#include "Renderer/Texture.h"

struct Material {
    Shader* shader = nullptr;
    Texture* texture = nullptr;

    Material() = default;
    Material(Shader* s, Texture* t) : shader(s), texture(t) {}

    void bind() const {
        if (shader) shader->use();
        if (texture) texture->bind(0);
    }
};