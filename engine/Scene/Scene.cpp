#include "Scene.h"
#include "Entity.h"

namespace xse {
    Scene::Scene() {}
    Scene::~Scene() {
        for (Entity* entity : Entities) {
            delete entity;
        }

        Entities.clear();
        ComponentLists->clear();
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
}