#pragma once

namespace Klein
{

// CORE
template <typename T>
using Uptr = std::unique_ptr<T>;

template <typename T>
using Ref = std::shared_ptr<T>;

template <typename T, typename... Args>
auto MakeRef(Args&&... args) {
    return std::make_shared<T>(std::forward<Args>(args)...);
}

template <typename T, typename... Args>
auto MakeUptr(Args&&... args) {
    return std::make_unique<T>(std::forward<Args>(args)...);
}

// ----------------- CONCEPTS ---------------------

template <typename T>
concept Numerical = std::integral<T> || std::floating_point<T>;

}
