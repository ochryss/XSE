#pragma once
#include <string>
#include <vector>

namespace xse {
    class Entity;
    class Component;
    class Director;

    class Scene {
        private:
            Scene& operator=(const Scene& rhs);
            Scene(const Scene& rhs);

        public:
            Director* director;

            std::vector<Entity*> Entities;
            std::vector<Entity*> m_PendingDestroy;

            double SortDepth;

            std::string name;
            bool paused = false;
            bool hidden = false;
        
        public:
            Scene();
            ~Scene();

            Entity* CreateEntity();

            template<typename T, typename... Params>
            T* CreateComponent(Entity* owner, Params&&... args);

            template<typename T, typename... Params>
            T* Create(Params&&... args);

            void DestroyEntity(Entity* entity);
            void ProcessDestroyQueue();

            void always_update();
            void update();

            void always_unlocked_update(double deltaTime);
            void unlocked_update(double deltaTime);

            void render(double deltaTime);
    };
}

#include "SceneTemplateImpl.h"