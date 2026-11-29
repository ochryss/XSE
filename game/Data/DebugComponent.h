#pragma once
#include "Data/Data.h"
#include "Scene/Component.h"

namespace game {
    class DebugComponent : public xse::Component {
        private:
            PlayerData* m_PlayerData;

        public:
            void init(PlayerData* playerData);

            void update() override;
            void render(double deltaTime) override;
    };
}