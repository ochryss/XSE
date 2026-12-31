#include "Scene.h"
#include "Component.h"
#include "Entity.h"
#include <algorithm>
#include <iterator>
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
        m_ComponentStartQueue.push(component);
    }

    Entity* Scene::CreateEntity() {
        Entity* entity = new Entity();
        entity->scene = this;

        Entities.push_back(entity);
        return entity;
    }

    void Scene::StartComponents() {
        while (!m_ComponentStartQueue.empty()) {
            auto first = m_ComponentStartQueue.front();
            m_ComponentStartQueue.pop();

            if (first && !first->deleted && !first->started) {
                first->Start();
                first->started = true;
            }
        }
    }
    
    void Scene::Update() {
        StartComponents();

        for (Component* component : CallbackList_Update) {
            if (!component || !component->started || component->deleted || !component->enabled) continue;
            component->Update();
        }
    }

    void Scene::AlwaysUpdate() {
        StartComponents();

        for (Component* component : CallbackList_AlwaysUpdate) {
            if (!component || !component->started || component->deleted || !component->enabled) continue;
            component->AlwaysUpdate();
        }

        FlushDeletedComponents();
        FlushDeletedEntities();
    }
    
    void Scene::UnlockedUpdate(double deltaTime) {
        StartComponents();

        for (Component* component : CallbackList_UnlockedUpdate) {
            if (!component || component->deleted || !component->enabled) continue;
            component->UnlockedUpdate();
        }
    }
    
    void Scene::Render(double deltaTime, double framePercent) {
        for (Component* component : CallbackList_Render) {
            if (!component || !component->started || component->deleted || !component->enabled) continue;
            component->Render();
        }
    }
    
    void Scene::DestroyComponent(Component *component) {
        if (!component || component->deleted) return;
        component->deleted = true;

        m_PendingComponents.push_back(component);
    }
    
    void Scene::DestroyEntity(Entity* entity) {
        if (!entity || entity->deleted) return;
        entity->deleted = true;
        
        m_PendingEntities.push_back(entity);

        for (Component* component : entity->components) {
            if (!component->deleted) {
                component->deleted = true;
                m_PendingComponents.push_back(component);
            }
        }
    }
    
    void Scene::FlushDeletedComponents() {
        if (m_PendingComponents.empty()) return;

        for (Component* component : m_PendingComponents) {
            if (component->started)
                component->End();
        }

        for (Entity* entity : Entities) {
            std::erase_if(entity->components, [](Component* component) {
                return !component || component->deleted;
            });
        }

        std::erase_if(Components, [](Component* component) {
            return !component || component->deleted;
        });

        #define REMOVE_CALLBACKS(event) \
            std::erase_if(CallbackList_##event, [](Component* component) { \
                return !component || component->deleted; \
            });

        ENUMERATE_COMPONENT_EVENTS(REMOVE_CALLBACKS)
        #undef REMOVE_CALLBACKS

        for (Component* component : m_PendingComponents)
            delete component;

        m_PendingComponents.clear();
    }

    void Scene::FlushDeletedEntities() {
        if (m_PendingEntities.empty()) return;

        std::erase_if(Entities, [](Entity* entity) {
            return !entity || entity->deleted;
        });

        for (Entity* entity : m_PendingEntities)
            delete entity;

        m_PendingEntities.clear();
    }
}