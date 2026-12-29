#pragma once

namespace xse::math {
    template<typename T>
    constexpr T at_least(T val, T min) {
        return val < min ? min : val;
    }

    template<typename T>
    constexpr T at_most(T val, T max) {
        return val > max ? max : val;
    }

    template<typename T>
    constexpr T clamp(T val, T min, T max) {
        return at_least(at_most(val, max), min);
    }
}