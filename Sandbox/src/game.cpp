#include <Klein.hpp>

void Dispatch(std::function<void()> func) {
    func();
}

// void hello(const WindowResizedEvent& e) { std::cout << "Calling this from GAME\n"; }

GAME_BEGIN(Game)

void OnCreate() override {
    std::cout << "Game has been created!!!\n";

    // EventBus::Get().add_listener<WindowResizedEvent>(hello);
}

void OnUpdate() override {
    // Dispatch(hello);
}

GAME_END

REGISTER_GAME(Game)
