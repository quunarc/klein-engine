#pragma once

#include <core/math/math_types.hpp>

namespace Klein
{

using namespace Math;

class Camera
{
public:
    static Camera CreateOrthographic(float left, float right, float bottom, float top,
                                     const Vec3& pos, const Vec3& target);

    static Camera CreateOrthographic(float left, float right, float bottom, float top);

    static Camera CreatePerspective(const Vec3& pos, const Vec3& target, float fov = 60.0f, float aspect = 1.77f, float nearclip = 0.1f, float farclip = 100.0f);

    static Camera CreatePerspective(float fov = 60.0f, float aspect = 1.77f, float nearclip = 0.1f, float farclip = 100.0f);

    const Mat4&     get_view() const        { return m_view; }
    const Mat4&     get_projection() const  { return m_projection; }
    const Mat4&     get_view_x_proj() const { return m_view_x_projection; }

    const Vec3&     get_position() const    { return m_position; }
    const float&    get_rotation() const    { return m_rotation; }

    void    set_position(const Vec3& position)      { m_position = position; recalculate_matrices(); }
    void    set_rotation(const float& rotation)     { m_rotation = rotation; recalculate_matrices(); }

private:
    void recalculate_matrices();

private:
    // up, right, forward might not be necessary to store and might be removed later
    // they add extra computation cost each frame and probably won't be accessed
    Vec3 m_position = {0.0f, 0.0f, 0.0f};
    Vec3 m_up       = {0.0f, 1.0f, 0.0f};
    Vec3 world_up   = {0.0f, 1.0f, 0.0f};
    Vec3 m_forward  = {0.0f, 0.0f, -1.0f};
    Vec3 m_right    = {1.0f, 0.0f,  0.0f};

    Mat4 m_projection;
    Mat4 m_view;
    Mat4 m_view_x_projection;

    float m_rotation{0.0f};
};


}
