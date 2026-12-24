#include "engine/engine.hpp"
#include "core/sandbox.hpp"
#include "platform/logger.hpp"

#if defined(_WIN32)
    #define KLEIN_GAME_BINARY "KleinGame.dll"
#elif defined(__APPLE__)
    #define KLEIN_GAME_BINARY "libKleinGame.dylib"
#else
    #define KLEIN_GAME_BINARY "../Sandbox/libKleinGame.so"
#endif

using CreateSandboxFn = Klein::Sandbox* (*)();

int main(int argc, char* argv[])
{
    Klein::Engine& engine  = Klein::Engine::Get();
    engine.init();

    SDL_SharedObject* handle = SDL_LoadObject(KLEIN_GAME_BINARY);
    if (!handle) {
        K_ERROR("Failed to load game module: {}", SDL_GetError());
        return 1;
    }

    auto create = reinterpret_cast<CreateSandboxFn>(
        SDL_LoadFunction(handle, "KleinCreateSandbox"));
    if (!create) {
        K_ERROR("Missing KleinCreateSandbox: {}", SDL_GetError());
        SDL_UnloadObject(handle);
        return 1;
    }

    Klein::Uptr<Klein::Sandbox> sandbox(create());
    engine.run(std::move(sandbox));

    SDL_UnloadObject(handle);
    return 0;
}
