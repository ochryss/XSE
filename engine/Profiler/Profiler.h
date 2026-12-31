#pragma once
#include "ProfilerData.h"
#include "SDL3/SDL_stdinc.h"

namespace xse {
    struct ProfilerSnapshot {
        // Timing (performance counter ticks)
        ProfilerData frameTime;
        ProfilerData updateTime;
        ProfilerData renderTime;

        // Rendering
        ProfilerData triangles;
    };

    class Profiler {
        private:
            static inline ProfilerSnapshot m_Snapshot;

            static inline Uint64 m_FrameStart = 0;
            static inline Uint64 m_UpdateStart = 0;
            static inline Uint64 m_RenderStart = 0;

            static inline Uint64 m_SnapshotStart = 0;
            
            static Uint64 GetCounter();
            static double ToMilliseconds(Uint64 value);
            
            static void Log();
            
        public:
            static inline int m_RenderBatches = 0;

            static void Start();
            static void PreUpdate();
            static void PreRender();
            
            static void PostRender();
            static void PostUpdate();
            static void EndFrame();

            static void OnDrawCall(
                uint64_t vertexCount,
                uint64_t indexCount
            );

            static void Reset();

            static const ProfilerSnapshot& GetSnapshot() {
                return m_Snapshot;
            }
    };
}