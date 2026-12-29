#include "BenchmarkComponent.h"
#include "Input/Input.h"
#include "Input/InputType.h"
#include "Renderer/Renderer.h"
#include "Math/Vector2.h"

namespace game {
    BenchmarkComponent::~BenchmarkComponent() = default;

    void BenchmarkComponent::init(xse::Vector2 position, xse::Vector2 velocity, xse::Color color) {
        m_Position = position;
        m_Velocity = velocity;
        m_Color = color;
    }

    void BenchmarkComponent::unlocked_update() {
        if (xse::Input::IsKeyPressed(xse::KeyCode::Delete)) {
            Destroy();
        }
    }

    void BenchmarkComponent::update() {
        xse::Vector2i screenSize = xse::Renderer::GetState().logicalSize;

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
        
        m_Position += m_Velocity;
    }

    void BenchmarkComponent::render() {
        // * 6.556 Vertices & 3.278 indices per Entity
        for (int i = 0; i < 1'639; i++) {
            xse::Renderer::DrawRectangle(m_Position, m_Size, m_Color);
        }
    }
}