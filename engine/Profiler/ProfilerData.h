#pragma once
#include "SDL3/SDL_stdinc.h"

namespace xse {
    struct ProfilerData {
        Uint64 minimum = 0;
        Uint64 totalSum = 0;
        Uint64 maximum = 0;

        Uint64 samples = 0;

        void Insert(Uint64 value) {
            if (samples == 0) {
                minimum = value;
                maximum = value;
            } else {
                if (value < minimum) minimum = value;
                if (value > maximum) maximum = value;
            }

                
            samples++;
            totalSum += value;
        }

        Uint64 GetAverage() const {
            return samples > 0 ? totalSum / samples : 0;
        }

        void Clear() {
            minimum = 0;
            totalSum = 0;
            maximum = 0;
            samples = 0;
        }
    };
}