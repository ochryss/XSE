#pragma once
#include "Event/Event.h"
#include "Math/Vector2.h"

namespace xse {
    class WindowCloseEvent : public Event {
        public:
            EVENT_CLASS_TYPE(WINDOW_CLOSE);
    };

    class WindowResizeEvent : public Event {
        private:
            Vector2i m_OldSize;
            Vector2i m_NewSize;
            Vector2i m_Delta;

        public:
            WindowResizeEvent(Vector2i oldSize, Vector2i newSize) : m_OldSize(oldSize), m_NewSize(newSize) {
                m_Delta = newSize - oldSize;
            }
            EVENT_CLASS_TYPE(WINDOW_RESIZE);

            Vector2i GetOldSize() const { return m_OldSize; }
            Vector2i GetNewSize() const { return m_NewSize; }
            Vector2i GetDelta() const { return m_Delta; }
    };

    class WindowFocusEvent : public Event {
        public:
            EVENT_CLASS_TYPE(WINDOW_FOCUS);
    };

    class WindowUnfocusEvent : public Event {
        public:
            EVENT_CLASS_TYPE(WINDOW_LOST_FOCUS);
    };
}