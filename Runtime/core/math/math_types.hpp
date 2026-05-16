#pragma once

#include <glm/gtc/quaternion.hpp>

namespace Klein::Math
{

// Template majik
template <int C, int R, typename T = float>
    using Matrix = glm::mat<C, R, T, glm::defaultp>;

// Template majik 2
template <int L, typename T = float>
    using Vector = glm::vec<L, T, glm::defaultp>;

using Quaternion = glm::quat;

using Vec4 = Vector<4>;
using Vec3 = Vector<3>;
using Vec2 = Vector<2>;
using Vec1 = Vector<1>;

using Mat4 = Matrix<4,4>;
using Mat3 = Matrix<3,3>;
using Mat2 = Matrix<2,2>;
using Mat1 = Matrix<1,1>;

}
