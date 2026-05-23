#pragma once

namespace Klein {

#define EVENT_TYPE(x) \
    virtual EventType get_type() const override { return get_static_type(); }                               \
    static  EventType get_static_type()         { return EventType::x; }                                    \

enum class EventType
{
    None = 0,

    // Window
    WindowResize,
    WindowQuit,
    SDLGeneral,

    // Key
    KeyPress,
    KeyRelease,

    // Mouse
    MouseMove,
    MouseScroll
};

class Event
{
public:
    virtual ~Event() = default;
    virtual EventType get_type() const = 0;     // Incase you forgot, = 0 means it HAS to be implemented
};

}
