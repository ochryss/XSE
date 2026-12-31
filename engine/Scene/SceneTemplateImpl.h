#pragma once
#include "Scene.h"
#include "Entity.h"
#include "Util/Util.h"
#include <utility>

namespace xse {
    template<typename T, typename... Params>
    T* Scene::CreateComponent(Entity* owner, Params&&... args) {
        T* component = new T();
        component->entity = owner;
        component->scene = this;
        component->director = director;
        AddComponent(component);

        #define REGISTER_CALLBACKS(event) if (IS_OVERRIDEN(Component, T, event)) { component->overrides_##event = true; CallbackList_##event .push_back(component); } else { component->overrides_##event = false; }
        ENUMERATE_COMPONENT_EVENTS(REGISTER_CALLBACKS);
        #undef REGISTER_CALLBACKS

        owner->Add(component);
        component->Init(std::forward<Params>(args)...);
        return component;
    }

    template<typename T, typename... Params>
    T* Scene::Create(Params&&... args) {
        Entity* entity = CreateEntity();
        T* component = CreateComponent<T>(entity, std::forward<Params>(args)...);
        return component;
    }
}