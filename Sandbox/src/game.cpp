#include <Klein.hpp>

void Dispatch(std::function<void()> func) {
    func();
}

void hello() { std::cout << "brooo\n"; }

class Game : public Sandbox
{
    void OnCreate() override {
        std::cout << "Game has been created!!!\n";
    }

    void OnUpdate() override {
        // std::cout << "Calling this GAME" << std::endl;
        Dispatch(hello);
    }
};

REGISTER_SANDBOX(Game)
