#pragma once
#include <vector>

namespace xse {
    class Scene;
    class Component;

    class Entity {
        public:
            bool deleted = false;
            
            ~Entity() = default;

            Scene* scene;
            std::vector<Component*> components;

            void Add(Component* component);
            void Remove(Component* component);
            
            template<typename T>
            T* GetComponent();

            template<typename T>
            std::vector<T*> GetAllComponents();

            template<typename T, typename... Params>
            T* AddComponent(Params&&... params);
    };
}

#include "EntityTemplateImpl.h"