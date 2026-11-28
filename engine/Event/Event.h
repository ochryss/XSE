#pragma once

#define EVENT_CLASS_TYPE(type) \
    static EventType GetStaticType() { return EventType::type; } \
    virtual EventType GetEventType() const override { return GetStaticType(); }

namespace xse {
    enum class EventType {
        NONE = 0,

        WINDOW_CLOSE,
        WINDOW_RESIZE,
        WINDOW_FOCUS,
        WINDOW_LOST_FOCUS,

        KEY_PRESS,
        KEY_RELEASE,

        MOUSE_BUTTON_PRESS,
        MOUSE_BUTTON_RELEASE,
        MOUSE_MOVE,
        MOUSE_SCROLL,
    };

    class Event {
        private:
            bool m_Handled = false;
            
        public:
            virtual ~Event() = default;

            virtual EventType GetEventType() const = 0;
            bool IsHandled() const { return m_Handled; }
            void SetHandled(bool handle) { m_Handled = handle; } 
    };

    // Helper for Event Handling
    class EventDispatcher {
        private:
            Event& m_Event;
        
        public:
            explicit EventDispatcher(Event& event) : m_Event(event) {}

            template<typename T_EventType, typename T_Function>
            bool Dispatch(const T_Function& callback, bool ignoreHandled = false) {
                if ((ignoreHandled && m_Event.IsHandled()) || m_Event.GetEventType() != T_EventType::GetStaticType())
                    return false;

                callback(static_cast<T_EventType&>(m_Event));
                return true;
            }
    };
}