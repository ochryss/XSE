#include "Profiler.h"
#include "Core/Logger.h"

#include <SDL3/SDL.h>
#include <string>
#define log(txt) Logger::Log(Logger::Level::Info, txt)

namespace xse {
    void Profiler::Log() {
        log(("Frame Time: " + std::to_string(s_CurrentStats.frameTime)+"ms").c_str());
        log(("Update Time: " + std::to_string(s_CurrentStats.updateTime)+"ms").c_str());
        log(("Render Time: " + std::to_string(s_CurrentStats.renderTime)+"ms").c_str());
        log(("BatchFlush Time: " + std::to_string(s_CurrentStats.batchFlushTime)+"ms").c_str());
        log("");
        log(("Draw Calls: " + std::to_string(s_CurrentStats.drawCalls)).c_str());
        log(("Batch Flushes: " + std::to_string(s_CurrentStats.batchFlushes)).c_str());
        log((std::to_string(s_CurrentStats.vertices) + " vertices" + " | " + std::to_string(s_CurrentStats.indices) + " indices").c_str());
        log((std::to_string(s_CurrentStats.triangles) + " triangles").c_str());
        log("-------------------------------------");
    }

    uint64_t Profiler::GetCounter() {
        return SDL_GetPerformanceCounter();
    }

    double Profiler::GetMilliseconds(uint64_t ticks) {
        if (s_Frequency == 0)
            s_Frequency = SDL_GetPerformanceFrequency();

        return (static_cast<double>(ticks) / s_Frequency) * 1000.0;
    }

    void Profiler::BeginFrame() {
        s_CurrentStats = {};
        s_FrameStart = GetCounter();
    }

    void Profiler::EndFrame() {
        const uint64_t elapsed = GetCounter() - s_FrameStart;

        s_CurrentStats.frameTime = GetMilliseconds(elapsed);

        timer += GetMilliseconds(elapsed);
        if (timer >= 5'000) {
            Log();
            timer = 0;
        }

        s_LastStats = s_CurrentStats;
    }

    const ProfilerStats& Profiler::GetStats() {
        return s_LastStats;
    }

    ProfilerStats& Profiler::GetCurrentStats() {
        return s_CurrentStats;
    }

    void Profiler::RecordDrawCall(
        uint64_t vertexCount,
        uint64_t indexCount
    ) {
        s_CurrentStats.drawCalls++;
        s_CurrentStats.vertices += vertexCount;
        s_CurrentStats.indices += indexCount;
        s_CurrentStats.triangles += indexCount / 3;
    }

    void Profiler::RecordBatchFlush() {
        s_CurrentStats.batchFlushes++;
    }
}