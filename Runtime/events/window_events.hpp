#pragma once

#include "event.hpp"

namespace Klein {

class WindowResizedEvent : public Event
{
public:
    WindowResizedEvent(uint32_t w, uint32_t h) : m_width(w), m_height(h) {}

    EVENT_TYPE(WindowResize)

    uint32_t m_width;
    uint32_t m_height;
private:
};

class WindowQuitEvent : public Event
{
public:
    WindowQuitEvent() {}

    EVENT_TYPE(WindowQuit)

private:

};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class SDLGeneralEvent : public Event
{
public:
    SDLGeneralEvent(SDL_Event& e) : m_event(e) {}

    EVENT_TYPE(SDLGeneral)

    SDL_Event m_event;
};

}
