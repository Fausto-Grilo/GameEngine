#pragma once

#include "Renderer/Material.h"

class UnlitMaterial final : public Material {
public:
    explicit UnlitMaterial(Shader* shader) : Material(shader) {}

    void bind(const MaterialRenderContext&) const override {
        if (getShader())
            getShader()->use();
    }
};
