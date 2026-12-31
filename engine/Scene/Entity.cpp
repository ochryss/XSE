#include "Entity.h"
#include "Component.h"
#include <algorithm>

namespace xse {
    void Entity::Add(Component *component) {
        components.push_back(component);
    }

    void Entity::Remove(Component* component) {
        auto it = std::find(components.begin(), components.end(), component);

        if (it == components.end())
            return;

        *it = components.back();
        components.pop_back();
    }
}