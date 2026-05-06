#pragma once

#include "event.hpp"

namespace Klein {

class WindowResizedEvent : public Event
{
public:
    WindowResizedEvent(uint w, uint h) : m_width(w), m_height(h) {}

    EVENT_TYPE(WindowResize)

    uint m_width;
    uint m_height;
private:
};

}
