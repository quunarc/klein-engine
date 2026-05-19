#pragma once

namespace Klein
{

// CORE
template <typename T>
using Uptr = std::unique_ptr<T>;

template <typename T>
using Ref = std::shared_ptr<T>;

}
