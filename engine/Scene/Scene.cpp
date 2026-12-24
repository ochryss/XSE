#include "Scene.h"
#include "Entity.h"
#include <algorithm>
#include <vector>

namespace xse {
    Scene::Scene() {}
    Scene::~Scene() {
        for (Entity* entity : Entities) {
            delete entity;
        }

        Entities.clear();
    }

    Entity* Scene::CreateEntity() {
        Entity* entity = new Entity();
        entity->scene = this;

        Entities.push_back(entity);
        return entity;
    }

    void Scene::always_update() {
        for (Entity* entity : Entities) {
            entity->AlwaysUpdate();
        }
    }

    void Scene::always_unlocked_update(double deltaTime) {
        for (Entity* entity : Entities) {
            entity->AlwaysUnlockedUpdate(deltaTime);
        }
    }

    void Scene::update() {
        for (Entity* entity : Entities) {
            entity->Update();
        }
    }

    void Scene::unlocked_update(double deltaTime) {
        for (Entity* entity : Entities) {
            entity->UnlockedUpdate(deltaTime);
        }
    }

    void Scene::render(double deltaTime) {
        for (Entity* entity : Entities) {
            entity->Render(deltaTime);
        }
    }

    void Scene::DestroyEntity(Entity* entity) {
        if (!entity || entity->m_DestroyQueued)
            return;

        entity->m_DestroyQueued = true;
        m_PendingDestroy.push_back(entity);
    }

    void Scene::ProcessDestroyQueue() {
        if (m_PendingDestroy.empty())
            return;

        std::vector<Entity*> pending;
        pending.swap(m_PendingDestroy);

        std::erase_if(Entities, [](Entity* entity) {
            return entity->m_DestroyQueued;
        });

        for (Entity* entity : pending) {
            delete entity;
        }
    }
}