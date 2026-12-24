#include "BenchmarkComponent.h"
#include "Graphics/Renderer.h"
#include "Math/Vector2.h"
#include "Scene/Scene.h"
#include "Input/Input.h"
#include "Input/InputType.h"
#include "Scene/Director.h"
#include "Core/Application.h"

namespace game {
    BenchmarkComponent::~BenchmarkComponent() = default;

    void BenchmarkComponent::init(xse::Vector2 position, xse::Vector2 velocity, xse::Color color) {
        m_Position = position;
        m_Velocity = velocity;
        m_Color = color;
    }

    void BenchmarkComponent::always_unlocked_update(double deltaTime) {
        if (xse::Input::WasKeyPressed(xse::KeyCode::Enter)) {
            scene->paused = !paused;
            paused = !paused;
        }
    }

    void BenchmarkComponent::update() {
        const float timescale = director->app->GetTimeScale();
        xse::Vector2i screenSize = xse::Renderer::GetLogicalSize();

        m_Position += m_Velocity * timescale;

        // Horizontal collision
        if (m_Position.x < 0) {
            m_Position.x = 0;
            m_Velocity.x *= -1;
        }

        if (m_Position.x + m_Size.x > screenSize.x) {
            m_Position.x = screenSize.x - m_Size.x;
            m_Velocity.x *= -1;
        }

        // Vertical collision
        if (m_Position.y < 0) {
            m_Position.y = 0;
            m_Velocity.y *= -1;
        }

        if (m_Position.y + m_Size.y > screenSize.y) {
            m_Position.y = screenSize.y - m_Size.y;
            m_Velocity.y *= -1;
        }
    }

    void BenchmarkComponent::render(double deltaTime) {
        xse::Renderer::DrawRect(m_Position, m_Size, m_Color);
    }
}