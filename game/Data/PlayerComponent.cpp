#include "PlayerComponent.h"
#include "Core/Application.h"
#include "Scene/Director.h"
#include "Graphics/Renderer.h"
#include "Input/Input.h"
#include "Input/InputType.h"
#include "Math/Color.h"
#include "Math/Vector2.h"
#include "Scene/Scene.h"
#include "Utils/InputHelper.h"
#include <cmath>
#include <string>

namespace game {
    void PlayerComponent::init(PlayerData* playerData) {
        m_PlayerData = playerData;
        m_PlayerData->i++;
    }

    PlayerComponent::~PlayerComponent() {
        m_PlayerData->size += {2, 2};
        m_PlayerData->position = xse::Renderer::GetLogicalSize().GetCenter() - m_PlayerData->size.GetCenter();
    }

    void PlayerComponent::always_update() {
        if (xse::Input::WasKeyPressed(xse::KeyCode::Enter)) {
            scene->paused = !scene->paused;
        }
    }

    void PlayerComponent::update() {
        if (xse::Input::WasKeyPressed(xse::KeyCode::Delete)) {
            scene->Create<PlayerComponent>(m_PlayerData);
            Destroy();
            return;
        }

        float appTimescale = director->app->GetTimeScale();

        if (xse::Input::WasKeyPressed(xse::KeyCode::Up)) appTimescale++;
        if (xse::Input::WasKeyPressed(xse::KeyCode::Down)) appTimescale--;
        director->app->SetTimeScale(appTimescale);

        float horAxis = utils::GetAxis(xse::KeyCode::A, xse::KeyCode::D);
        float verAxis = utils::GetAxis(xse::KeyCode::W, xse::KeyCode::S);

        m_PlayerData->position += xse::Vector2(horAxis, verAxis) * 1.0f/60.0f * appTimescale;
    }

    void PlayerComponent::render(double deltaTime) {
        xse::Vector2 textOffset = xse::Vector2(-1 - (1 * (int)(log10(m_PlayerData->i))), -2);

        xse::Renderer::DrawRect(m_PlayerData->position, m_PlayerData->size, xse::Colors::Red);
        xse::Renderer::DrawDebug((m_PlayerData->position + m_PlayerData->size.GetCenter() + textOffset)*1.0f/0.45f, std::to_string(m_PlayerData->i));
    }
}