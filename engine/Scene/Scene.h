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
            std::vector<Component*> Components;

            double SortDepth;

            void AddComponent(Component* component);

            bool m_AnyDeletedEntities = false;

            std::string name;
            bool deleted = false;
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

            void Update();
            void AlwaysUpdate();

            void Render(double deltaTime, double framePercent);
            
            void UnlockedUpdate(double deltaTime);
            void AlwaysUnlockedUpdate(double deltaTime);

            void DestroyEntity(Entity* entity);
            
        private:
            void FlushDeletedComponents();
            void FlushDeletedEntities();
    };
}

#include "SceneTemplateImpl.h"