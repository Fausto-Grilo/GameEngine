#pragma once
#include "Renderer/Material.h"

class Mesh {
private:
    unsigned int VBO;
    unsigned int VAO;
    unsigned int EBO;

    unsigned int indexCount;
    Material& material;

public:
    Mesh(
        const float vertices[],
        unsigned int vertexCount,
        const unsigned int indices[],
        unsigned int indexCount,
        Material& material
    );

    void render();
};