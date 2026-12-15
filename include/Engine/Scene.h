#pragma once

#include <vector>
#include <memory>

#include "OOP/Components/Camera/Camera.h"
#include "OOP/Components/Light/Light.h"
#include "OOP/GameObject.h"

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

    Light* getMainLight() const {
        for (const auto& gameObject : gameObjects) {
            if (!gameObject->active)
                continue;

            Light* light = gameObject->getComponent<Light>();
            if (light)
                return light;
        }

        return nullptr;
    }

    GameObject& createGameObject(const std::string& name) {

        auto gameObject = std::make_unique<GameObject>(name);

        GameObject& reference = *gameObject;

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
        for (auto& gameObject : gameObjects) {
            if (gameObject->active)
                gameObject->render();
        }
    }
};