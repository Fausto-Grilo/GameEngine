#pragma once

        
class GameObject;
struct RenderContext;

class Component {
private:
    GameObject* gameObject = nullptr;

public:


    virtual ~Component() = default;

    virtual int getExecutionPriority() const {
        return 0;
    }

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
    virtual void render(const RenderContext& context) {}

};