
#pragma once

#include "Renderer/Shader.h"

class Material {
private:
    Shader& shader;

    unsigned int textureID;
    int textureLocation;
    bool invertY;

    void loadTexture(const char* texturePath);

public:
    Material(Shader& shader, const char* texturePath, bool invertY);
    ~Material();

    // Prevent accidental copying of OpenGL resources
    Material(const Material&) = delete;
    Material& operator=(const Material&) = delete;

    // Allow move semantics
    Material(Material&&) = default;
    Material& operator=(Material&&) = default;

    void bind() const;
    unsigned int getShaderID() const;
    unsigned int getTextureID() const;
    int getTextureLocation() const;
};
