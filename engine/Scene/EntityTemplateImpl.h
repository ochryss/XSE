#pragma once
#include "Component.h"
#include "Entity.h"
#include "Scene.h"

namespace xse {
    template<typename T>
    T* Entity::GetComponent() {
        for (Component* comp : components) {
            if (auto* component = dynamic_cast<T*>(comp))
                return component;
        }

        return nullptr;
    }
}