#include <Klein.hpp>

void Dispatch(std::function<void()> func) {
    func();
}

// void hello(const WindowResizedEvent& e) { std::cout << "Calling this from GAME\n"; }

GAME_BEGIN(Game)

void on_create() override {
    std::cout << "Game has been created!!!\n";

    // EventBus::Get().add_listener<WindowResizedEvent>(hello);
}

void on_update() override {
    if (Klein::Engine::Get().get_input().is_key_pressed_once(Klein::Key::C)) {
        K_INFO("Just Pressed Key: {}", Klein::Engine::Get().get_input().keycode_to_string((int)Klein::Key::C));
    }
    // Dispatch(hello);
}

GAME_END

REGISTER_GAME(Game)
