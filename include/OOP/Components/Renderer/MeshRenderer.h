#pragma once

#include "Renderer/ModelLoader.h"
#include "Renderer/Material.h"
#include "OOP/Component.h"
#include "OOP/Components/Light/Light.h"
#include "OOP/Components/Transform/Transform.h"
#include "OOP/GameObject.h"

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <memory>

class MeshRenderer : public Component {

private:

    int transformLoc = -1;
    int viewLoc = -1;
    int projectionLoc = -1;

    

    Transform* transform = nullptr;

    void updateUniforms(const RenderContext& context) {
        if (!transform)
            return;

        glm::mat4 model = transform->getTransformMatrix();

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
            glm::value_ptr(context.view)
        );
        glUniformMatrix4fv(
            projectionLoc,
            1,
            GL_FALSE,
            glm::value_ptr(context.projection)
        );



    }

public:

    std::shared_ptr<Model> model;
    std::shared_ptr<Material> material;

    MeshRenderer(std::shared_ptr<Model> model, std::shared_ptr<Material> material)
        : model(std::move(model)),
          material(std::move(material)) {}

    bool isReady() const {
        return model && !model->empty() && transform && material && material->getShader() && transformLoc != -1;
    }

    void start() override {

        transform = getGameObject()->getComponent<Transform>();

        if (!model || model->empty()) {
            std::cerr << "MeshRenderer requires a model\n";
            return;
        }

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

    void renderWithBoundMaterial(const RenderContext& context) {
        if (!isReady())
            return;

        updateUniforms(context);
        for (const Mesh& mesh : model->getMeshes())
            mesh.draw();
    }

    void render(const RenderContext& context) override {
        if (!isReady())
            return;

        material->bind(context);
        renderWithBoundMaterial(context);
    }
};