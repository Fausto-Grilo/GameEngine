#pragma once

#include "Renderer/Material.h"
#include "Renderer/Texture.h"
#include <algorithm>
#include <array>
#include <string>
#include <glm/gtc/type_ptr.hpp>

class PhongMaterial final : public Material {
private:
    struct LightUniformLocations {
        int direction = -1;
        int ambient = -1;
        int diffuse = -1;
        int specular = -1;
        int type = -1;
        int position = -1;
        int intensity = -1;
        int range = -1;
        int innerCutoff = -1;
        int outerCutoff = -1;
    };

    int ambientLoc = -1;
    int diffuseColorLoc = -1;
    int diffuseTextureLoc = -1;
    int hasDiffuseTextureLoc = -1;
    int specularValueLoc = -1;
    int specularTextureLoc = -1;
    int hasSpecularTextureLoc = -1;
    int shininessLoc = -1;
    int viewPosLoc = -1;
    int lightCountLoc = -1;
    std::array<LightUniformLocations, MaxSceneLights> lightLocations;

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
        lightCountLoc = glGetUniformLocation(program, "lightCount");
        for (int i = 0; i < MaxSceneLights; ++i) {
            const std::string prefix = "lights[" + std::to_string(i) + "].";
            LightUniformLocations& locations = lightLocations[i];
            locations.direction = glGetUniformLocation(program, (prefix + "direction").c_str());
            locations.ambient = glGetUniformLocation(program, (prefix + "ambient").c_str());
            locations.diffuse = glGetUniformLocation(program, (prefix + "diffuse").c_str());
            locations.specular = glGetUniformLocation(program, (prefix + "specular").c_str());
            locations.type = glGetUniformLocation(program, (prefix + "type").c_str());
            locations.position = glGetUniformLocation(program, (prefix + "position").c_str());
            locations.intensity = glGetUniformLocation(program, (prefix + "intensity").c_str());
            locations.range = glGetUniformLocation(program, (prefix + "range").c_str());
            locations.innerCutoff = glGetUniformLocation(program, (prefix + "innerCutoff").c_str());
            locations.outerCutoff = glGetUniformLocation(program, (prefix + "outerCutoff").c_str());
        }
    }

    void bind(const RenderContext& context) const override {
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
            glUniform3fv(viewPosLoc, 1, glm::value_ptr(context.cameraPosition));

        const int lightCount = std::min(static_cast<int>(context.lights.size()), MaxSceneLights);
        if (lightCountLoc != -1)
            glUniform1i(lightCountLoc, lightCount);

        for (int i = 0; i < lightCount; ++i) {
            const LightData& light = context.lights[i];
            const LightUniformLocations& locations = lightLocations[i];
            const glm::vec3 direction = glm::length(light.direction) > 0.0f
                ? glm::normalize(light.direction)
                : glm::vec3(0.0f, -1.0f, 0.0f);

            if (locations.direction != -1)
                glUniform3fv(locations.direction, 1, glm::value_ptr(direction));
            if (locations.ambient != -1)
                glUniform3fv(locations.ambient, 1, glm::value_ptr(light.ambient));
            if (locations.diffuse != -1)
                glUniform3fv(locations.diffuse, 1, glm::value_ptr(light.diffuse));
            if (locations.specular != -1)
                glUniform3fv(locations.specular, 1, glm::value_ptr(light.specular));
            if (locations.type != -1)
                glUniform1i(locations.type, static_cast<int>(light.type));
            if (locations.position != -1)
                glUniform3fv(locations.position, 1, glm::value_ptr(light.position));
            if (locations.intensity != -1)
                glUniform1f(locations.intensity, light.intensity);
            if (locations.range != -1)
                glUniform1f(locations.range, light.range);
            if (locations.innerCutoff != -1)
                glUniform1f(locations.innerCutoff, light.innerCutoff);
            if (locations.outerCutoff != -1)
                glUniform1f(locations.outerCutoff, light.outerCutoff);
        }
    }
};
