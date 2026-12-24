#pragma once
#include <vector>

namespace xse {
    class Scene;
    class Component;

    class Entity {
        public:
            ~Entity();

            bool m_DestroyQueued = false;
            Scene* scene;
            std::vector<Component*> components;

            void Add(Component* component);
            
            template<typename T>
            T* GetComponent();

            void AlwaysUpdate();
            void Update();

            void AlwaysUnlockedUpdate(double deltaTime);
            void UnlockedUpdate(double deltaTime);

            void Render(double deltaTime);
    };
}

#include "EntityTemplateImpl.h"