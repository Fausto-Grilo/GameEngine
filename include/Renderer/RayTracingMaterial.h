#pragma once

#include "Renderer/Material.h"
#include <algorithm>
#include <array>
#include <string>
#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/type_ptr.hpp>

class RayTracingMaterial final : public Material {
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

    int viewPosLoc = -1;
    int invViewLoc = -1;
    int invProjectionLoc = -1;
    int maxBouncesLoc = -1;
    int exposureLoc = -1;
    int gammaLoc = -1;
    int lightCountLoc = -1;
    std::array<LightUniformLocations, MaxSceneLights> lightLocations;

public:
    int maxBounces = 2;
    float exposure = 1.0f;
    float gamma = 2.2f;

    explicit RayTracingMaterial(Shader* shader) : Material(shader) {
        if (!shader)
            return;

        shader->use();
        viewPosLoc = shader->getUniformLocation("viewPos");
        invViewLoc = shader->getUniformLocation("invView");
        invProjectionLoc = shader->getUniformLocation("invProjection");
        maxBouncesLoc = shader->getUniformLocation("maxBounces");
        exposureLoc = shader->getUniformLocation("exposure");
        gammaLoc = shader->getUniformLocation("gamma");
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
        const glm::mat4 invView = glm::inverse(context.view);
        const glm::mat4 invProjection = glm::inverse(context.projection);
        glUniform3fv(viewPosLoc, 1, glm::value_ptr(context.cameraPosition));
        glUniformMatrix4fv(invViewLoc, 1, GL_FALSE, glm::value_ptr(invView));
        glUniformMatrix4fv(invProjectionLoc, 1, GL_FALSE, glm::value_ptr(invProjection));
        glUniform1i(maxBouncesLoc, maxBounces);
        glUniform1f(exposureLoc, exposure);
        glUniform1f(gammaLoc, gamma);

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
