#include "Input.h"
#include "Event/Event.h"
#include "Event/KeyboardEvent.h"
#include "Event/MouseEvent.h"
#include "InputType.h"
#include "Math/Vector2.h"
#include "SDL3/SDL_scancode.h"
#include <array>

#include "Core/Application.h"
#include "Core/Window.h"
#include "Graphics/Renderer.h"
#include <cstddef>
#include <iostream>
#include <ostream>
#include <stdbool.h>

namespace xse {
    namespace {
        struct InputState {
            std::array<bool, SDL_SCANCODE_COUNT> keys{};
            std::array<bool, SDL_SCANCODE_COUNT> keysPressed{};
            std::array<bool, SDL_SCANCODE_COUNT> keysReleased{};

            std::array<bool, 6> mouseButtons{};
            std::array<bool, 6> mouseButtonsPressed{};
            std::array<bool, 6> mouseButtonsReleased{};

            Vector2 mousePosition{};
            Vector2 mouseDelta{};
            Vector2 mouseScroll{};
        };

        InputState s_State{};
    }

    void Input::BeginFrame() {
        s_State.keysPressed.fill(false);
        s_State.keysReleased.fill(false);

        s_State.mouseButtonsPressed.fill(false);
        s_State.mouseButtonsReleased.fill(false);

        s_State.mouseDelta = {};
        s_State.mouseScroll = {};
    }

    Vector2 Input::GetMousePosition() {
        return s_State.mousePosition;
    }
    
    bool Input::IsKeyPressed(KeyCode key) {
        const auto index = static_cast<size_t>(key);
        
        return index < s_State.keys.size()
        && s_State.keys[index];
    }

    bool Input::WasKeyPressed(KeyCode key) {
        const auto index = static_cast<size_t>(key);
        
        return index < s_State.keysPressed.size()
        && s_State.keysPressed[index];
    }
    
    bool Input::WasKeyReleased(KeyCode key) {
        const auto index = static_cast<size_t>(key);
        
        return index < s_State.keysReleased.size()
        && s_State.keysReleased[index];
    }

    bool Input::IsButtonPressed(MouseButton button) {
        const auto index = static_cast<size_t>(button);

        return index < s_State.mouseButtons.size()
            && s_State.mouseButtons[index];
    }

    bool Input::WasButtonPressed(MouseButton button) {
        const auto index = static_cast<size_t>(button);

        return index < s_State.mouseButtonsPressed.size()
            && s_State.mouseButtonsPressed[index];
    }

    bool Input::WasButtonReleased(MouseButton button) {
        const auto index = static_cast<size_t>(button);

        return index < s_State.mouseButtonsReleased.size()
            && s_State.mouseButtonsReleased[index];
    }
    
    void Input::OnEvent(Event &event) {
        // EventDispatcher dispatcher(event);

        // dispatcher.Dispatch<KeyPressEvent>([](KeyPressEvent& e) {
        //     KeyCode xseKey = e.GetKey();
        //     const auto key = static_cast<size_t>(xseKey);

        //     if (key >= s_State.keys.size()) return;
        //     if (!s_State.keys[key]) {
        //         s_State.keysPressed[key] = true;
        //     }

        //     s_State.keys[key] = true;
        // });

        switch (event.GetEventType()) {
            // Keyboard
            case EventType::KEY_PRESS: {
                auto& e = static_cast<KeyPressEvent&>(event);
                KeyCode xseKey = e.GetKey();
                const auto key = static_cast<size_t>(xseKey);

                //std::cout << "[INPUT] Pressed F3: " << (xseKey == KeyCode::F3 ? "YES" : "NO") << std::endl;
                if (key >= s_State.keys.size()) break;
                if (!s_State.keys[key]) {
                    s_State.keysPressed[key] = true;
                    //std::cout << "[INPUT] First time F3 Press: " << (xseKey == KeyCode::F3 ? "YES" : "NO") << std::endl;
                }

                s_State.keys[key] = true;
                break;
            }

            case EventType::KEY_RELEASE: {
                auto& e = static_cast<KeyReleaseEvent&>(event);
                KeyCode xseKey = e.GetKey();
                const auto key = static_cast<size_t>(xseKey);

                if (key >= s_State.keys.size()) break;
                if (s_State.keys[key]) s_State.keysReleased[key] = true;

                s_State.keys[key] = false;
                break;
            }

            // Mouse
            case EventType::MOUSE_BUTTON_PRESS: {
                auto& e = static_cast<MouseDownEvent&>(event);
                size_t button = static_cast<size_t>(e.GetButton());


                if (!s_State.mouseButtons[button]) {
                    s_State.mouseButtonsPressed[button] = true;
                }

                s_State.mouseButtons[button] = true;
                break;
            }

            case EventType::MOUSE_BUTTON_RELEASE: {
                auto& e = static_cast<MouseUpEvent&>(event);
                size_t button = static_cast<size_t>(e.GetButton());

                if (s_State.mouseButtons[button]) {
                    s_State.mouseButtonsReleased[button] = true;
                }

                s_State.mouseButtons[button] = false;
                break;
            }

            case EventType::MOUSE_MOVE: {
                auto& e = static_cast<MouseMoveEvent&>(event);

                s_State.mousePosition = Renderer::ScreenToLogical(e.GetNewPosition());
                s_State.mouseDelta += e.GetPositionDelta();
                break;
            }

            case EventType::MOUSE_SCROLL: {
                auto& e = static_cast<MouseScrollEvent&>(event);
                
                s_State.mouseScroll += e.GetScrollDelta();
                break;
            }

            default:
                break;
        }
    }
}