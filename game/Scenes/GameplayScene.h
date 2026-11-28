#pragma once
#include "Math/Vector2.h"
#include "Scene/Scene.h"

namespace game {
    class PlayerData;

    class GameplayScene : public xse::Scene {
        private:
            PlayerData& m_PlayerData;
            xse::Vector2 m_MouseGrabPos;
            bool m_Holding;
        
        public:
            explicit GameplayScene(PlayerData& playerData);

            void OnUpdate(float deltaTime) override;
            void OnRender(float deltaTime) override;
            void OnEvent(xse::Event& event) override;
    };
}