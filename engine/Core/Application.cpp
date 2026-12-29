#include "Application.h"
#include "Core/Application.h"
#include "Core/Logger.h"
#include "SDL3/SDL_timer.h"
#include "Window.h"
#include "Renderer/Renderer.h"
#include "Input/Input.h"
#include "Event/Event.h"
#include "Math/Math.h"
#include <cstdint>
#include <string>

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

        Renderer::Initialize(&m_Window->GetHandle(), {
            .useLogicalPresentation = true,
            .logicalSize = { m_Specification.logicalWidth, m_Specification.logicalHeight },
            .vsync = m_Specification.vsync
        });
    }

    Application::~Application() {
        Renderer::Terminate();
        delete m_Director;

        m_Window->Terminate();
        delete m_Window;
        s_Instance = nullptr;
    }

    void Application::Initialize() {
        m_TickFrequency = SDL_GetPerformanceFrequency();
        m_LastTime = SDL_GetPerformanceCounter();
        m_UpdateAccumulator = 0;

        m_FixedDeltaTime = m_TickFrequency / 60;
        m_DesiredFrametime = m_TickFrequency / 60;

        OnInitialization();

        while (!m_IsTerminated) {
            Logger::Log(Logger::Level::Info, "-----------------------------------------");
            Input::BeginFrame();
            m_Window->ProcessEvents();

            int64_t deltaTime = GetFrameTime();

            AccumulateTime(deltaTime);
            ConsumeTime(deltaTime);

            double deltaTimeSeconds = (double)deltaTime / m_TickFrequency; // Delta Time in seconds
            double framePercent = (double)m_UpdateAccumulator / m_DesiredFrametime;
            
            DoRender(deltaTimeSeconds, framePercent);
        }
    }

    int64_t Application::GetFrameTime() {
        const int64_t currentTime = SDL_GetPerformanceCounter();
        int64_t deltaTime = currentTime - m_LastTime;
        m_LastTime = currentTime;

        return deltaTime;
    }

    void Application::AccumulateTime(int64_t& deltaTime) {
        deltaTime *= m_TimeScale;
        m_UpdateAccumulator += deltaTime;

        // Prevent a spiral of death
        if (m_UpdateAccumulator > m_DesiredFrametime * 8 * math::at_least(m_TimeScale, 1)) {
            m_UpdateAccumulator = m_DesiredFrametime + m_UpdateAccumulator%m_DesiredFrametime;
            deltaTime = m_DesiredFrametime;
        }
    }

    void Application::ConsumeTime(int64_t deltaTime) {
        const uint64_t beforeUpdateLoop = SDL_GetPerformanceCounter();
        int64_t consumedDT = deltaTime;

        while (m_UpdateAccumulator >= m_DesiredFrametime) {
            m_UpdateAccumulator -= m_DesiredFrametime;
            DoFixedUpdate();

            if (consumedDT > m_DesiredFrametime) {
                DoUnlockedUpdate(m_FixedDeltaTime);
                consumedDT -= m_DesiredFrametime;
            }
        }
        
        if (consumedDT > 0) DoUnlockedUpdate((double)consumedDT / m_TickFrequency);
        
        const uint64_t afterUpdateLoop = SDL_GetPerformanceCounter();
        float deltaUpdateLoop = ((double)(afterUpdateLoop - beforeUpdateLoop) / m_TickFrequency);
        Logger::Log(Logger::Level::Info, ("Took " + std::to_string(deltaUpdateLoop) + "s to update;").c_str());
    }

    void Application::DoFixedUpdate() {
        OnUpdate();
        m_Director->Update();
    }

    void Application::DoRender(double deltaTime, double framePercent) {
        const uint64_t beforeRender = SDL_GetPerformanceCounter();

        Renderer::BeginFrame();

        OnRender(deltaTime);
        m_Director->Render(deltaTime, framePercent);

        Renderer::EndFrame();

        // * Logging
        const uint64_t afterRender = SDL_GetPerformanceCounter();
        float deltaRender = ((double)(afterRender - beforeRender) / m_TickFrequency);
        Logger::Log(Logger::Level::Info, ("Took " + std::to_string(deltaRender) + "s to render; | ( Total: " + std::to_string(deltaTime) +"s )").c_str());
    }
    
    void Application::DoUnlockedUpdate(double deltaTime) {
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

        //m_Director->OnEvent(event);
    }
}