#pragma once
#include "SDL3/SDL_stdinc.h"
#include <algorithm>
#include <cstdint>
#include <string>

namespace xse {
    struct ApplicationSpecification {
        std::string title;
        int windowWidth = 1280, windowHeight = 720;
        bool resizable = false, fullscreen = false;

        int logicalWidth = 320, logicalHeight = 180;
        bool vsync = false;
    };

    class Director;
    class Window;
    class Event;

    class Application {
        private:
            static Application* s_Instance;
            ApplicationSpecification m_Specification;

            Window* m_Window = nullptr;
            Director* m_Director = nullptr;
            
            bool m_IsTerminated = false;
            int m_TimeScale = 1;

            Uint64 m_TickFrequency = 0;
            Uint64 m_LastTime = 0;
            
            Uint64 m_FixedDeltaTime = 333'333ULL;
            Uint64 m_UpdateAccumulator = 0;
        
        private:
            void InitSystems();
            void CloseSystems();

            void ProcessEvents();
            void HandleEvent(Event& event);

            int64_t GetFrameTime();
            void AccumulateTime(int64_t& deltaTime);
            void ConsumeTime(int64_t deltaTime);

            void DoFixedUpdate();
            void DoRender(double deltaTime, double framePercent);
            void DoUnlockedUpdate(double deltaTime);

        protected:
            Uint64 m_DesiredFrametime = 333'333ULL;

            virtual void OnInitialization() {}
            virtual void OnTermination() {}
            
            virtual void OnUpdate() {}
            virtual void OnRender(float deltaTime) {} // ! Deprecate?
            virtual void OnEvent(Event& event) {}
        
        public:
            Application(const ApplicationSpecification& spec);
            ~Application();

            void Initialize();
            void Terminate();

            void SetTimeScale(float timeScale) { this->m_TimeScale = std::max(timeScale, 0.0f); }
            float GetTimeScale() const { return m_TimeScale; }

            inline Window& GetWindow() const { return *m_Window; }
            inline Director* GetDirector() const { return m_Director; }
            static Application& Get() { return *s_Instance; }
    };

    Application* CreateApplication(int argc, char **argv);
}