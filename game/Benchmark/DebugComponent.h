#pragma once
#include "Scene/Component.h"
#include <string>

namespace game {
    class DebugComponent : public xse::Component {
        private:
            std::string m_observedScene;

        public:
            void init(const std::string sceneName);
            void unlocked_update(double deltaTime);
            void render(double deltaTime);
    };
}