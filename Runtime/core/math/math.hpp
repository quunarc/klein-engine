#pragma once
#include <glm/fwd.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Klein::Math {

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

// Perspective Matrix
template <typename T>
FORCE_INLINE Mat4 Perspective(T fovy, T aspect, T near, T far) {
    return glm::perspective(fovy, aspect, near, far);
}

// Linearly interpolate between two vectors
template <typename T, glm::qualifier Q>
FORCE_INLINE glm::vec<3, T, Q> Lerp(glm::vec<3, T, Q> const& start, glm::vec<3, T, Q> const& end, T alpha) {
    return glm::mix(start, end, alpha);
}

// Distance between two points in space
template <glm::length_t L, typename T, glm::qualifier Q>
FORCE_INLINE T Distance(glm::vec<L, T, Q> const& p1, glm::vec<L, T, Q> const& p2) {
    return glm::distance(p1, p2);
}

// Reflect the first vector about the second vector
template <glm::length_t L, typename T, glm::qualifier Q>
FORCE_INLINE glm::vec<L, T, Q> Reflect(glm::vec<L, T, Q> const& I, glm::vec<L, T, Q> const& N) {
    return glm::reflect(I, N);
}

// View Matrix
FORCE_INLINE Mat4 View(Vec3 cameraPos, Vec3 cameraFront, Vec3 cameraUp) {
    return glm::lookAt(cameraPos, cameraFront, cameraUp);
}

FORCE_INLINE Mat4 Translate(const Mat4& m, const Vec3& v) {
    return glm::translate(m, v);
}

// Rotate about the third vector axis
FORCE_INLINE Mat4 Rotate(const Mat4& m, float angleRadians, const Vec3& axis) {
    return glm::rotate(m, angleRadians, axis);
}

FORCE_INLINE Mat4 Scale(const Mat4& m, const Vec3& v) {
    return glm::scale(m, v);
}

}
