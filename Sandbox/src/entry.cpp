#include <Klein.hpp>
#include <core/entry.hpp>

#if defined(_WIN32)
    #if defined(KLEIN_GAME_BUILD)
        #define KLEIN_GAME_API __declspec(dllexport)
    #else
        #define KLEIN_GAME_API __declspec(dllimport)
    #endif
#else
    #define KLEIN_GAME_API __attribute__((visibility("default")))
#endif

extern "C" KLEIN_GAME_API Klein::Sandbox* KleinCreateSandbox()
{
    Klein::Uptr<Klein::Sandbox> sb = Klein::CreateSandbox();
    return sb.release();
}
