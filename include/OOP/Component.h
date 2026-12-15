#pragma once

class GameObject;

class Component {
private:
    GameObject* gameObject = nullptr;

public:


    virtual ~Component() = default;

    void setGameObject(GameObject* object) {
        gameObject = object;
    }

    GameObject* getGameObject() {
        return gameObject;
    }

    const GameObject* getGameObject() const {
        return gameObject;
    }

    virtual void start() {}
    virtual void update(float dt) {}
    virtual void render() {}

};