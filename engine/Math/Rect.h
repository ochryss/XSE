#pragma once
#include "Math/Vector2.h"

namespace xse {
    struct Rect {
        float x = 0, y = 0;             // Position
        float width = 0, height = 0;    // Size

        // Utils
        Vector2 GetPosition() const { return {x, y}; }
        Vector2 GetSize() const { return {width, height}; }

        Vector2 GetCenter() const { return (GetPosition() + GetSize()) / 2.0f; };
        float GetArea() const { return width * height; };

        float GetLeft() const { return x; };
        float GetRight() const { return x + width; };

        float GetTop() const { return y; };
        float GetBottom() const { return y + height; };

        bool Contains(const Vector2& point) const {
            return (point.x >= GetLeft() && point.x <= GetRight()) &&
                (point.y >= GetTop() && point.y <= GetBottom());
        }
    };
}