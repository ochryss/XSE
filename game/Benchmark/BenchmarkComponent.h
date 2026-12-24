#pragma once
#include "Math/Color.h"
#include "Math/Vector2.h"
#include "Scene/Component.h"

namespace game {
    class BenchmarkComponent : public xse::Component {
        private:
            xse::Vector2 m_Position;
            xse::Vector2 m_Velocity;
            xse::Vector2 m_Size = {8, 8};
            bool paused = false; // Hacky

            xse::Color m_Color = xse::Colors::Black;
        
        public:
            ~BenchmarkComponent();

            void init(xse::Vector2 position, xse::Vector2 velocity, xse::Color color = xse::Colors::Black);

            void always_unlocked_update(double deltaTime) override;

            void update() override;
            void render(double deltaTime) override;
    };
}