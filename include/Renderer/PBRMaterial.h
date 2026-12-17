#pragma once

#include "Renderer/Material.h"
#include "Renderer/Texture.h"
#include <algorithm>
#include <array>
#include <string>
#include <glm/gtc/type_ptr.hpp>

class PBRMaterial final : public Material {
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

    int albedoMapLoc = -1;
    int albedoLoc = -1;
    int hasAlbedoMapLoc = -1;
    int normalMapLoc = -1;
    int hasNormalMapLoc = -1;
    int roughnessMapLoc = -1;
    int roughnessLoc = -1;
    int hasRoughnessMapLoc = -1;
    int aoMapLoc = -1;
    int hasAoMapLoc = -1;
    int metallicLoc = -1;
    int viewPosLoc = -1;
    int lightCountLoc = -1;
    std::array<LightUniformLocations, MaxSceneLights> lightLocations;

public:
    Texture* albedoMap = nullptr;
    Texture* normalMap = nullptr;
    Texture* roughnessMap = nullptr;
    Texture* aoMap = nullptr;
    glm::vec3 albedo = glm::vec3(1.0f);
    float metallic = 0.0f;
    float roughness = 1.0f;

    explicit PBRMaterial(
        Shader* shader,
        Texture* albedoMap = nullptr,
        Texture* normalMap = nullptr,
        Texture* roughnessMap = nullptr,
        Texture* aoMap = nullptr,
        float metallic = 0.0f,
        float roughness = 1.0f,
        const glm::vec3& albedo = glm::vec3(1.0f)
    ) : Material(shader),
        albedoMap(albedoMap),
        normalMap(normalMap),
        roughnessMap(roughnessMap),
        aoMap(aoMap),
        albedo(albedo),
        metallic(metallic),
        roughness(roughness) {
        if (!shader)
            return;

        shader->use();
        albedoMapLoc = shader->getUniformLocation("material.albedoMap");
        albedoLoc = shader->getUniformLocation("material.albedo");
        hasAlbedoMapLoc = shader->getUniformLocation("material.hasAlbedoMap");
        normalMapLoc = shader->getUniformLocation("material.normalMap");
        hasNormalMapLoc = shader->getUniformLocation("material.hasNormalMap");
        roughnessMapLoc = shader->getUniformLocation("material.roughnessMap");
        roughnessLoc = shader->getUniformLocation("material.roughness");
        hasRoughnessMapLoc = shader->getUniformLocation("material.hasRoughnessMap");
        aoMapLoc = shader->getUniformLocation("material.aoMap");
        hasAoMapLoc = shader->getUniformLocation("material.hasAoMap");
        metallicLoc = shader->getUniformLocation("material.metallic");
        viewPosLoc = shader->getUniformLocation("viewPos");
        lightCountLoc = shader->getUniformLocation("lightCount");

        for (int i = 0; i < MaxSceneLights; ++i) {
            const std::string prefix = "lights[" + std::to_string(i) + "].";
            LightUniformLocations& locations = lightLocations[i];
            locations.direction = shader->getUniformLocation(prefix + "direction");
            locations.ambient = shader->getUniformLocation(prefix + "ambient");
            locations.diffuse = shader->getUniformLocation(prefix + "diffuse");
            locations.specular = shader->getUniformLocation(prefix + "specular");
            locations.type = shader->getUniformLocation(prefix + "type");
            locations.position = shader->getUniformLocation(prefix + "position");
            locations.intensity = shader->getUniformLocation(prefix + "intensity");
            locations.range = shader->getUniformLocation(prefix + "range");
            locations.innerCutoff = shader->getUniformLocation(prefix + "innerCutoff");
            locations.outerCutoff = shader->getUniformLocation(prefix + "outerCutoff");
        }
    }

    void bind(const RenderContext& context) const override {
        Shader* shader = getShader();
        if (!shader)
            return;

        shader->use();
        if (albedoMap)
            albedoMap->bind(0);
        if (normalMap)
            normalMap->bind(1);
        if (roughnessMap)
            roughnessMap->bind(2);
        if (aoMap)
            aoMap->bind(3);

        glUniform1i(albedoMapLoc, 0);
        glUniform3fv(albedoLoc, 1, glm::value_ptr(albedo));
        glUniform1i(hasAlbedoMapLoc, albedoMap != nullptr);
        glUniform1i(normalMapLoc, 1);
        glUniform1i(hasNormalMapLoc, normalMap != nullptr);
        glUniform1i(roughnessMapLoc, 2);
        glUniform1f(roughnessLoc, roughness);
        glUniform1i(hasRoughnessMapLoc, roughnessMap != nullptr);
        glUniform1i(aoMapLoc, 3);
        glUniform1i(hasAoMapLoc, aoMap != nullptr);
        glUniform1f(metallicLoc, metallic);
        glUniform3fv(viewPosLoc, 1, glm::value_ptr(context.cameraPosition));

        const int lightCount = std::min(static_cast<int>(context.lights.size()), MaxSceneLights);
        glUniform1i(lightCountLoc, lightCount);

        for (int i = 0; i < lightCount; ++i) {
            const LightData& light = context.lights[i];
            const LightUniformLocations& locations = lightLocations[i];
            const glm::vec3 direction = glm::length(light.direction) > 0.0f
                ? glm::normalize(light.direction)
                : glm::vec3(0.0f, -1.0f, 0.0f);

            glUniform3fv(locations.direction, 1, glm::value_ptr(direction));
            glUniform3fv(locations.ambient, 1, glm::value_ptr(light.ambient));
            glUniform3fv(locations.diffuse, 1, glm::value_ptr(light.diffuse));
            glUniform3fv(locations.specular, 1, glm::value_ptr(light.specular));
            glUniform1i(locations.type, static_cast<int>(light.type));
            glUniform3fv(locations.position, 1, glm::value_ptr(light.position));
            glUniform1f(locations.intensity, light.intensity);
            glUniform1f(locations.range, light.range);
            glUniform1f(locations.innerCutoff, light.innerCutoff);
            glUniform1f(locations.outerCutoff, light.outerCutoff);
        }
    }
};
