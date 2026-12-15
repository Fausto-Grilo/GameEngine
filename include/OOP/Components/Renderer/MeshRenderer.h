#pragma once

#include "Renderer/Mesh.h"
#include "Renderer/Material.h"
#include "OOP/Component.h"
#include "OOP/Components/Light/Light.h"
#include "OOP/Components/Transform/Transform.h"
#include "OOP/GameObject.h"

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

class Scene;
class MeshRenderer : public Component {

private:

    int transformLoc = -1;
    int viewLoc = -1;
    int projectionLoc = -1;

    

    Transform* transform = nullptr;

    Scene* scene = nullptr;

    void updateUniforms() {

        glm::mat4 model = transform->getTransformMatrix();
        glm::mat4 view = scene->getMainCamera()->getViewMatrix();
        glm::mat4 projection = scene->getMainCamera()->getProjectionMatrix();

        glUniformMatrix4fv(
            transformLoc,
            1,
            GL_FALSE,
            glm::value_ptr(model)
        );
        glUniformMatrix4fv(
            viewLoc,
            1,
            GL_FALSE,
            glm::value_ptr(view)
        );
        glUniformMatrix4fv(
            projectionLoc,
            1,
            GL_FALSE,
            glm::value_ptr(projection)
        );



    }

public:

    Mesh mesh;
    Material material;

    MeshRenderer(Mesh mesh, Material material)
        : mesh(std::move(mesh)),
          material(std::move(material)) {}

    void start() override {

        transform = getGameObject()->getComponent<Transform>();
        scene = getGameObject()->scene;

        transformLoc = glGetUniformLocation(
            material.shader->getID(),
            "transform"
        );
        viewLoc = glGetUniformLocation(
            material.shader->getID(),
            "view"
        );
        projectionLoc = glGetUniformLocation(
            material.shader->getID(),
            "projection"
        );        

    }

    void render() override {
        if (!transform || transformLoc == -1)
            return;
        material.bind();   
        updateUniforms();
        Light* light = scene->getMainLight();
        const glm::vec3 lightPosition = light ? light->getPosition() : glm::vec3(0.0f);
        const glm::vec3 lightColor = light ? light->color * light->intensity : glm::vec3(0.0f);
        material.updateUniforms(
            scene->getMainCamera()->getPosition(),
            lightPosition,
            lightColor
        );
        mesh.draw();
    }
};