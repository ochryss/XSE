#pragma once
#include "Component.h"
#include "Entity.h"
#include "Scene.h"
#include <utility>
#include <vector>

namespace xse {
    template<typename T>
    T* Entity::GetComponent() {
        for (Component* comp : components) {
            if (auto* component = dynamic_cast<T*>(comp))
                return component;
        }

        return nullptr;
    }

    template<typename T>
    std::vector<T*> Entity::GetAllComponents() {
        std::vector<T*> compList;

        for (Component* comp : components) {
            if (auto* component = dynamic_cast<T*>(comp)) {
                compList.push_back(comp);
            }
        }
    }

    template<typename T, typename... Params>
    T* Entity::AddComponent(Params&&... params) {
        return scene->CreateComponent<T>(this, std::forward<Params>(params)...);
    }
}