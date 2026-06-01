#pragma once

#include <core/math/math_types.hpp>

namespace Klein
{

class Texture;
class Camera;
class VertexArray;
class Shader;

class Renderer2D
{
public:
    static void set_data();

    static void begin_scene(const Camera&);
    static void draw_quad(const Math::Vec3& pos, const Math::Vec2 size = {0.25f, 0.25f}, const Math::Vec4 color = {K_HEX_RGBA(0xffdd61ff)});
    static void draw_quad(const Math::Vec3& pos, const float angle, const Math::Vec2 size = {0.25f, 0.25f}, const Math::Vec4 color = {K_HEX_RGBA(0xffdd61ff)});
    static void draw_quad(const Math::Vec3& pos, const Math::Vec2 size, const Ref<Texture> texture);
    static void draw_quad(const Math::Vec3& pos, const float angle, const Math::Vec2 size, const Ref<Texture> texture);
    static void shutdown();

private:
    struct RenderState;
    static Uptr<RenderState> m_Rstate;

};


}
