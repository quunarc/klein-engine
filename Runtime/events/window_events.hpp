#pragma once

#include "event.hpp"

namespace Klein {

NEW_EVENT(WindowResizedEvent)
{
public:
    WindowResizedEvent(uint32_t w, uint32_t h) : m_width(w), m_height(h) {}

    uint32_t m_width;
    uint32_t m_height;
private:
};

NEW_EVENT(WindowQuitEvent)
{
public:
    WindowQuitEvent() {}

private:

};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

NEW_EVENT(SDLGeneralEvent)
{
public:
    SDLGeneralEvent(SDL_Event& e) : m_event(e) {}

    SDL_Event m_event;
};

}
