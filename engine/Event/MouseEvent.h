#pragma once
#include "Event.h"
#include "Input/InputType.h"
#include "Math/Vector2.h"

namespace xse {
    class MouseEvent : public Event {
        protected:
            Vector2 m_MousePosition;

        public:
            MouseEvent(Vector2 pos) : m_MousePosition(pos) {}

            Vector2 GetMousePosition() const { return m_MousePosition; }
    };

    class MouseDownEvent : public MouseEvent {
        private:
            MouseButton m_Button;

        public:
            explicit MouseDownEvent(MouseButton button, Vector2 pos) : m_Button(button), MouseEvent(pos) {}
            EVENT_CLASS_TYPE(MOUSE_BUTTON_PRESS)

            MouseButton GetButton() const { return m_Button; }
    };

    class MouseUpEvent : public MouseEvent {
        private:
            MouseButton m_Button;

        public:
            explicit MouseUpEvent(MouseButton button, Vector2 pos) : m_Button(button), MouseEvent(pos) {}
            EVENT_CLASS_TYPE(MOUSE_BUTTON_RELEASE)

            MouseButton GetButton() const { return m_Button; }
    };

    class MouseMoveEvent : public MouseEvent {
        private:
            Vector2 m_OldPos;
            Vector2 m_NewPos;
            Vector2 m_Delta;
        
        public:
            explicit MouseMoveEvent(Vector2 oldPos, Vector2 newPos) : m_OldPos(oldPos), m_NewPos(newPos), MouseEvent(newPos) {
                m_Delta = newPos - oldPos;
            }
            EVENT_CLASS_TYPE(MOUSE_MOVE)

            Vector2 GetOldPosition() const { return m_OldPos; }
            Vector2 GetNewPosition() const { return m_NewPos; }
            Vector2 GetPositionDelta() const { return m_Delta; }
    };

    class MouseScrollEvent : public MouseEvent {
        private:
            Vector2 m_ScrollDelta;

        public:
            explicit MouseScrollEvent(Vector2 mousePos, Vector2 scrollDelta)
                : m_ScrollDelta(scrollDelta), MouseEvent(mousePos) {}
            EVENT_CLASS_TYPE(MOUSE_SCROLL)

            Vector2 GetScrollDelta() const { return m_ScrollDelta; }
    };
}