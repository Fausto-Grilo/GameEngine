#pragma once

#include <vector>
#include <memory>

#include "OOP/Components/Camera/Camera.h"
#include "OOP/Components/Light/Light.h"
#include "OOP/GameObject.h"


struct LightData {

    LightType type;

    glm::vec3 position;
    glm::vec3 direction;

    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;

    float intensity;
    float range;
    float innerCutoff;
    float outerCutoff;
};

struct RenderContext {

    glm::mat4 view;
    glm::mat4 projection;

    glm::vec3 cameraPosition;

    std::vector<LightData> lights;
};

inline constexpr int MaxSceneLights = 8;


class Scene {

private:

    Camera* mainCamera = nullptr;
    
    std::vector<std::unique_ptr<GameObject>> gameObjects;

    bool started = false;

public:

    void setMainCamera(Camera* camera) {
        mainCamera = camera;
    }

    Camera* getMainCamera() const {
        return mainCamera;
    }



    GameObject& createGameObject(const std::string& name) {

        auto gameObject = std::make_unique<GameObject>(name);

        GameObject& reference = *gameObject;
        reference.addComponent<Transform>();

        gameObjects.push_back(std::move(gameObject));

        reference.scene = this;

        return reference;
    }

    void start() {

        if(mainCamera == nullptr){
            std::cerr << "É nessesário existir uma Main Camera" << '\n';
        }

        if (started) return;

        for (auto& gameObject : gameObjects) {
            gameObject->start();
        }

        started = true;
    }

    void update(float dt) {

        if (!started) {
            start();
        }

        for (auto& gameObject : gameObjects) {

            if (!gameObject->active)
                continue;

            gameObject->update(dt);
        }
    }

    void render() {

    RenderContext context;

    // Camera
    context.view = mainCamera->getViewMatrix();
    context.projection = mainCamera->getProjectionMatrix();
    context.cameraPosition = mainCamera->getPosition();

    // Lights
    for (auto& gameObject : gameObjects) {

        if (!gameObject->active)
            continue;

        Light* light = gameObject->getComponent<Light>();

        if (light == nullptr)
            continue;

        Transform* transform =
            gameObject->getComponent<Transform>();

        LightData data;

        data.type = light->getType();
        data.position = transform->getPosition();
        data.direction = transform->getForward();
        data.ambient = light->getAmbient();
        data.diffuse = light->getDiffuse();
        data.specular = light->getSpecular();
        data.intensity = light->intensity;
        data.range = light->range;
        data.innerCutoff = light->innerCutoff;
        data.outerCutoff = light->outerCutoff;

        context.lights.push_back(data);
    }

    // Render GameObjects
    for (auto& gameObject : gameObjects) {

        if (gameObject->active)
            gameObject->render(context);
    }
}
};