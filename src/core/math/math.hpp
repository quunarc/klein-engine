#pragma once
#include "global/macros.hpp"
#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/matrix_transform.hpp>

// stealing glm's credit by wrapping it in my own namespace ;)
// ---- AryaBhattaMath ----
namespace ABMath {


// Template majik
template <int C, int R, typename T = float>
using Matrix = glm::mat<C, R, T, glm::defaultp>;

// Template majik 2
template <int L, typename T = float>
using Vector = glm::vec<L, T, glm::defaultp>;

using Vec4 = Vector<4>;
using Vec3 = Vector<3>;
using Vec2 = Vector<2>;
using Vec1 = Vector<1>;

using Mat4 = Matrix<4,4>;
using Mat3 = Matrix<3,3>;
using Mat2 = Matrix<2,2>;
using Mat1 = Matrix<1,1>;

// Dot product
template <glm::length_t L, typename T, glm::qualifier Q>
FORCE_INLINE T Dot(glm::vec<L, T, Q> const& a, glm::vec<L, T, Q> const& b) {
    return glm::dot(a, b);
}

// Normalize
template <glm::length_t L, typename T, glm::qualifier Q>
FORCE_INLINE glm::vec<L, T, Q> Normalize(glm::vec<L, T, Q> const& v) {
    return glm::normalize(v);
}

// Cross Product
template <typename T, glm::qualifier Q>
FORCE_INLINE glm::vec<3, T, Q> Cross(glm::vec<3, T, Q> const& x, glm::vec<3, T, Q> const& y) {
    return glm::cross(x, y);
}

FORCE_INLINE Mat4 Translate(const Mat4& m, const Vec3& v) {
    return glm::translate(m, v);
}

FORCE_INLINE Mat4 Rotate(const Mat4& m, float angleRadians, const Vec3& axis) {
    return glm::rotate(m, angleRadians, axis);
}

FORCE_INLINE Mat4 Scale(const Mat4& m, const Vec3& v) {
    return glm::scale(m, v);
}


}
