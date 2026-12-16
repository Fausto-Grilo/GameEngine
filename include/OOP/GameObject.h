
#pragma once

#include <memory>
#include <string>
#include <utility>
#include <typeindex>
#include <unordered_map>
#include <deque>
#include <vector>
#include <algorithm>

#include "Component.h"

class Scene;

struct ComponentCommand {

    enum class Type {
        Add,
        Remove
    };

    Type type;
    std::type_index componentType;
    std::unique_ptr<Component> component;

    ComponentCommand(
        Type type,
        std::type_index componentType,
        std::unique_ptr<Component> component = nullptr
    )
        : type(type),
          componentType(componentType),
          component(std::move(component)) {}
};

class GameObject {

private:

    bool hasStarted = false;

    // Component ownership
    std::unordered_map<
        std::type_index,
        std::unique_ptr<Component>
    > components;

    // Component execution order
    std::vector<Component*> orderedComponents;

    bool componentsDirty = false;

    // Deferred component operations
    bool isIteratingComponents = false;
    std::deque<ComponentCommand> pendingCommands;

    // Scene notification
    using ComponentChangeCallback =
        void (*)(GameObject&, std::type_index, bool);

    ComponentChangeCallback componentChangeCallback = nullptr;

    void notifyComponentChanged(
        std::type_index type,
        bool added
    ) {
        if (componentChangeCallback)
            componentChangeCallback(*this, type, added);
    }

    void setComponentChangeCallback(
        ComponentChangeCallback callback
    ) {
        componentChangeCallback = callback;
    }

    friend class Scene;


    // --------------------------------------------------
    // Component ordering
    // --------------------------------------------------

    void sortComponents() {

        std::stable_sort(
            orderedComponents.begin(),
            orderedComponents.end(),
            [](const Component* a, const Component* b) {

                return a->getExecutionPriority()
                     < b->getExecutionPriority();
            }
        );

        componentsDirty = false;
    }

    void ensureComponentOrder() {

        if (componentsDirty)
            sortComponents();
    }


    // --------------------------------------------------
    // Component storage
    // --------------------------------------------------

    void storeComponent(
        std::type_index type,
        std::unique_ptr<Component> component
    ) {

        auto [it, inserted] = components.emplace(
            type,
            std::move(component)
        );

        if (!inserted)
            return;

        orderedComponents.push_back(it->second.get());

        componentsDirty = true;

        notifyComponentChanged(type, true);

        if (hasStarted) {

            bool wasIterating = isIteratingComponents;
            isIteratingComponents = true;

            it->second->start();

            isIteratingComponents = wasIterating;
        }
    }

    bool eraseComponent(std::type_index type) {

        auto it = components.find(type);

        if (it == components.end())
            return false;

        Component* component = it->second.get();

        orderedComponents.erase(
            std::remove(
                orderedComponents.begin(),
                orderedComponents.end(),
                component
            ),
            orderedComponents.end()
        );

        components.erase(it);

        componentsDirty = true;

        notifyComponentChanged(type, false);

        return true;
    }


    // --------------------------------------------------
    // Deferred commands
    // --------------------------------------------------

    void processPendingCommands() {

        while (!pendingCommands.empty()) {

            ComponentCommand command =
                std::move(pendingCommands.front());

            pendingCommands.pop_front();

            switch (command.type) {

                case ComponentCommand::Type::Add: {

                    storeComponent(
                        command.componentType,
                        std::move(command.component)
                    );

                    break;
                }

                case ComponentCommand::Type::Remove: {

                    eraseComponent(command.componentType);

                    break;
                }
            }
        }
    }


public:

    Scene* scene = nullptr;

    std::string name;
    bool active = true;

    explicit GameObject(
        std::string objName = "Game Object"
    )
        : name(std::move(objName)) {}

    ~GameObject() = default;


    // --------------------------------------------------
    // Add component
    // --------------------------------------------------

    template <typename T, typename... Args>
    T* addComponent(Args&&... args) {

        const auto type = std::type_index(typeid(T));

        // Check existing components
        auto it = components.find(type);

        if (it != components.end()) {
            return static_cast<T*>(it->second.get());
        }

        // Check pending additions
        for (auto& command : pendingCommands) {

            if (
                command.type == ComponentCommand::Type::Add &&
                command.componentType == type
            ) {
                return static_cast<T*>(command.component.get());
            }
        }

        auto comp = std::make_unique<T>(
            std::forward<Args>(args)...
        );

        comp->setGameObject(this);

        T* rawPtr = comp.get();

        if (isIteratingComponents) {

            pendingCommands.emplace_back(
                ComponentCommand::Type::Add,
                type,
                std::move(comp)
            );

        } else {

            storeComponent(type, std::move(comp));

            processPendingCommands();

        }

        return rawPtr;
    }


    // --------------------------------------------------
    // Remove component
    // --------------------------------------------------

    template <typename T>
    bool removeComponent() {

        const auto type = std::type_index(typeid(T));

        const auto it = components.find(type);

        if (it == components.end())
            return false;

        if (isIteratingComponents) {

            pendingCommands.emplace_back(
                ComponentCommand::Type::Remove,
                type
            );

        } else {

            eraseComponent(type);
        }

        return true;
    }


    // --------------------------------------------------
    // Get component
    // --------------------------------------------------

    template <typename T>
    T* getComponent() {

        auto it = components.find(
            std::type_index(typeid(T))
        );

        if (it != components.end()) {
            return static_cast<T*>(it->second.get());
        }

        return nullptr;
    }

    template <typename T>
    const T* getComponent() const {

        auto it = components.find(
            std::type_index(typeid(T))
        );

        if (it != components.end()) {
            return static_cast<const T*>(it->second.get());
        }

        return nullptr;
    }


    // --------------------------------------------------
    // Start
    // --------------------------------------------------

    void start() {

        if (!active || hasStarted)
            return;

        ensureComponentOrder();

        hasStarted = true;
        isIteratingComponents = true;

        for (Component* comp : orderedComponents) {
            comp->start();
        }

        isIteratingComponents = false;

        processPendingCommands();
    }


    // --------------------------------------------------
    // Update
    // --------------------------------------------------

    void update(float dt) {

        if (!active)
            return;

        ensureComponentOrder();

        isIteratingComponents = true;

        for (Component* comp : orderedComponents) {
            comp->update(dt);
        }

        isIteratingComponents = false;

        processPendingCommands();
    }


    // --------------------------------------------------
    // Render
    // --------------------------------------------------

    void render(const RenderContext& context) {

        if (!active)
            return;

        ensureComponentOrder();

        isIteratingComponents = true;

        for (Component* comp : orderedComponents) {
            comp->render(context);
        }

        isIteratingComponents = false;

        processPendingCommands();
    }


    // --------------------------------------------------
    // Render except
    // --------------------------------------------------

    template <typename T>
    void renderExcept(const RenderContext& context) {

        if (!active)
            return;

        ensureComponentOrder();

        const auto excludedType =
            std::type_index(typeid(T));

        isIteratingComponents = true;

        for (Component* comp : orderedComponents) {

            if (std::type_index(typeid(*comp)) != excludedType) {
                comp->render(context);
            }
        }

        isIteratingComponents = false;

        processPendingCommands();
    }

};
