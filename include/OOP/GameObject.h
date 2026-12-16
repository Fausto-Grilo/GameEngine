#pragma once
#include <memory>
#include <string>
#include <utility>
#include <typeindex>
#include <type_traits>
#include <unordered_map>

#include "Component.h"

class Scene;

class GameObject
{
    private:
        std::unordered_map<std::type_index, std::unique_ptr<Component>> components;

    public:

        Scene* scene = nullptr;


        std::string name;
        bool active = true;

        explicit GameObject(std::string objName = "Game Object"): name(std::move(objName)){}
        ~GameObject() = default;

        template <typename T, typename... Args>
        T* addComponent(Args&&... args) {

            auto type = std::type_index(typeid(T));

            auto it = components.find(type);

            if (it != components.end()) {
                return static_cast<T*>(it->second.get());
            }

            auto comp = std::make_unique<T>(
                std::forward<Args>(args)...
            );

            comp->setGameObject(this);

            T* rawPtr = comp.get();

            components.emplace(
                std::type_index(typeid(T)),
                std::move(comp)
            );

            return rawPtr;
        }



        template <typename T>
        T* getComponent() {
            auto it = components.find(std::type_index(typeid(T)));
            if (it != components.end()) {
                return static_cast<T*>(it->second.get());
            }
            return nullptr;
        }

        template <typename T>
        const T* getComponent() const {

            auto it = components.find(std::type_index(typeid(T)));

            if (it != components.end())
                return static_cast<const T*>(it->second.get());
            
            return nullptr;
        }


        void start(){
            if (!active) return;
            for (auto& [type, comp] : components) {
                comp->start();
            }
        }

        void update(float dt) {
            if (!active) return;
            for (auto& [type, comp] : components) {
                comp->update(dt);
            }
        }

        void render(const RenderContext& context) {
            if (!active) return;

            for (auto& [type, comp] : components) {
                comp->render(context);
            }
        }

};
