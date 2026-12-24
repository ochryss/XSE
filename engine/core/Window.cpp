#include "Window.h"
#include "Graphics/Renderer.h"
#include "Math/Vector2.h"
#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_rect.h"
#include "SDL3/SDL_video.h"

#include "Input/InputType.h"
#include "Event/MouseEvent.h"
#include "Event/KeyboardEvent.h"
#include "Event/WindowEvent.h"

#include <cassert>

namespace xse {
    void Window::Initialize() {
        bool result = SDL_Init(SDL_INIT_VIDEO);
        assert(result);

        SDL_DisplayID primaryMonitor = SDL_GetPrimaryDisplay();
        SDL_Rect monitorRect;
        SDL_GetDisplayBounds(primaryMonitor, &monitorRect);

        if (m_Specification.fullscreen) {
            m_Specification.width = monitorRect.w;
            m_Specification.height = monitorRect.h;
        }

        m_Handle = SDL_CreateWindow(
            m_Specification.title.c_str(),
            m_Specification.width, m_Specification.height,
            0
        );
    }

    void Window::Terminate() {
        if (!m_IsTerminated) return;
        m_IsTerminated = true;
        SDL_DestroyWindow(m_Handle);
        SDL_Quit();
    }
    
    void Window::SetTitle(const std::string &title) {
        m_Specification.title = title;
        SDL_SetWindowTitle(m_Handle, title.c_str());
    }
    
    const std::string Window::GetTitle() {
        return m_Specification.title;
    }

    void Window::SetSize(const Vector2i &size) {
        m_Specification.width = size.x;
        m_Specification.height = size.y;

        SDL_SetWindowSize(m_Handle, size.x, size.y);
    }

    Vector2i Window::GetSize() const {
        return {m_Specification.width, m_Specification.height};
    }
    
    void Window::SetEventCallback(const EventCallbackFunc &callback) {
        m_EventCallback = callback;
    }
    
    Window::EventCallbackFunc Window::GetEventCallback() {
        return m_EventCallback;
    }

    void Window::ProcessEvents() {
        SDL_Event rawEvent;
        while (SDL_PollEvent(&rawEvent)) {
            switch (rawEvent.type) {
                /// Input
                // Keyboard
                case SDL_EVENT_KEY_DOWN: {
                    KeyCode key = static_cast<KeyCode>(rawEvent.key.scancode);
                    KeyPressEvent event(key, rawEvent.key.repeat);

                    GetEventCallback()(event);
                    break;
                }

                case SDL_EVENT_KEY_UP: {
                    KeyCode key = static_cast<KeyCode>(rawEvent.key.scancode);
                    KeyReleaseEvent event(key, rawEvent.key.repeat);

                    GetEventCallback()(event);
                    break;
                }
                
                // Mouse
                case SDL_EVENT_MOUSE_BUTTON_DOWN: {
                    Vector2 mousePosition(rawEvent.button.x, rawEvent.button.y);
                    MouseButton button = static_cast<MouseButton>(rawEvent.button.button);
                    MouseDownEvent event(button, mousePosition);

                    GetEventCallback()(event);
                    break;
                }

                case SDL_EVENT_MOUSE_BUTTON_UP: {
                    Vector2 mousePosition(rawEvent.button.x, rawEvent.button.y);
                    MouseButton button = static_cast<MouseButton>(rawEvent.button.button);
                    MouseUpEvent event(button, mousePosition);

                    GetEventCallback()(event);
                    break;
                }

                case SDL_EVENT_MOUSE_MOTION: {
                    Vector2 mousePos(rawEvent.motion.x, rawEvent.motion.y);
                    Vector2 delta(rawEvent.motion.xrel, rawEvent.motion.yrel);
                    MouseMoveEvent event(
                        Renderer::WindowToRender(mousePos),
                        Renderer::WindowToRender(mousePos+delta)
                    );

                    GetEventCallback()(event);
                    break;
                }

                case SDL_EVENT_MOUSE_WHEEL: {
                    Vector2 mousePos(rawEvent.wheel.mouse_x, rawEvent.wheel.mouse_y);
                    Vector2 delta(rawEvent.wheel.x, rawEvent.wheel.y);
                    MouseScrollEvent event(mousePos, delta);

                    GetEventCallback()(event);
                    break;
                }

                /// Window
                case SDL_EVENT_WINDOW_CLOSE_REQUESTED: {
                    WindowCloseEvent event{};
                    GetEventCallback()(event);
                    //Terminate();
                    break;
                }

                case SDL_EVENT_WINDOW_RESIZED: {
                    Vector2i oldSize = {m_Specification.width, m_Specification.height};
                    Vector2i newSize = {rawEvent.window.data1, rawEvent.window.data2};
                    WindowResizeEvent event(oldSize, newSize);

                    m_Specification.width = rawEvent.window.data1;
                    m_Specification.height = rawEvent.window.data2;
                    GetEventCallback()(event);
                    break;
                }
                
                case SDL_EVENT_WINDOW_FOCUS_GAINED: {
                    WindowFocusEvent event{};
                    GetEventCallback()(event);
                    break;
                }

                case SDL_EVENT_WINDOW_FOCUS_LOST: {
                    WindowUnfocusEvent event;
                    GetEventCallback()(event);
                    break;
                }

                default:
                    break;
            }
        }
    }
}