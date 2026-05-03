#include <Klein.hpp>

class Game : public Sandbox
{
    void OnCreate() override {
        std::cout << "Game has been created!!!\n";
    }

    void OnUpdate() override {
        std::cout << "Calling this GAME" << std::endl;
    }
};

REGISTER_SANDBOX(Game)
