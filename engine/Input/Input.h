#pragma once
#include "InputType.h"
#include "Math/Vector2.h"

namespace xse {
    class Event;

    class Input {
        private:
            static Vector2 MouseToLogical(Vector2 position);
        public:
            static bool IsKeyPressed(KeyCode key);
            static bool WasKeyPressed(KeyCode key);
            static bool WasKeyReleased(KeyCode key);

            static Vector2 GetMousePosition();

            static bool IsButtonPressed(MouseButton button);
            static bool WasButtonPressed(MouseButton button);
            static bool WasButtonReleased(MouseButton button);

            static void BeginFrame();
            static void OnEvent(Event& event);
    };
}