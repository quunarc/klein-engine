#pragma once

using uint = uint32_t;
using uint64 = uint64_t;

// CORE
namespace Klein
{

template <typename T>
using Uptr = std::unique_ptr<T>;

template <typename T>
using Ref = std::shared_ptr<T>;

}
