#include "core/assert.hpp"
#include "engine/engine.hpp"
#include "core/sandbox.hpp"
#include "platform/logger.hpp"

#if defined(_WIN32)
    #define KLEIN_GAME_BINARY "KleinGame.dll"
#elif defined(__APPLE__)
    #define KLEIN_GAME_BINARY "libKleinGame.dylib"
#else
    #define KLEIN_GAME_BINARY "./Sandbox/libKleinGame.so"
#endif

using CreateSandboxFn = Klein::Sandbox* (*)();

int main(int argc, char* argv[])
{
    Klein::Engine& engine  = Klein::Engine::Get();
    engine.init();

    SDL_SharedObject* handle;
    if (argc <= 1) handle = SDL_LoadObject(KLEIN_GAME_BINARY);
    else if (argc >= 2) handle = SDL_LoadObject(argv[1]);
    else handle = nullptr;

    if (handle)
    {
        engine.sandbox_present = true;

        auto create = reinterpret_cast<CreateSandboxFn>(
            SDL_LoadFunction(handle, "KleinCreateSandbox"));

        K_ASSERT_CORE(create, "Missing KleinCreateSandbox: {}", SDL_GetError());

        Klein::Uptr<Klein::Sandbox> sandbox(create());
        engine.run(std::move(sandbox));

        SDL_UnloadObject(handle);
    }
    else
    {
        K_WARN("No Sandbox shared library was found. Using default configuration.");
        engine.sandbox_present = false;
        engine.run();
    }

    return 0;
}
