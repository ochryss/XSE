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

            xse::Color m_Color = xse::Colors::Black;

            int m_Lifetime = 0;
            int m_StartLifetime = 0; // ! Hacky

            // * Benchmark Settings
            int m_MaxLifetime = 10'000; // How many loops this component will live on
            bool m_IncreasingSpeed = false;

            // * Drag 'n Drop Test
            bool m_holding = false;
            xse::Vector2 m_PosDelta;
        
        public:
            ~BenchmarkComponent();

            void Init(xse::Vector2 position, xse::Vector2 velocity, xse::Color color = xse::Colors::Black, int index = 0);

            void Update() override;
            void Render() override;
    };
}