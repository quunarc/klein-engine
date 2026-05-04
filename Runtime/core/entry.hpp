#include "engine/engine.hpp"

class Sandbox;

std::unique_ptr<Sandbox> CreateSandbox();

int main(int argc, char* argv[]) {

    Engine& engine  = Engine::Get();
    auto    sandbox = CreateSandbox();

    engine.run(std::move(sandbox));

    return 0;
}
