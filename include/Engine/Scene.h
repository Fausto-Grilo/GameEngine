#pragma once

#include <algorithm>
#include <cstddef>
#include <iostream>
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
    std::vector<GameObject*> lightGameObjects;

    bool started = false;

    static void onComponentChanged(GameObject& gameObject, std::type_index type, bool added) {
        if (type != std::type_index(typeid(Light)) || !gameObject.scene)
            return;

        auto& lightObjects = gameObject.scene->lightGameObjects;
        const auto it = std::find(lightObjects.begin(), lightObjects.end(), &gameObject);

        if (added && it == lightObjects.end())
            lightObjects.push_back(&gameObject);
        else if (!added && it != lightObjects.end())
            lightObjects.erase(it);
    }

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
        reference.scene = this;
        reference.setComponentChangeCallback(&Scene::onComponentChanged);
        reference.addComponent<Transform>();

        gameObjects.push_back(std::move(gameObject));
        if (started)
            reference.start();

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

    RenderContext buildRenderContext(float aspectRatio) const;

    void render(float aspectRatio);
};