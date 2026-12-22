#include "Application.h"
#include "Math/Vector2.h"
#include "SDL3/SDL_timer.h"
#include "Window.h"
#include "Graphics/Renderer.h"
#include "Input/Input.h"
#include "Event/Event.h"
#include <cstdint>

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
        m_TickFrequency = SDL_GetPerformanceFrequency();
        m_LastTime = SDL_GetPerformanceCounter();
        m_UpdateAccumulator = 0;

        m_FixedDeltaTime = m_TickFrequency / 30;
        m_DesiredFrametime = m_TickFrequency / 30;

        OnInitialization();

        while (!m_IsTerminated) {
            Input::BeginFrame();
            m_Window->ProcessEvents();

            const uint64_t currentTime = SDL_GetPerformanceCounter();
            uint64_t deltaTime = currentTime - m_LastTime;
            m_LastTime = currentTime;

            m_UpdateAccumulator += deltaTime;
            if (m_UpdateAccumulator > m_TickFrequency /4) {
                m_UpdateAccumulator = m_TickFrequency /4;
            }

            int64_t consumedDT = deltaTime;
            while (m_UpdateAccumulator >= m_DesiredFrametime) {
                m_UpdateAccumulator -= m_DesiredFrametime;
                DoFixedUpdate();

                if (consumedDT > m_DesiredFrametime) {
                    DoUnlockedUpdate(m_FixedDeltaTime);
                    consumedDT -= m_DesiredFrametime;
                }
            }

            // ! May not be the best thing to do here lol
            if (consumedDT > 0) DoUnlockedUpdate((double)consumedDT / m_TickFrequency);

            Renderer::Clear();

            double rdt = (double)deltaTime / m_TickFrequency; // Delta Time in seconds
            double rft = (double)m_UpdateAccumulator / m_DesiredFrametime;
            
            OnRender(rdt);
            m_Director->Render(rdt);

            Renderer::Present();
        }
    }

    void Application::DoFixedUpdate() {
        m_Director->Update();
    }
    
    void Application::DoUnlockedUpdate(double deltaTime) {
        OnUpdate(deltaTime);
        m_Director->UnlockedUpdate(deltaTime);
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