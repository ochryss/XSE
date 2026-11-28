#include "UIScene.h"
#include "Core/Application.h"
#include "Data/Data.h"
#include "Event/Event.h"
#include "Event/KeyboardEvent.h"
#include "Graphics/Renderer.h"
#include "Math/Vector2.h"
#include <string>

namespace game {
    UIScene::UIScene(PlayerData& playerData)
        : xse::Scene(1), m_PlayerData(playerData) {}

    void UIScene::OnRender(float deltaTime) {
            float timeScale = xse::Application::Get().GetTimeScale();
            float realDT = (timeScale > 0) ? deltaTime/timeScale : 1;

            int fps = 1/realDT;
            float mspf = std::round(realDT*1000.0f);

            xse::Vector2 logicalSize = xse::Renderer::GetLogicalSize();

            xse::Renderer::DrawDebug({0, 0}, "Position: " + m_PlayerData.position.ToString());
            xse::Renderer::DrawDebug({0, 10}, "Viewport: " + logicalSize.ToString());
            
            xse::Renderer::DrawDebug({0, 30}, "FPS: " + std::to_string(fps));
            xse::Renderer::DrawDebug({0, 40}, "MsPF: " + std::to_string(mspf) + "ms");
            xse::Renderer::DrawDebug({0, 50}, "TimeScale: " + std::to_string(timeScale) + "x");
    }

    // Test for Event Handling
    // Handles the Event (which marks it as cancelled) whenever the
    // player is within bounds, allowing GameplayScene to only consider
    // the Event when it is not within bounds.
    void UIScene::OnEvent(xse::Event& event) {
        xse::EventDispatcher dispatcher(event);

        dispatcher.Dispatch<xse::KeyReleaseEvent>([this](xse::KeyReleaseEvent& e) {
            xse::Vector2 pos = m_PlayerData.position;

            if (e.GetKey() == xse::KeyCode::K) {
                if (pos >= m_PlayerData.position && pos <= m_PlayerData.position+m_PlayerData.size) {
                    e.SetHandled(true);
                }
            }
        });
    }
}