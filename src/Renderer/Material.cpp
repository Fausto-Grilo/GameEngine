
#include "Renderer/Material.h"

#include <glad/glad.h>
#include "utils/images/stb_image.h"

#include <iostream>

Material::Material(Shader& shader, const char* texturePath, bool invertY)
    : shader(shader),
      textureID(0),
      textureLocation(shader.getUniformLocation("ourTexture")),
      invertY(invertY) {

    loadTexture(texturePath);
}

void Material::loadTexture(const char* texturePath) {

    int width, height, nrChannels;

    if(invertY)stbi_set_flip_vertically_on_load(true);


    unsigned char* data = stbi_load(
        texturePath,
        &width,
        &height,
        &nrChannels,
        0
    );

    if (!data) {
        std::cerr << "Failed to load texture: "
                  << texturePath << '\n';
        return;
    }



    GLenum format;

    switch (nrChannels) {
        case 1:
            format = GL_RED;
            break;

        case 3:
            format = GL_RGB;
            break;

        case 4:
            format = GL_RGBA;
            break;

        default:
            std::cerr << "Unsupported texture format\n";
            stbi_image_free(data);
            return;
    }

    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR_MIPMAP_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        format,
        width,
        height,
        0,
        format,
        GL_UNSIGNED_BYTE,
        data
    );

    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);

    glBindTexture(GL_TEXTURE_2D, 0);
}

Material::~Material() {

    if (textureID != 0) {
        glDeleteTextures(1, &textureID);
    }
}

unsigned int Material::getShaderID() const {
    return shader.getID();
}

unsigned int Material::getTextureID() const {
    return textureID;
}

int Material::getTextureLocation() const {
    return textureLocation;
}

void Material::bind() const {
    shader.use();
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);
    if (textureLocation != -1) {
        glUniform1i(textureLocation, 0);
    }
}
