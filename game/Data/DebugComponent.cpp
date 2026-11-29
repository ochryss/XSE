#include "DebugComponent.h"
#include "Core/Application.h"
#include "Graphics/Renderer.h"
#include "Scene/Director.h"
#include "Input/Input.h"
#include "Input/InputType.h"
#include "Scene/Scene.h"
#include <string>

namespace game {
    void DebugComponent::init(PlayerData* playerData) {
        m_PlayerData = playerData;
    }

    void DebugComponent::update() {
        if (xse::Input::WasKeyPressed(xse::KeyCode::F3)) {
            scene->hidden = !scene->hidden;
        }
    }

    void DebugComponent::render(double deltaTime) {
        float timeScale = director->app->GetTimeScale();
        float realDT = (timeScale > 0) ? deltaTime/timeScale : 1;

        int fps = 1/realDT;
        float mspf = std::round(realDT*1000.0f);

        xse::Vector2 logicalSize = xse::Renderer::GetLogicalSize();

        xse::Renderer::DrawDebug({0, 0}, "Position: " + m_PlayerData->position.ToString());
        xse::Renderer::DrawDebug({0, 10}, "Size: " + m_PlayerData->size.ToString());

        xse::Renderer::DrawDebug({0, 30}, "Viewport: " + logicalSize.ToString());
        xse::Renderer::DrawDebug({0, 40}, "Entity Count: " + std::to_string(director->FindScene("ECS TEST")->Entities.size()));
        
        xse::Renderer::DrawDebug({0, 60}, "FPS: " + std::to_string(fps));
        xse::Renderer::DrawDebug({0, 70}, "MsPF: " + std::to_string(mspf) + "ms");
        xse::Renderer::DrawDebug({0, 80}, "TimeScale: " + std::to_string(timeScale) + "x");
    }
}