#pragma once

#include <core/math/math_types.hpp>

namespace Klein
{

class MouseScrollEvent;
class WindowResizedEvent;

class CameraState
{
    friend class Camera;
    CameraState(){}

    static CameraState CreateOrthographicState(float left, float right, float bottom, float top,
                                     const Math::Vec3& pos, const Math::Vec3& target);

    static CameraState CreateOrthographicState(float left, float right, float bottom, float top);

    static CameraState CreatePerspectiveState(const Math::Vec3& pos, const Math::Vec3& target, float fov = 60.0f, float aspect = 1.77f, float nearclip = 0.1f, float farclip = 100.0f);

    static CameraState CreatePerspectiveState(float fov = 60.0f, float aspect = 1.77f, float nearclip = 0.1f, float farclip = 100.0f);

    const Math::Mat4&     get_view() const        { return m_view; }
    const Math::Mat4&     get_projection() const  { return m_projection; }
    const Math::Mat4&     get_view_x_proj() const { return m_view_x_projection; }

    void    set_projection(float left, float right, float bottom, float top);

    void recalculate_matrices();

    // up, right, forward might not be necessary to store and might be removed later
    // they add extra computation cost each frame and probably won't be accessed
    Math::Vec3 m_position = {0.0f, 0.0f, 0.0f};
    Math::Vec3 m_up       = {0.0f, 1.0f, 0.0f};
    Math::Vec3 world_up   = {0.0f, 1.0f, 0.0f};
    Math::Vec3 m_forward  = {0.0f, 0.0f, -1.0f};
    Math::Vec3 m_right    = {1.0f, 0.0f,  0.0f};

    Math::Mat4 m_projection;
    Math::Mat4 m_view;
    Math::Mat4 m_view_x_projection;

    float m_rotation{0.0f};
};

class Camera
{
public:
    Camera();
    static Ref<Camera> CreateOrthographic(float aspect_ratio);
    static Ref<Camera> CreateOrthographic(float aspect_ratio, const Math::Vec3& pos, const Math::Vec3& target);

    // TODO: Perspective has missing implementation. Implement both the methods below.
    static Camera CreatePerspective(float aspect_ratio);
    static Camera CreatePerspective(float aspect_ratio, const Math::Vec3& pos, const Math::Vec3& target);

    const Math::Vec3&   get_position() const    { return m_camera_state.m_position; }
    const float&        get_rotation() const    { return m_camera_state.m_rotation; }

    const Math::Mat4&   get_view_x_proj() const { return m_camera_state.m_view_x_projection; }

    void    set_position(const Math::Vec3& position)    { m_camera_state.m_position = position; m_camera_state.recalculate_matrices(); }
    void    set_rotation(const float& rotation)         { m_camera_state.m_rotation = rotation; m_camera_state.recalculate_matrices(); }
    void    set_zoom(float zoom)                        { m_zoom = zoom; }

    void update(float dt);
    void setup_events();

private:
    void on_mouse_scroll_event(const MouseScrollEvent&);
    void on_window_resized_event(const WindowResizedEvent&);

private:
    CameraState m_camera_state;
    float m_camera_speed{2.0f};
    float m_zoom{1.0f};
    // float m_lerp_target_zoom{1.0f};
    float m_aspect_ratio{1.0f};

};


}
