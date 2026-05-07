#pragma once

#include <events/event.hpp>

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


}
