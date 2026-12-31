#pragma once
#include <cstdint>

namespace xse {
    struct ProfilerStats {
        // Timing (ms)
        double frameTime = 0.0;
        double updateTime = 0.0;
        double renderTime = 0.0;
        double batchFlushTime = 0.0;

        // Rendering
        uint64_t drawCalls = 0;
        uint64_t batchFlushes = 0;
        uint64_t vertices = 0;
        uint64_t indices = 0;
        uint64_t triangles = 0;
    };
}