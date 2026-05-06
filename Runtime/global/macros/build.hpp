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

