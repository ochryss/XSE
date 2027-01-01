#include "BenchmarkComponent.h"
#include "Input/Input.h"
#include "Input/InputType.h"
#include "Renderer/Renderer.h"
#include "Math/Vector2.h"

namespace game {
    BenchmarkComponent::~BenchmarkComponent() = default;

    void BenchmarkComponent::Init(xse::Vector2 position, xse::Vector2 velocity, xse::Color color, int index) {
        m_Position = position;
        m_Velocity = velocity;
        m_Color = color;

        m_StartLifetime = index;
    }
    
    void BenchmarkComponent::Update() {
        if (xse::Input::IsKeyPressed(xse::KeyCode::Delete)) return Destroy();
        if (xse::Input::IsKeyPressed(xse::KeyCode::Insert)) {
            if (scene) {
                scene->deleted = true;
            }
            return;
        };
        if (++m_Lifetime > m_MaxLifetime+m_StartLifetime) return Destroy();
        if (m_Lifetime < m_StartLifetime) return;

        // * Drag 'n Drop Test
        xse::Vector2 mousePos = xse::Input::GetMousePosition();
        if (xse::Input::IsButtonPressed(xse::MouseButton::LEFT)) {
            bool insideHor = mousePos.x > m_Position.x && mousePos.x < (m_Position.x+m_Size.x);
            bool insideVer = mousePos.y > m_Position.y && mousePos.y < (m_Position.y+m_Size.y);

            if (insideHor && insideVer && !m_holding) {
                m_holding = true;
                m_PosDelta = mousePos - m_Position;
            }
        } else {
            m_holding = false;
            m_PosDelta = {};
        }

        if (m_holding) {
            m_Position = mousePos - m_PosDelta;
        }

        // * Screensaver Test
        if (m_holding) return;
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
        
        m_Position += m_Velocity * (m_IncreasingSpeed ? 1.0f+((float)m_Lifetime/m_MaxLifetime) : 1);
    }

    void BenchmarkComponent::Render() {
        // * 6.556 Vertices & 3.278 indices per Entity
        //for (int i = 0; i < 1'639; i++) {
            xse::Renderer::DrawRectangle(m_Position, m_Size, m_Color);
        //}
    }
}