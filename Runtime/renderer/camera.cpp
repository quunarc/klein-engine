#include "camera.hpp"
#include <core/math/math.hpp>

namespace Klein
{

Camera Camera::CreateOrthographic(float left, float right, float bottom, float top,
                                  const Vec3& pos, const Vec3& target)
{
    Camera cam;

    cam.m_position  = pos;
    cam.m_forward   = Normalize(target - pos);
    cam.m_right     = Normalize(Cross(cam.m_forward, cam.world_up));
    cam.m_up        = Cross(cam.m_right, cam.m_forward);

    cam.m_view      = View(cam.m_position, target, cam.m_up);
    cam.m_projection = Orthographic(left, right, bottom, top);
    cam.m_view_x_projection = cam.m_projection * cam.m_view;

    return cam;
}

Camera Camera::CreateOrthographic(float left, float right, float bottom, float top)
{
    Camera cam;

    cam.m_view      = View(cam.m_position, cam.m_position + cam.m_forward, cam.m_up);
    cam.m_projection = Orthographic(left, right, bottom, top);
    cam.m_view_x_projection = cam.m_projection * cam.m_view;

    return cam;
}

Camera Camera::CreatePerspective(const Vec3& pos, const Vec3& target, float fov, float aspect, float nearclip, float farclip)
{
    Camera cam;

    cam.m_position  = pos;
    cam.m_forward   = Normalize(target - pos);
    cam.m_right     = Normalize(Cross(cam.m_forward, cam.world_up));
    cam.m_up        = Cross(cam.m_right, cam.m_forward);

    cam.m_view      = View(cam.m_position, target, cam.m_up);
    cam.m_projection = Perspective(fov, aspect, nearclip, farclip);
    cam.m_view_x_projection = cam.m_projection * cam.m_view;

    return cam;
}

Camera Camera::CreatePerspective(float fov, float aspect, float nearclip, float farclip)
{
    Camera cam;

    cam.m_view      = View(cam.m_position, cam.m_position + cam.m_forward, cam.m_up);
    cam.m_projection = Perspective(fov, aspect, nearclip, farclip);
    cam.m_view_x_projection = cam.m_projection * cam.m_view;

    return cam;
}

// alright alright i copy pasted this but i kinda have the idea how this works... ig...
void Camera::recalculate_matrices()
{
    Mat4 transform = Translate(Mat4(1.0f), m_position) * Rotate(Mat4(1.0f), Radians(m_rotation), Vec3(0, 0, 1));

    m_view = Inverse(transform);
    m_view_x_projection = m_projection * m_view;

    m_right   = glm::vec3(transform[0]);
    m_up      = glm::vec3(transform[1]);
    m_forward = -glm::vec3(transform[2]);
}

}
