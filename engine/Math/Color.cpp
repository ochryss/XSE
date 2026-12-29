#include "Color.h"
#include "Math.h"

namespace xse {
    Color Color::Clamped(float min, float max, bool clampAlpha) {
        return {
            math::clamp(r, min, max),
            math::clamp(g, min, max),
            math::clamp(b, min, max),
            clampAlpha ? math::clamp(a, min, max) : a,
        };
    }

    Color Color::Clamped(int min, int max, bool clampAlpha) {
        return {
            math::clamp(r, (float) min, (float) max),
            math::clamp(g, (float) min, (float) max),
            math::clamp(b, (float) min, (float) max),
            clampAlpha ? math::clamp(a, (float) min, (float) max) : a,
        };
    };
}