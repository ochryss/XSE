#pragma once
#include <queue>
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

            std::vector<Component*> CallbackList_Update;
            std::vector<Component*> CallbackList_AlwaysUpdate;

            std::vector<Component*> CallbackList_UnlockedUpdate;
            std::vector<Component*> CallbackList_Render;

            double SortDepth;

            void AddComponent(Component* component);

            std::string name;
            bool deleted = false;
            bool paused = false;
            bool hidden = false;
        
        private:
            std::vector<Component*> m_PendingComponents;
            std::vector<Entity*> m_PendingEntities;
            std::queue<Component*> m_ComponentStartQueue;

            void StartComponents();
        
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
            void UnlockedUpdate(double deltaTime);

            void Render(double deltaTime, double framePercent);
            
            void DestroyComponent(Component* component);
            void DestroyEntity(Entity* entity);
            
        private:
            void FlushDeletedComponents();
            void FlushDeletedEntities();
    };
}

#include "SceneTemplateImpl.h"