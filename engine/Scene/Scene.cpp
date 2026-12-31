#include "Scene.h"
#include "Component.h"
#include "Entity.h"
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
            if (!component || component->deleted || !component->enabled) continue;
            component->Update();
        }
    }

    void Scene::AlwaysUpdate() {
        StartComponents();

        for (Component* component : CallbackList_AlwaysUpdate) {
            if (!component || component->deleted || !component->enabled) continue;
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
            if (!component || component->deleted || !component->enabled) continue;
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
        for (Component* component : m_PendingComponents) {
            if (component->started)
                component->End();

            #define REMOVE_CALLBACKS(event) if (component->overrides_##event ) { std::erase(CallbackList_##event , component); }
            ENUMERATE_COMPONENT_EVENTS(REMOVE_CALLBACKS)
            #undef REMOVE_CALLBACKS

            std::erase(Components, component);

            if (component->entity)
                component->entity->Remove(component);

            delete component;
        }

        m_PendingComponents.clear();
    }

    void Scene::FlushDeletedEntities() {
        for (Entity* entity : m_PendingEntities) {
            std::erase(Entities, entity);

            delete entity;
        }

        m_PendingEntities.clear();
    }
}