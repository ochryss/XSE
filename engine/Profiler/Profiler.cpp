#include "Profiler.h"
#include "SDL3/SDL_stdinc.h"
#include "SDL3/SDL_timer.h"
#include "Core/Logger.h"
#include <string>

namespace xse {
    const Uint64 LOG_INTERVAL = 5'000; // How frequent profiler will log its snapshot (in milliseconds)

    Uint64 Profiler::GetCounter() {
        return SDL_GetPerformanceCounter();
    }
    
    double Profiler::ToMilliseconds(Uint64 value) {
        return ((double)value / SDL_GetPerformanceFrequency())
            * 1000.0;
    }

    void Profiler::Log() {
        Logger::Log("Frame Time: " +
            std::to_string(ToMilliseconds(m_Snapshot.frameTime.GetAverage())) + "ms (avg), " +
            std::to_string(ToMilliseconds(m_Snapshot.frameTime.minimum)) + "ms (min), " +
            std::to_string(ToMilliseconds(m_Snapshot.frameTime.maximum)) + "ms (max)"
        );

        Logger::Log("Update Time: " +
            std::to_string(ToMilliseconds(m_Snapshot.updateTime.GetAverage())) + "ms (avg), " +
            std::to_string(ToMilliseconds(m_Snapshot.updateTime.minimum)) + "ms (min)," +
            std::to_string(ToMilliseconds(m_Snapshot.updateTime.maximum)) + "ms (max)"
        );

        Logger::Log("Render Time: " +
            std::to_string(ToMilliseconds(m_Snapshot.renderTime.GetAverage())) + "ms (avg), " +
            std::to_string(ToMilliseconds(m_Snapshot.renderTime.minimum)) + "ms (min)," +
            std::to_string(ToMilliseconds(m_Snapshot.renderTime.maximum)) + "ms (max)"
        );

        Logger::Log("---------------------");

        Logger::Log("Render Batches: " + std::to_string(m_RenderBatches));

        Logger::Log("Triangles: " +
            std::to_string(m_Snapshot.triangles.GetAverage()) + " (avg), " +
            std::to_string(m_Snapshot.triangles.minimum) + " (min)," +
            std::to_string(m_Snapshot.triangles.maximum) + " (max)"
        );

        Logger::Log("---------------------");

        Reset();
    }

    // Start
    void Profiler::Start() {
        if (m_SnapshotStart == 0)
            Reset();

        m_FrameStart = GetCounter();
    };

    void Profiler::PreUpdate() {
        m_UpdateStart = GetCounter();
    }

    void Profiler::PreRender() {
        m_RenderStart = GetCounter();
    }

    // End
    void Profiler::PostRender() {
        m_Snapshot.renderTime.Insert(
            GetCounter() - m_RenderStart
        );
    }

    void Profiler::PostUpdate() {
        m_Snapshot.updateTime.Insert(
            GetCounter() - m_UpdateStart
        );
    }

    void Profiler::EndFrame() {
        m_Snapshot.frameTime.Insert(
            GetCounter() - m_FrameStart
        );

        if (ToMilliseconds(GetCounter()) - ToMilliseconds(m_SnapshotStart) > LOG_INTERVAL)
            Log();
    }

    void Profiler::OnDrawCall(
        uint64_t vertexCount,
        uint64_t indexCount
    ) {
        m_Snapshot.triangles.Insert(indexCount / 3);
    }

    void Profiler::Reset() {
        m_Snapshot = {};
        m_SnapshotStart = GetCounter();

        m_FrameStart = 0;
        m_UpdateStart = 0;
        m_RenderStart = 0;

        m_RenderBatches = 0;
    }
}