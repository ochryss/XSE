#pragma once
#include "Util/Util.h"
#include <cstddef>
#include <string>
#include <vector>

namespace xse {
    class Entity;
    class Scene;
    class Director;

    class Component {
        private:
            Component& operator=(const Component& rhs);
            Component(const Component& rhs);

        public:
            #define OVERRIDE_FLAG(event) bool overrides_##event = false;
            ENUMERATE_COMPONENT_EVENTS(OVERRIDE_FLAG);
            #undef OVERRIDE_FLAG
        
        public:
            bool deleted = false;
            bool enabled = true;
            bool started = false;

            Entity* entity = NULL;
            Scene* scene = NULL;
            Director* director = NULL;

            double timescale = 1;

            double DeltaTime();
            double FramePercent();
            double TimeScale();

            Component();
            virtual ~Component() = default;

            // * Entity Shortcuts
                template<typename T>
                T* GetComponent();

                template<typename T>
                std::vector<T*> GetAllComponents();

                template<typename T, typename... Params>
                T* AddComponent(Params&&... params);
            // *

            // * Scene Shortcut
                template<typename T, typename... Params>
                T* Create(Params&&... params);
            // *
            
            Scene* GetScene(std::string name);

            void Destroy(); // Destroy owner Entity
            void Remove(); // Destroy itself

            void Init(){}

            virtual void Start(){}
            virtual void End(){}

            virtual void AlwaysUpdate(){}
            virtual void Update(){}
            virtual void UnlockedUpdate(){}

            virtual void Render(){}
    };
}

#include "ComponentTemplateImpl.h"