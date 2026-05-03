#include "engine/engine.hpp"

int main(int argc, char* argv[]) {

    Engine& engine = Engine::Get();

    engine.run();

    return 0;
}
