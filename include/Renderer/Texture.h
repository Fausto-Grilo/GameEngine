#pragma once
#include <glad/glad.h>
#include <string>

class Texture {
public:
    unsigned int ID = 0;
    int width = 0, height = 0, channels = 0;

    Texture() = default;
    Texture(const char* path, bool flipY = false);
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    bool loaded() const { return ID != 0; }

    void bind(unsigned int slot = 0) const;
};