#include "camera.hpp"

#include <engine/engine.hpp>
#include <events/event_bus.hpp>
#include <events/mouse_events.hpp>
#include <events/window_events.hpp>
#include <core/math/math.hpp>
#include <core/input.hpp>
#include <platform/logger.hpp>

namespace Klein
{

using namespace Math;

// CAMERA STATE
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

CameraState CameraState::CreateOrthographicState(float left, float right, float bottom, float top,
                                  const Vec3& pos, const Vec3& target)
{
    CameraState cam;

    cam.m_position  = pos;
    cam.m_forward   = Normalize(target - pos);
    cam.m_right     = Normalize(Cross(cam.m_forward, cam.world_up));
    cam.m_up        = Cross(cam.m_right, cam.m_forward);

    cam.m_view      = View(cam.m_position, target, cam.m_up);
    cam.m_projection = Orthographic(left, right, bottom, top);
    cam.m_view_x_projection = cam.m_projection * cam.m_view;

    return cam;
}

CameraState CameraState::CreateOrthographicState(float left, float right, float bottom, float top)
{
    CameraState cam;

    cam.m_view      = View(cam.m_position, cam.m_position + cam.m_forward, cam.m_up);
    cam.m_projection = Orthographic(left, right, bottom, top);
    cam.m_view_x_projection = cam.m_projection * cam.m_view;

    return cam;
}

CameraState CameraState::CreatePerspectiveState(const Vec3& pos, const Vec3& target, float fov, float aspect, float nearclip, float farclip)
{
    CameraState cam;

    cam.m_position  = pos;
    cam.m_forward   = Normalize(target - pos);
    cam.m_right     = Normalize(Cross(cam.m_forward, cam.world_up));
    cam.m_up        = Cross(cam.m_right, cam.m_forward);

    cam.m_view      = View(cam.m_position, target, cam.m_up);
    cam.m_projection = Perspective(fov, aspect, nearclip, farclip);
    cam.m_view_x_projection = cam.m_projection * cam.m_view;

    return cam;
}

CameraState CameraState::CreatePerspectiveState(float fov, float aspect, float nearclip, float farclip)
{
    CameraState cam;

    cam.m_view      = View(cam.m_position, cam.m_position + cam.m_forward, cam.m_up);
    cam.m_projection = Perspective(fov, aspect, nearclip, farclip);
    cam.m_view_x_projection = cam.m_projection * cam.m_view;

    return cam;
}

void CameraState::set_projection(float left, float right, float bottom, float top)
{
    m_projection = Orthographic(left, right, bottom, top);
    m_view_x_projection = m_projection * m_view;
}

// alright alright i copy pasted this but i kinda have the idea how this works... ig...
void CameraState::recalculate_matrices()
{
    Mat4 transform = Translate(Mat4(1.0f), m_position) * Rotate(Mat4(1.0f), Radians(m_rotation), Vec3(0, 0, 1));

    m_view = Inverse(transform);
    m_view_x_projection = m_projection * m_view;

    m_right   = glm::vec3(transform[0]);
    m_up      = glm::vec3(transform[1]);
    m_forward = -glm::vec3(transform[2]);
}

// CAMERA
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

Camera::Camera(){}

Ref<Camera> Camera::CreateOrthographic(float aspect_ratio)
{
    auto cam = MakeRef<Camera>();

    cam->m_aspect_ratio = aspect_ratio;
    cam->m_camera_state = CameraState::CreateOrthographicState(-aspect_ratio * cam->m_zoom, aspect_ratio * cam->m_zoom, -cam->m_zoom, cam->m_zoom);

    EventBus::Get().add_listener<MouseScrollEvent>( std::bind(&Camera::on_mouse_scroll_event, cam.get(), std::placeholders::_1));
    EventBus::Get().add_listener<WindowResizedEvent>(std::bind(&Camera::on_window_resized_event, cam.get(), std::placeholders::_1));

    return cam;
}

Ref<Camera> Camera::CreateOrthographic(float aspect_ratio, const Vec3& pos, const Vec3& target)
{
    auto cam = MakeRef<Camera>();
    float zoom = cam->m_zoom;
    cam->m_aspect_ratio = aspect_ratio;
    cam->m_camera_state = CameraState::CreateOrthographicState(-aspect_ratio * zoom, aspect_ratio * zoom, -zoom, zoom, pos, target);

    return cam;
}

void Camera::update(float dt)
{
    Input& input = Engine::Get().get_input();

    if (input.is_key_pressed(Key::A)) {
        m_camera_state.m_position.x -= dt * m_camera_speed;
    }

    if (input.is_key_pressed(Key::D)) {
        m_camera_state.m_position.x += dt * m_camera_speed;
    }

    if (input.is_key_pressed(Key::S)) {
        m_camera_state.m_position.y -= dt * m_camera_speed;
    }

    if (input.is_key_pressed(Key::W)) {
        m_camera_state.m_position.y += dt * m_camera_speed;
    }

    set_position(m_camera_state.m_position);

}

void Camera::on_mouse_scroll_event(const MouseScrollEvent& e)
{
    m_zoom -= e.get_scroll_y() * 0.25f;
    m_zoom = std::max(m_zoom, 0.25f);
    m_camera_speed = m_zoom;
    m_camera_state.set_projection(-m_aspect_ratio * m_zoom, m_aspect_ratio * m_zoom, -m_zoom, m_zoom);
}

void Camera::on_window_resized_event(const WindowResizedEvent& e)
{
    m_aspect_ratio = (float)e.m_width / (float)e.m_height;
    m_camera_state.set_projection(-m_aspect_ratio * m_zoom, m_aspect_ratio * m_zoom, -m_zoom, m_zoom);
}

}
