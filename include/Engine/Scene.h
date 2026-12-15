#pragma once

#include <vector>
#include <memory>

#include "OOP/GameObject.h"

class Scene {

private:

    std::vector<std::unique_ptr<GameObject>> gameObjects;

    bool started = false;

public:

    GameObject& createGameObject(const std::string& name) {

        auto gameObject = std::make_unique<GameObject>(name);

        GameObject& reference = *gameObject;

        gameObjects.push_back(std::move(gameObject));

        return reference;
    }

    void start() {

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
};