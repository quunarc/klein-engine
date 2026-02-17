#pragma once
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>
#include <iostream>

// Template definitions to enable printing Vectors and Matrices for debugging purposes
// Separated into its own file for compile time reasons

template <int L, typename T, glm::qualifier Q>
inline std::ostream& operator<<(std::ostream& os, const glm::vec<L, T, Q>& v) {
    return os << glm::to_string(v);
}

template <int C, int R, typename T, glm::qualifier Q>
inline std::ostream& operator<<(std::ostream& os, const glm::mat<C, R, T, Q>& m) {
    return os << glm::to_string(m);
}
