#pragma once
#include "Data/Data.h"
#include "Scene/Component.h"

namespace game {
    class PlayerComponent : public xse::Component {
        private:
            PlayerData* m_PlayerData;
        
        public:
            void init(PlayerData* playerData);
            ~PlayerComponent();

            void always_update() override;
            void update() override;
            void render(double deltaTime) override;
    };
}