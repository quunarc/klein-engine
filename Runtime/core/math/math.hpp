#pragma once
#include "math_types.hpp"
#include <glm/fwd.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Klein::Math {

FORCE_INLINE float Radians(float angle) {
    return glm::radians(angle);
}

// Dot product
template <glm::length_t L, glm::qualifier Q>
FORCE_INLINE float Dot(glm::vec<L, float, Q> const& a, glm::vec<L, float, Q> const& b) {
    return glm::dot(a, b);
}

// Normalize
template <glm::length_t L, glm::qualifier Q>
FORCE_INLINE glm::vec<L, float, Q> Normalize(glm::vec<L, float, Q> const& v) {
    return glm::normalize(v);
}

// Cross Product
template <glm::qualifier Q>
FORCE_INLINE glm::vec<3, float, Q> Cross(glm::vec<3, float, Q> const& x, glm::vec<3, float, Q> const& y) {
    return glm::cross(x, y);
}

template <glm::length_t C, glm::length_t R, glm::qualifier Q>
FORCE_INLINE glm::mat<C, R, float, Q> Inverse(glm::mat<C, R, float, Q> const& x) {
    return glm::inverse(x);
}

// Perspective Matrix
template <typename T>
FORCE_INLINE Mat4 Perspective(T fovy, T aspect, T near, T far) {
    return glm::perspective(glm::radians(fovy), aspect, near, far);
}

template <typename T>
FORCE_INLINE Mat4 Orthographic(T left, T right, T bottom, T up, T znear = -1.0f, T zfar = 1.0f) {
    return glm::ortho(left, right, bottom, up, znear, zfar);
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
FORCE_INLINE Mat4 Translate(const Vec3& v) {
    return glm::translate(Mat4(1.0f), v);
}

// Rotate about the third vector axis
FORCE_INLINE Mat4 Rotate(const Mat4& m, float angleRadians, const Vec3& axis) {
    return glm::rotate(m, angleRadians, axis);
}
FORCE_INLINE Mat4 Rotate(float angleRadians, const Vec3& axis) {
    return glm::rotate(Mat4(1.0f), angleRadians, axis);
}
FORCE_INLINE Mat4 Rotate(float angleRadians) {
    return glm::rotate(Mat4(1.0f), angleRadians, Vec3(0.0f,0.0f,1.0f));
}

FORCE_INLINE Mat4 Scale(const Mat4& m, const Vec3& v) {
    return glm::scale(m, v);
}

inline std::array<Vec2, 4> BuildQuadFromCorners(const Vec2& p1, const Vec2& p2)
{
    std::array<Vec2, 4> texCoords;

    float minX = std::min(p1.x, p2.x);
    float minY = std::min(p1.y, p2.y);
    float maxX = std::max(p1.x, p2.x);
    float maxY = std::max(p1.y, p2.y);

    texCoords[0] = Vec2(minX, minY); // Top-left
    texCoords[1] = Vec2(maxX, minY); // Top-right
    texCoords[2] = Vec2(maxX, maxY); // Bottom-right
    texCoords[3] = Vec2(minX, maxY); // Bottom-left

    return texCoords;
}

inline std::array<Vec2, 4> BuildQuadFromCorners(float x1, float y1, float x2, float y2)
{
    float minX = std::min(x1, x2);
    float minY = std::min(y1, y2);
    float maxX = std::max(x1, x2);
    float maxY = std::max(y1, y2);

    return std::array<Vec2, 4>{
        Vec2{minX, minY},
        Vec2{maxX, minY},
        Vec2{maxX, maxY},
        Vec2{minX, maxY}
    };
}

}
