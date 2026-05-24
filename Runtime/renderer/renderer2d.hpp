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
    static void draw_quad(const Math::Vec3& pos, const Math::Vec2 size, const Math::Vec4 color);
    static void draw_quad(const Math::Vec3& pos, const Math::Vec2 size, const Ref<Texture> texture);
    static void draw_quad(const Math::Vec3& pos);
    static void shutdown();

private:
    struct RenderState;
    static Uptr<RenderState> m_Rstate;

};


}
