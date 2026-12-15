#pragma once
#include "Renderer/Shader.h"
#include "Renderer/Texture.h"
#include "glm/glm.hpp"
#include <glm/gtc/type_ptr.hpp>


class Material {

    private:
        int hasTextureLoc = -1;
        int baseColorLoc = -1;
        int lightColorLoc = -1;
        int lightPosLoc = -1;
        int viewPosLoc = -1;


    public:
        Shader* shader = nullptr;
        Texture* texture = nullptr;
        glm::vec3 color = glm::vec3(1);



        Material() = default;
        Material(Shader* s, Texture* t, glm::vec3 c) : shader(s), texture(t), color(std::move(c)) {
            if (!shader) return;

            shader->use();

            hasTextureLoc = glGetUniformLocation(
                shader->getID(),
                "hasTexture"
            );
            baseColorLoc = glGetUniformLocation(
                shader->getID(),
                "baseColor"
            );
            lightColorLoc = glGetUniformLocation(
                shader->getID(),
                "lightColor"
            );
            lightPosLoc = glGetUniformLocation(
                shader->getID(),
                "lightPos"
            );
            viewPosLoc = glGetUniformLocation(
                shader->getID(),
                "viewPos"
            );

        }

        void bind() const {
            if (shader) shader->use();
            if (texture) texture->bind(0);
        }

        void updateUniforms(
            const glm::vec3& viewPosition,
            const glm::vec3& lightPosition,
            const glm::vec3& lightColor
        ) const {
            if (hasTextureLoc != -1)
                glUniform1i(hasTextureLoc, texture != nullptr);
            if (baseColorLoc != -1)
                glUniform3fv(baseColorLoc,1,glm::value_ptr(color));
            if (lightColorLoc != -1)
                glUniform3fv(lightColorLoc,1,glm::value_ptr(lightColor));
            if (lightPosLoc != -1)
                glUniform3fv(lightPosLoc,1,glm::value_ptr(lightPosition));
            if (viewPosLoc != -1)
                glUniform3fv(viewPosLoc,1,glm::value_ptr(viewPosition));
        }
};