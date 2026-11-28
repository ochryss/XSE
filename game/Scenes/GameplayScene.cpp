#include "Data/Data.h"
#include "Event/Event.h"
#include "Event/KeyboardEvent.h"
#include "Event/MouseEvent.h"
#include "Graphics/Renderer.h"
#include "Input/Input.h"
#include "Input/InputType.h"
#include "Math/Vector2.h"
#include "Utils/InputHelper.h"
#include <iostream>
#include <string>
#include "GameplayScene.h"

namespace game {
    GameplayScene::GameplayScene(PlayerData& playerData)
        : xse::Scene(2), m_PlayerData(playerData) {}

    void GameplayScene::OnUpdate(float deltaTime) {
        float horizontalAxis = utils::GetAxis(xse::KeyCode::Left, xse::KeyCode::Right);
        float verticalAxis = utils::GetAxis(xse::KeyCode::Up, xse::KeyCode::Down);

        float sizeAxis = utils::GetAxis(xse::KeyCode::Equal, xse::KeyCode::Minus);
        xse::Vector2 logicalSize = xse::Renderer::GetLogicalSize();
        xse::Renderer::SetLogicalSize(logicalSize + xse::Vector2(sizeAxis, sizeAxis*0.56) * 32 * deltaTime);

        m_PlayerData.position += xse::Vector2(horizontalAxis, verticalAxis) * 100 * deltaTime;
    }

    void GameplayScene::OnRender(float deltaTime) {
        xse::Renderer::DrawRect(m_PlayerData.position, m_PlayerData.size, xse::Colors::Red);
    }

    // Test for Event Handling
    // Resets the player position whenever the player press K.
    // If the event is handled by UIScene, it doesn't allow it
    // to take effect.
    void GameplayScene::OnEvent(xse::Event &event) {
        xse::EventDispatcher dispatcher(event);

        dispatcher.Dispatch<xse::KeyReleaseEvent>([this](xse::KeyReleaseEvent& e) {
            if (e.GetKey() == xse::KeyCode::K) {
                m_PlayerData.position = {0, 0};
            }
        }, true);

        dispatcher.Dispatch<xse::MouseDownEvent>([this](xse::MouseDownEvent& e) {
            if (e.GetButton() != xse::MouseButton::LEFT) return;
            xse::Vector2 mousePos = xse::Input::GetMousePosition();

            bool leftTopCorner = mousePos.x >= m_PlayerData.position.x && mousePos.y >= m_PlayerData.position.y;
            bool rightBotCorner = mousePos.x <= m_PlayerData.position.x+m_PlayerData.size.x && mousePos.y <= m_PlayerData.position.y+m_PlayerData.size.y;

            if (leftTopCorner && rightBotCorner) {
                m_Holding = true;
                m_MouseGrabPos = mousePos-m_PlayerData.position;
            }
        });

        dispatcher.Dispatch<xse::MouseUpEvent>([this](xse::MouseUpEvent& e) {
            if (e.GetButton() != xse::MouseButton::LEFT) return;
            m_Holding = false;
            m_MouseGrabPos = {};
        });

        dispatcher.Dispatch<xse::MouseMoveEvent>([this](xse::MouseMoveEvent& e) {
            if (!m_Holding) return;
            xse::Vector2 mousePos = xse::Input::GetMousePosition();
            m_PlayerData.position = xse::Vector2(mousePos.x, mousePos.y) - m_MouseGrabPos;
        });
    }
}