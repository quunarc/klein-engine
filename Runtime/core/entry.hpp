#include "engine/engine.hpp"

namespace Klein {

class Sandbox;
extern std::unique_ptr<Sandbox> CreateSandbox();

}

int main(int argc, char* argv[]) {

    Klein::Engine& engine  = Klein::Engine::Get();
    engine.init();

    auto    sandbox = Klein::CreateSandbox();
    engine.run(std::move(sandbox));

    return 0;
}

