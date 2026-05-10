#include "engine/engine.hpp"

namespace Klein {

class Sandbox;
std::unique_ptr<Sandbox> CreateSandbox();

}

int main(int argc, char* argv[]) {

    Klein::Engine& engine  = Klein::Engine::Get();
    auto    sandbox = Klein::CreateSandbox();

    engine.init();
    engine.run(std::move(sandbox));

    return 0;
}

