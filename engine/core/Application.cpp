#include "Application.h"
#include "Math/Vector2.h"
#include "SDL3/SDL_timer.h"
#include "Window.h"
#include "Graphics/Renderer.h"
#include "Input/Input.h"
#include "Event/Event.h"
//#include "Scene/SceneManager.h"
#include <algorithm>

#include "Scene/Director.h"

namespace xse {
    Application* Application::s_Instance = nullptr;

    Application::Application(const ApplicationSpecification& spec) : m_Specification(spec) {
        s_Instance = this;

        m_Window = new Window({
            .title = m_Specification.title,
            .width = m_Specification.windowWidth, .height = m_Specification.windowHeight,
            .fullscreen = m_Specification.fullscreen, .resizable = m_Specification.resizable
        });

        m_Window->Initialize();
        m_Window->SetEventCallback([this](Event& event) {
            HandleEvent(event);
        });

        //m_SceneManager = new SceneManager();
        m_Director = new Director();
        m_Director->app = this;

        Renderer::Initialize(m_Window, {
            .logicalSize = Vector2(m_Specification.logicalWidth, m_Specification.logicalHeight)
        });
    }

    Application::~Application() {
        Renderer::Terminate();
        m_Window->Terminate();
        s_Instance = nullptr;
    }

    void Application::Initialize() {
        OnInitialization();

        const double frequency = static_cast<double>(SDL_GetPerformanceFrequency());
        double lastTime = static_cast<double>(SDL_GetPerformanceCounter()) / frequency;

        while (!m_IsTerminated) {
            Input::BeginFrame();
            m_Window->ProcessEvents();
            
            const double currentTime = static_cast<double>(SDL_GetPerformanceCounter()) / frequency;
            double deltaTime = currentTime - lastTime;
            lastTime = currentTime;
            // Avoid physics malfunction on stutters/low framerate
            // Effectively freezes instead of compensating for high mspf (ms per frame)
            deltaTime = std::min(deltaTime, 1.0 / 60.0);
            
            deltaTime *= m_TimeScale;

            Renderer::Clear();

            // Application Update
            OnUpdate(deltaTime);
            // Scenes Update
            //m_SceneManager->OnUpdate(deltaTime);
            m_Director->Update();

            // Application Render
            OnRender(deltaTime);
            // Scenes Render
            //m_SceneManager->OnRender(deltaTime);
            m_Director->Render(deltaTime);

            Renderer::Present();
        }
    }

    void Application::Terminate() {
        if (m_IsTerminated) return;
        m_IsTerminated = true;
        OnTermination();
    }

    void Application::HandleEvent(Event& event) {
        Input::OnEvent(event);
        this->OnEvent(event);

        //m_SceneManager->OnEvent(event);
    }
}