#pragma once

#include "event.hpp"

namespace Klein {

class MouseMovedEvent : public Event
{
public:
    MouseMovedEvent(float mouse_x, float mouse_y) : m_mouse_x(mouse_x), m_mouse_y(mouse_y) {}

    inline float get_x() const { return m_mouse_x; }
    inline float get_y() const { return m_mouse_y; }

    EVENT_TYPE(MouseMove)

private:
    float m_mouse_x;
    float m_mouse_y;
};

class MouseScrollEvent : public Event
{
public:
    MouseScrollEvent(float scroll_x, float scroll_y) : m_scroll_x(scroll_x), m_scroll_y(scroll_y) {}

    inline float get_scroll_x() const { return m_scroll_x; }
    inline float get_scroll_y() const { return m_scroll_y; }

    EVENT_TYPE(MouseScroll)

private:
    float m_scroll_x;
    float m_scroll_y;

};


}
