#pragma once
#include <cstddef>

namespace xse {
    class Entity;
    class Scene;
    class Director;

    class Component {
        public:
            bool enabled = false;

            Entity* entity = NULL;
            Scene* scene = NULL;
            Director* director = NULL;

            double timescale = 1;

            // double DeltaTime();
            // double TimeScale();

            Component();
            virtual ~Component() = default;

            void Destroy();
            void Remove();

            void init(){}

            virtual void start(){}
            virtual void end(){}

            virtual void always_update(){}
            virtual void update(){}

            virtual void always_unlocked_update(double deltaTime){}
            virtual void unlocked_update(double deltaTime){}

            virtual void render(double deltaTime){}
    };
}