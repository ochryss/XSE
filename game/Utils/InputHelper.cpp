#include "InputHelper.h"
#include "Input/Input.h"

namespace utils {
    float GetAxis(xse::KeyCode neg, xse::KeyCode pos, bool hold) {
        return hold ? (int)xse::Input::IsKeyPressed(pos) - (int)xse::Input::IsKeyPressed(neg)
            : (int)xse::Input::WasKeyPressed(pos) - (int)xse::Input::WasKeyPressed(neg);
    }
}