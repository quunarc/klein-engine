#pragma once

#include <core/keycodes.hpp>

namespace Klein {

class KeyPressedEvent;
class KeyReleasedEvent;
class MouseMovedEvent;

class Input {

public:
    Input();
    virtual ~Input() = default;

    bool is_key_pressed(Key pressed_key)        { return keystate_curr[pressed_key]; }
    bool is_key_pressed_once(Key pressed_key)   { return keystate_curr[pressed_key] && !keystate_prev[pressed_key]; }

    void set_key_pressed(Key pressed_key) { keystate_curr[pressed_key] = true; }
    void set_key_released(Key pressed_key) { keystate_curr[pressed_key] = false; }

    void poll_events();

    static std::string keycode_to_string(int key);

private:
    void on_key_pressed(const KeyPressedEvent&);
    void on_key_released(const KeyReleasedEvent&);
    void on_mouse_moved(const MouseMovedEvent&);
    void poll_sdl();

    std::unordered_map<Key, bool> keystate_curr;
    std::unordered_map<Key, bool> keystate_prev;
};

}
