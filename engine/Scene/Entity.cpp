#include "Entity.h"
#include "Component.h"

namespace xse {
    Entity::~Entity() {
        for (Component* component : components)
            delete component;

        components.clear();
    }

    void Entity::Add(Component *component) {
        components.push_back(component);
    }

    void Entity::Remove(Component *component) {
        std::erase(components, component);
    }
}