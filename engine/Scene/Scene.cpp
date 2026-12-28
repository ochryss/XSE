#include "Scene.h"
#include "Component.h"
#include "Entity.h"
#include <algorithm>
#include <vector>

namespace xse {
    Scene::Scene() {
        director = nullptr;
        SortDepth = 0.0;
    }

    Scene::~Scene() {
        for (Entity* entity : Entities) {
            delete entity;
        }

        Entities.clear();
    }

    void Scene::AddComponent(Component *component) {
        Components.push_back(component);
    }

    Entity* Scene::CreateEntity() {
        Entity* entity = new Entity();
        entity->scene = this;

        Entities.push_back(entity);
        return entity;
    }
    
    void Scene::Update() {
        for (Component* component : Components) {
            component->update();
        }
    }

    void Scene::AlwaysUpdate() {
        for (Component* component : Components) {
            component->always_update();
        }

        FlushDeletedComponents();
        FlushDeletedEntities();
    }

    void Scene::Render(double deltaTime, double framePercent) {
        for (Component* component : Components) {
            component->render();
        }
    }
    
    void Scene::UnlockedUpdate(double deltaTime) {
        for (Component* component : Components) {
            component->unlocked_update();
        }
    }
    
    void Scene::AlwaysUnlockedUpdate(double deltaTime) {
        for (Component* component : Components) {
            component->always_unlocked_update();
        }
    }

    void Scene::DestroyEntity(Entity* entity) {
        if (!entity || entity->deleted) return;

        entity->deleted = true;
        m_AnyDeletedEntities = true;
    }

    void Scene::FlushDeletedEntities() {
        if (!m_AnyDeletedEntities) return;

        for (auto it = Entities.begin(); it != Entities.end();) {
            Entity* entity = *it;

            if (!entity->deleted) {
                ++it;
                continue;
            }

            for (Component* component : entity->components) {
                std::erase(Components, component);
            }

            it = Entities.erase(it);

            delete entity;
        }

        m_AnyDeletedEntities = false;
    }

    void Scene::FlushDeletedComponents() {
        for (auto it = Components.begin(); it != Components.end();) {
            Component* component = *it;

            if (!component->deleted) {
                ++it;
                continue;
            }

            Entity* owner = component->entity;
            if (owner) {
                owner->Remove(component);
            }

            it = Components.erase(it);

            delete component;
        }
    }
}