#pragma once

#include "Renderer/Mesh.h"
#include "Renderer/Material.h"
#include "OOP/Component.h"
#include "OOP/Components/Light/Light.h"
#include "OOP/Components/Transform/Transform.h"
#include "OOP/GameObject.h"

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <memory>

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
    std::shared_ptr<Material> material;

    MeshRenderer(Mesh mesh, std::shared_ptr<Material> material)
        : mesh(std::move(mesh)),
          material(std::move(material)) {}

    void start() override {

        transform = getGameObject()->getComponent<Transform>();
        scene = getGameObject()->scene;

        if (!material || !material->getShader()) {
            std::cerr << "MeshRenderer requires a material with a shader\n";
            return;
        }

        transformLoc = glGetUniformLocation(
            material->getShader()->getID(),
            "transform"
        );
        viewLoc = glGetUniformLocation(
            material->getShader()->getID(),
            "view"
        );
        projectionLoc = glGetUniformLocation(
            material->getShader()->getID(),
            "projection"
        );        

    }

    void render() override {
        if (!transform || !material || !material->getShader() || transformLoc == -1)
            return;

        Light* light = scene->getMainLight();
        MaterialRenderContext context;
        context.viewPosition = scene->getMainCamera()->getPosition();
        context.lightPosition = light ? light->getPosition() : glm::vec3(0.0f);
        context.lightAmbient = light ? light->ambient : glm::vec3(0.0f);
        context.lightDiffuse = light ? light->diffuse : glm::vec3(0.0f);
        context.lightSpecular = light ? light->specular : glm::vec3(0.0f);

        material->bind(context);
        updateUniforms();
        mesh.draw();
    }
};