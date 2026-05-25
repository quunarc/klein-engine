#include <engine/engine.hpp>
#include <events/key_events.hpp>
#include <events/event_bus.hpp>
#include <events/window_events.hpp>
#include <events/mouse_events.hpp>
#include <platform/logger.hpp>

#include "input.hpp"
#include "keycodes.hpp"

namespace Klein {

Input::Input()
{
    // EventBus::Get().add_listener<KeyPressedEvent>(BIND_FN(Input::on_key_pressed));
    // EventBus::Get().add_listener<KeyPressedEvent>([](const KeyPressedEvent& e) { K_INFO("Pressing key {}", keycode_to_string((int)e.get_keycode())); });
    // EventBus::Get().add_listener<KeyReleasedEvent>(BIND_FN(Input::on_key_released));
    EventBus::Get().add_listener<MouseMovedEvent>(BIND_FN(Input::on_mouse_moved));
}

void Input::poll_events()
{
    EventBus& event_bus = Engine::Get().get_event_bus();
    keystate_prev = keystate_curr;

    poll_sdl();

    // handle keys
    if (is_key_pressed(Key::ESCAPE)) event_bus.emit(WindowQuitEvent{});
}

void Input::poll_sdl()
{
    SDL_Event e;
    EventBus& event_bus = Engine::Get().get_event_bus();

    SDL_Gamepad* gamepad;

    while (SDL_PollEvent(&e)) {
        event_bus.emit(SDLGeneralEvent{e});

        if (e.type == SDL_EVENT_KEY_DOWN) {
            keystate_curr[static_cast<Key>(e.key.scancode)] = true;
            event_bus.emit(KeyPressedEvent{static_cast<Key>(e.key.scancode)});
        }
        if (e.type == SDL_EVENT_KEY_UP) {
            keystate_curr[static_cast<Key>(e.key.scancode)] = false;
            event_bus.emit(KeyReleasedEvent{static_cast<Key>(e.key.scancode)});
        }
        if (e.type == SDL_EVENT_MOUSE_MOTION) {
            event_bus.emit(MouseMovedEvent{e.motion.x, e.motion.y});
        }
        if (e.type == SDL_EVENT_MOUSE_WHEEL) {
            event_bus.emit(MouseScrollEvent{e.wheel.x, e.wheel.y});
        }
        if (e.type == SDL_EVENT_GAMEPAD_ADDED) {
            gamepad = SDL_OpenGamepad(e.gdevice.which);
            K_INFO("Gamepad detected!");
        }
        if (e.type == SDL_EVENT_QUIT) {
            event_bus.emit_queue<WindowQuitEvent>();
        }
        if (e.type == SDL_EVENT_WINDOW_RESIZED) {
            event_bus.emit(WindowResizedEvent{(uint32_t)e.window.data1, (uint32_t)e.window.data2});
        }
    }
}

void Input::on_mouse_moved(const MouseMovedEvent&) {
    // do nothing
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

std::string Input::keycode_to_string(int keycode)
{
    switch (static_cast<Key>(keycode)) {
        case Key::A:    return "A";
        case Key::B:    return "B";
        case Key::C:    return "C";
        case Key::D:    return "D";
        case Key::E:    return "E";
        case Key::F:    return "F";
        case Key::G:    return "G";
        case Key::H:    return "H";
        case Key::I:    return "I";
        case Key::J:    return "J";
        case Key::K:    return "K";
        case Key::L:    return "L";
        case Key::M:    return "M";
        case Key::N:    return "N";
        case Key::O:    return "O";
        case Key::P:    return "P";
        case Key::Q:    return "Q";
        case Key::R:    return "R";
        case Key::S:    return "S";
        case Key::T:    return "T";
        case Key::U:    return "U";
        case Key::V:    return "V";
        case Key::W:    return "W";
        case Key::X:    return "X";
        case Key::Y:    return "Y";
        case Key::Z:    return "Z";

        case Key::NUM_1:    return "1";
        case Key::NUM_2:    return "2";
        case Key::NUM_3:    return "3";
        case Key::NUM_4:    return "4";
        case Key::NUM_5:    return "5";
        case Key::NUM_6:    return "6";
        case Key::NUM_7:    return "7";
        case Key::NUM_8:    return "8";
        case Key::NUM_9:    return "9";
        case Key::NUM_0:    return "0";

        case Key::RETURN   :    return "RETURN   ";
        case Key::ESCAPE   :    return "ESCAPE   ";
        case Key::BACKSPACE:    return "BACKSPACE";
        case Key::TAB      :    return "TAB      ";
        case Key::SPACE    :    return "SPACE    ";

        case Key::MINUS       :    return "MINUS       ";
        case Key::EQUALS      :    return "EQUALS      ";
        case Key::LEFTBRACKET :    return "LEFTBRACKET ";
        case Key::RIGHTBRACKET:    return "RIGHTBRACKET";
        case Key::BACKSLASH   :    return "BACKSLASH   ";
        case Key::NONUSHASH   :    return "NONUSHASH   ";
        case Key::SEMICOLON   :    return "SEMICOLON   ";
        case Key::APOSTROPHE  :    return "APOSTROPHE  ";
        case Key::GRAVE       :    return "GRAVE       ";
        case Key::COMMA       :    return "COMMA ";
        case Key::PERIOD      :    return "PERIOD";
        case Key::SLASH       :    return "SLASH ";

        case Key::LCTRL :    return "LCTRL";
        case Key::LSHIFT:    return "LSHIFT";
        case Key::LALT  :    return "LALT";
        case Key::RCTRL :    return "RCTRL";
        case Key::RSHIFT:    return "RSHIFT";
        case Key::RALT  :    return "RALT";

        default:        return "Unkown key";
    }
}

}
