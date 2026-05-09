#pragma once

#include <core/keycodes.hpp>

#include "event.hpp"

namespace Klein {

class KeyPressedEvent : public Event
{
public:
    KeyPressedEvent(enum Key keycode) : m_keycode(keycode) {}

    enum Key get_keycode() const { return m_keycode; }

    EVENT_TYPE(KeyPress)

private:
    enum Key m_keycode;
};

class KeyReleasedEvent : public Event
{
public:
    KeyReleasedEvent(enum Key keycode) : m_keycode(keycode) {}

    enum Key get_keycode() const { return m_keycode; }

    EVENT_TYPE(KeyRelease)

private:
    enum Key m_keycode;
};


}
