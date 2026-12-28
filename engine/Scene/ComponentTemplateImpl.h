#pragma once
#include "Component.h"
#include "Entity.h"
#include "Scene.h"
#include <utility>

namespace xse {
    template<typename T>
    T* Component::GetComponent() {
        return entity->GetComponent<T>();
    }

    template<typename T>
    std::vector<T*> Component::GetAllComponents() {
        return entity->GetAllComponents<T>();
    }

    template<typename T, typename... Params>
    T* Component::AddComponent(Params&&... params) {
        return entity->AddComponent<T>(std::forward<Params>(params)...);
    }

    template<typename T, typename... Params>
    T* Component::Create(Params&&... params) {
        return scene->Create<T>(std::forward<Params>(params)...);
    }
}