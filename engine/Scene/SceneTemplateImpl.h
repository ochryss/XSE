#pragma once
#include "Scene.h"
#include "Entity.h"
#include <utility>

namespace xse {
    template<typename T, typename... Params>
    T* Scene::CreateComponent(Entity* owner, Params&&... args) {
        T* component = new T();
        component->entity = owner;
        component->scene = this;
        component->director = director;
        AddComponent(component);

        owner->Add(component);
        component->init(std::forward<Params>(args)...);
        return component;
    }

    template<typename T, typename... Params>
    T* Scene::Create(Params&&... args) {
        Entity* entity = CreateEntity();
        T* component = CreateComponent<T>(entity, std::forward<Params>(args)...);
        return component;
    }
}