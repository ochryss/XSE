#include "Core/Application.h"
#include "DebugComponent.h"
#include "Graphics/Renderer.h"
#include "Input/Input.h"
#include "Input/InputType.h"
#include "Math/Color.h"
#include "Scene/Director.h"
#include "Scene/Scene.h"
#include "Utils/InputHelper.h"
#include <algorithm>
#include <string>

namespace game {
    void DebugComponent::init(std::string sceneName) {
        scene->hidden = true;
        m_observedScene = sceneName;
    }

    void DebugComponent::unlocked_update(double deltaTime) {
        if (xse::Input::WasKeyPressed(xse::KeyCode::F3)) {
            scene->hidden = !scene->hidden;
        }

        int delta = utils::GetAxis(xse::KeyCode::Down, xse::KeyCode::Up, false);
        double currentTimeScale = director->app->GetTimeScale();
        director->app->SetTimeScale(std::max(currentTimeScale + delta, 0.0));
    }

    void DebugComponent::render(double deltaTime) {
        int fps = (int)(1.0/deltaTime);
        int entityCount = 0;

        if (xse::Scene* scene = director->FindScene(m_observedScene)) {
            entityCount = scene->Entities.size();
        }

        xse::Renderer::DrawText("FPS: " + std::to_string(fps), {0, 0}, xse::Colors::White);
        xse::Renderer::DrawText("Entities: " + std::to_string(entityCount), {0, 10}, xse::Colors::White);
    }
}