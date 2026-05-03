#pragma once

// Platform detection
//
#if defined(_WIN32) || defined(_WIN64)
    #define K_PLATFORM_WINDOWS
#elif defined(__linux__)
    #define K_PLATFORM_LINUX
#endif

// Compiler detection
//
#if defined(__clang__)
#define K_COMPILER_CLANG
#elif defined(__GNUC__)
#define K_COMPILER_GCC
#endif

// expose symbol to public API
#define KAPI __attribute__((visibility("default")))
// hide symbol from public API
#define KHIDE __attribute__((visibility("hidden")))

// force compiler to inline no matter what
#define FORCE_INLINE __attribute__((always_inline)) inline

// ----------------------------------- METHODS ---------------------------------------
//
#define K_DISABLE_COPY(Class)                                                                    \
    Class(const Class&) = delete;                                                               \
    Class& operator=(const Class&) = delete;

#define K_CHECK_NULLPTR(ptr)                                                                    \
    if (ptr == nullptr) return;

#define K_TOSTRING(x) #x
#define TO_STRING(x) static_cast<std::string>(x)
#define K_CONCAT(a,b) a##b

#define K_MIN(a, b) ((a) < (b) ? (a) : (b))
#define K_MAX(a, b) ((a) > (b) ? (a) : (b))
#define K_CLAMP(value, min, max) K_MAX(min, K_MIN(value, max))

// Color Operations
//
#define K_RGBA_256(r, g, b, a) (r) / 255.0f, (g) / 255.0f, (b) / 255.0f, (a) / 255.0f
#define K_RGB_256(r, g, b) (r) / 255.0f, (g) / 255.0f, (b) / 255.0f, 1.0f

#define K_HEX_RGBA(hex) \
    ((float)((hex >> 24) & 0xFF) / 255.0f), \
    ((float)((hex >> 16) & 0xFF) / 255.0f), \
    ((float)((hex >> 8)  & 0xFF) / 255.0f), \
    ((float)((hex)       & 0xFF) / 255.0f)

#define K_HEX_RGB(hex) \
    ((float)((hex >> 16) & 0xFF) / 255.0f), \
    ((float)((hex >> 8)  & 0xFF) / 255.0f), \
    ((float)((hex)       & 0xFF) / 255.0f), \
    1.0f
//
// -----------------------------------------------------------------------------------

#define REGISTER_SANDBOX(x) std::unique_ptr<Sandbox> CreateSandbox() { return std::make_unique<x>(); }
