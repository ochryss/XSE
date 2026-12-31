#pragma once
#include "ProfilerStats.h"
#include <cstdint>

#pragma once

#include "ProfilerStats.h"

namespace xse {
    class Profiler {
    public:
        static void BeginFrame();
        static void EndFrame();
        static void Log();

        static const ProfilerStats& GetStats();
        static ProfilerStats& GetCurrentStats();

        static void RecordDrawCall(
            uint64_t vertexCount,
            uint64_t indexCount
        );

        static void RecordBatchFlush();

        static double GetMilliseconds(uint64_t ticks);

        static uint64_t GetCounter();

    private:
        inline static ProfilerStats s_CurrentStats{};
        inline static ProfilerStats s_LastStats{};

        inline static uint64_t s_FrameStart = 0;
        inline static uint64_t s_Frequency = 0;

        inline static uint64_t timer = 0;
    };
}