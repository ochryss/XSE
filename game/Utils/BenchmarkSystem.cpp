#include "BenchmarkSystem.h"
#include "Benchmark/BenchmarkComponent.h"
#include "Math/Vector2.h"
#include "Renderer/Renderer.h"
#include "Scene/Entity.h"
#include "Scene/Scene.h"
#include "Math/Math.h"

namespace game {
    void BenchmarkSystem::LoopColor() {
        m_CurrentColor.Clamp(0, 255);

        m_CurrentColor.r += m_ColorDirection;
        if (m_ColorDirection > 0 ? m_CurrentColor.r > 125 : m_CurrentColor.r < 1) m_CurrentColor.g += m_ColorDirection;
        if (m_ColorDirection > 0 ? m_CurrentColor.g > 125 : m_CurrentColor.g < 1) m_CurrentColor.b += m_ColorDirection;
        if (m_ColorDirection > 0 ? m_CurrentColor.b > 125 : m_CurrentColor.b < 1) m_ColorDirection *= -1;
    }

    BenchmarkComponent* BenchmarkSystem::Create() {
        BenchmarkComponent* comp = m_Scene->Create<BenchmarkComponent>(
            xse::Vector2(0, 0),
            xse::Vector2(1, 1),
            m_CurrentColor
        );

        return comp;
    }

    void BenchmarkSystem::Start(xse::Scene* scene) {
        m_Scene = scene;
        for (int i = 0; i < m_Config.initialAmount && i < m_Config.maximumAmount; ++i) {
            BenchmarkComponent* comp = Create();
        }

        LoopColor();
    }

    void BenchmarkSystem::Update() {
        if (m_Scene->Entities.size() >= m_Config.maximumAmount) return;

        for (int i = 0; i < m_Config.linearIncrement; ++i) {
            Create();
        }

        LoopColor();
    }
}