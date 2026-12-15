#pragma once
#include "Scene.h"
#include <string>
#include <vector>

namespace xse {
    class Application;

    class Director {
        private:
            std::vector<Scene*> m_Scenes;

        public:
            Application* app;

            Director();
            ~Director();

            Scene* CreateScene(std::string name, double sortDepth);
            Scene* FindScene(std::string name);

            void Update();
            void UnlockedUpdate(double deltaTime);

            void Render(double deltaTime);
    };
}