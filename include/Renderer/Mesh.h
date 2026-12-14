#pragma once
#include <glad/glad.h>

class Mesh {
private:
    unsigned int VAO = 0, VBO = 0, EBO = 0;
    unsigned int indexCount = 0;

public:
    Mesh() = default;
    Mesh(const float* vertices, unsigned int vertexCount, const unsigned int* indices, unsigned int indexCount);
    ~Mesh();

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    void draw() const;
};