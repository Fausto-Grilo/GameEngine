#pragma once

#include "Renderer/Mesh.h"
#include "Renderer/Material.h"
#include "OOP/Component.h"
#include "OOP/Components/Transform/Transform.h"
#include "OOP/GameObject.h"

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

class MeshRenderer : public Component {

private:

    int transformLoc = -1;

    Transform* transform = nullptr;

    void updateUniforms() {

        glm::mat4 model = transform->getTransformMatrix();

        glUniformMatrix4fv(
            transformLoc,
            1,
            GL_FALSE,
            glm::value_ptr(model)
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

        transformLoc = glGetUniformLocation(
            material.shader->getID(),
            "transform"
        );
    }

    void update(float dt) override {

        if (!transform || transformLoc == -1)
            return;

        material.bind();

        updateUniforms();

        mesh.draw();
    }
};