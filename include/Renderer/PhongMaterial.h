#pragma once

#include "Renderer/Material.h"
#include "Renderer/Texture.h"
#include <glm/gtc/type_ptr.hpp>

class PhongMaterial final : public Material {
private:
    int ambientLoc = -1;
    int diffuseColorLoc = -1;
    int diffuseTextureLoc = -1;
    int hasDiffuseTextureLoc = -1;
    int specularValueLoc = -1;
    int specularTextureLoc = -1;
    int hasSpecularTextureLoc = -1;
    int shininessLoc = -1;
    int viewPosLoc = -1;
    int lightPositionLoc = -1;
    int lightAmbientLoc = -1;
    int lightDiffuseLoc = -1;
    int lightSpecularLoc = -1;

public:
    Texture* diffuseTexture = nullptr;
    Texture* specularTexture = nullptr;
    glm::vec3 ambient = glm::vec3(1.0f);
    glm::vec3 diffuseColor = glm::vec3(1.0f);
    glm::vec3 specularValue = glm::vec3(1.0f);
    float shininess = 32.0f;

    explicit PhongMaterial(
        Shader* shader,
        Texture* diffuseTexture = nullptr,
        Texture* specularTexture = nullptr,
        const glm::vec3& ambient = glm::vec3(1.0f),
        float shininess = 32.0f,
        const glm::vec3& diffuseColor = glm::vec3(1.0f),
        const glm::vec3& specularValue = glm::vec3(1.0f)
    ) : Material(shader),
        diffuseTexture(diffuseTexture),
        specularTexture(specularTexture),
        ambient(ambient),
        diffuseColor(diffuseColor),
        specularValue(specularValue),
        shininess(shininess) {
        if (!shader)
            return;

        shader->use();
        const unsigned int program = shader->getID();
        ambientLoc = glGetUniformLocation(program, "material.ambient");
        diffuseColorLoc = glGetUniformLocation(program, "material.diffuseColor");
        diffuseTextureLoc = glGetUniformLocation(program, "material.diffuse");
        hasDiffuseTextureLoc = glGetUniformLocation(program, "material.hasDiffuseTexture");
        specularValueLoc = glGetUniformLocation(program, "material.specularValue");
        specularTextureLoc = glGetUniformLocation(program, "material.specular");
        hasSpecularTextureLoc = glGetUniformLocation(program, "material.hasSpecularTexture");
        shininessLoc = glGetUniformLocation(program, "material.shininess");
        viewPosLoc = glGetUniformLocation(program, "viewPos");
        lightPositionLoc = glGetUniformLocation(program, "light.position");
        lightAmbientLoc = glGetUniformLocation(program, "light.ambient");
        lightDiffuseLoc = glGetUniformLocation(program, "light.diffuse");
        lightSpecularLoc = glGetUniformLocation(program, "light.specular");
    }

    void bind(const MaterialRenderContext& context) const override {
        Shader* shader = getShader();
        if (!shader)
            return;

        shader->use();
        if (diffuseTexture)
            diffuseTexture->bind(0);
        if (specularTexture)
            specularTexture->bind(1);

        if (diffuseTextureLoc != -1)
            glUniform1i(diffuseTextureLoc, 0);
        if (specularTextureLoc != -1)
            glUniform1i(specularTextureLoc, 1);
        if (ambientLoc != -1)
            glUniform3fv(ambientLoc, 1, glm::value_ptr(ambient));
        if (diffuseColorLoc != -1)
            glUniform3fv(diffuseColorLoc, 1, glm::value_ptr(diffuseColor));
        if (hasDiffuseTextureLoc != -1)
            glUniform1i(hasDiffuseTextureLoc, diffuseTexture != nullptr);
        if (specularValueLoc != -1)
            glUniform3fv(specularValueLoc, 1, glm::value_ptr(specularValue));
        if (hasSpecularTextureLoc != -1)
            glUniform1i(hasSpecularTextureLoc, specularTexture != nullptr);
        if (shininessLoc != -1)
            glUniform1f(shininessLoc, shininess);
        if (viewPosLoc != -1)
            glUniform3fv(viewPosLoc, 1, glm::value_ptr(context.viewPosition));
        if (lightPositionLoc != -1)
            glUniform3fv(lightPositionLoc, 1, glm::value_ptr(context.lightPosition));
        if (lightAmbientLoc != -1)
            glUniform3fv(lightAmbientLoc, 1, glm::value_ptr(context.lightAmbient));
        if (lightDiffuseLoc != -1)
            glUniform3fv(lightDiffuseLoc, 1, glm::value_ptr(context.lightDiffuse));
        if (lightSpecularLoc != -1)
            glUniform3fv(lightSpecularLoc, 1, glm::value_ptr(context.lightSpecular));
    }
};
