#include "Core/Application.h"
#include "DebugComponent.h"
#include "Renderer/Renderer.h"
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
        m_observedScene = sceneName;
    }

    void DebugComponent::unlocked_update() {
        if (xse::Input::WasKeyPressed(xse::KeyCode::F3)) {
            scene->hidden = !scene->hidden;
        }

        int delta = utils::GetAxis(xse::KeyCode::Down, xse::KeyCode::Up, false);
        double currentTimeScale = director->app->GetTimeScale();
        director->app->SetTimeScale(std::max(currentTimeScale + delta, 0.0));
    }

    void DebugComponent::render() {
        double currentTimeScale = director->app->GetTimeScale();
        int entityCount = 0;
        int componentCount = 0;

        if (xse::Scene* scene = GetScene(m_observedScene)) {
            entityCount = scene->Entities.size();
            componentCount = scene->Components.size();
        }

        xse::Renderer::DrawRectangle({0,0}, {120, 35}, {0, 0, 0, 150});
        xse::Renderer::DrawText("MSPF: " + std::to_string(DeltaTime()*1000) + "ms", {0, 0}, xse::Colors::White);
        xse::Renderer::DrawText("Frame Percent: " + std::to_string(FramePercent()) + "%", {0, 10}, xse::Colors::White);
        xse::Renderer::DrawText("Tris: " + std::to_string(xse::Renderer::IndicesCount()/3) + " | Verts: " + std::to_string(xse::Renderer::VerticesCount()), {0, 20}, xse::Colors::White);

        xse::Renderer::DrawText("Timescale: " + std::to_string(currentTimeScale)+"x", {0, 40}, xse::Colors::White);
        xse::Renderer::DrawText("Entities: " + std::to_string(entityCount), {0, 50}, xse::Colors::White);
        xse::Renderer::DrawText("Components: " + std::to_string(componentCount), {0, 60}, xse::Colors::White);
    }
}