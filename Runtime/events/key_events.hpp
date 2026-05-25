#pragma once

#include <core/keycodes.hpp>

#include "event.hpp"

namespace Klein {

NEW_EVENT(KeyPressedEvent)
{
public:
    KeyPressedEvent(enum Key keycode) : m_keycode(keycode) {}

    enum Key get_keycode() const { return m_keycode; }

private:
    enum Key m_keycode;
};

NEW_EVENT(KeyReleasedEvent)
{
public:
    KeyReleasedEvent(enum Key keycode) : m_keycode(keycode) {}

    enum Key get_keycode() const { return m_keycode; }

private:
    enum Key m_keycode;
};


}
