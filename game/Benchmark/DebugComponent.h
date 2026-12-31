#pragma once
#include "Scene/Component.h"
#include <string>

namespace game {
    class DebugComponent : public xse::Component {
        private:
            std::string m_observedScene;

        public:
            void Init(const std::string sceneName);
            void UnlockedUpdate() override;
            void Render() override;
    };
}