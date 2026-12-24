#pragma once

#include <fmt/core.h>
#include <fmt/color.h>

namespace Klein
{

inline void custom_assert_fail(const char* expr, const char* file, int line, std::string message) {
    fmt::print(stderr, fg(fmt::color::red),
               "Assertion failed: ({})\nFile: {}\nLine: {}\nMessage: {}\n",
               expr, file, line, message);
    std::abort();
}

inline void custom_assert_fail_soft(const char* expr, const char* file, int line, std::string message) {
    fmt::print(stderr, fg(fmt::color::orange),
               "Assertion failed: ({})\nFile: {}\nLine: {}\nMessage: {}\n",
               expr, file, line, message);
}

#define K_ASSERT_CORE(condition, format_str, ...)                                                   \
    do {                                                                                            \
        if (!(condition)) {                                                                         \
            Klein::custom_assert_fail(#condition, __FILE__, __LINE__,                                      \
                               fmt::format(format_str, ##__VA_ARGS__));                             \
        }                                                                                           \
    } while (0)

#define K_ASSERT_CORE_SOFT(condition, action, format_str, ...)                                      \
    do {                                                                                            \
        if (!(condition)) {                                                                         \
            custom_assert_fail_soft(#condition, __FILE__, __LINE__,                                 \
                               fmt::format(format_str, ##__VA_ARGS__));                             \
            action;                                                                                 \
        }                                                                                           \
    } while (0)

}
