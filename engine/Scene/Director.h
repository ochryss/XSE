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

            double deltaTime;
            double framePercent;

            Scene* CreateScene(std::string name, double sortDepth);
            Scene* FindScene(std::string name);

            void Update();
            void Render(double deltaTime, double framePercent);
            void UnlockedUpdate(double deltaTime);
    };
}