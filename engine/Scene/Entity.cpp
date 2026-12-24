#include "Entity.h"
#include "Component.h"

namespace xse {
    Entity::~Entity() {
        for (Component* comp : components) {
            delete comp;
        }

        components.clear();
    }

    void Entity::Add(Component *component) {
        components.push_back(component);
    }

    void Entity::AlwaysUpdate() {
        for (Component* comp : components) {
            comp->always_update();
        }
    }

    void Entity::AlwaysUnlockedUpdate(double deltaTime) {
        for (Component* comp : components) {
            comp->always_unlocked_update(deltaTime);
        }
    }

    void Entity::Update() {
        for (Component* comp : components) {
            comp->update();
        }
    }

    void Entity::UnlockedUpdate(double deltaTime) {
        for (Component* comp : components) {
            comp->unlocked_update(deltaTime);
        }
    }

    void Entity::Render(double deltaTime) {
        for (Component* comp : components) {
            comp->render(deltaTime);
        }
    }
}