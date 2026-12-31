#pragma once
#include "Math/Color.h"

namespace xse { class Scene; }

namespace game {
    class BenchmarkComponent;

    struct BenchmarkConfig {
        int initialAmount;
        int linearIncrement;
        int maximumAmount;
    };

    class BenchmarkSystem {
        private:
            BenchmarkConfig m_Config;
            xse::Scene* m_Scene;

            xse::Color m_CurrentColor = {0,0,0};
            int m_ColorDirection = 1;

            void LoopColor();
            BenchmarkComponent* Create(int index);
        
        public:
            BenchmarkSystem(const BenchmarkConfig& config) : m_Config(config) {}

            void Start(xse::Scene* scene);
            void Update();
    };
}