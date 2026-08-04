#pragma once

#include <core/math/math_types.hpp>

namespace Klein
{

class Texture;
class TextureRegion;
class Camera;
class VertexArray;
class Shader;

class Renderer2D
{
public:
    static void set_data();

    static uint32_t get_draw_calls();

    static void begin_scene(const Camera&);
    static void draw_quad(const Math::Vec3& pos, const Math::Vec2& size = {0.25f, 0.25f}, const Math::Vec4& color = {K_HEX_RGBA(0xffdd61ff)});
    static void draw_quad(const Math::Vec3& pos, const float angle, const Math::Vec2& size = {0.25f, 0.25f}, const Math::Vec4& color = {K_HEX_RGBA(0xffdd61ff)});
    static void draw_quad(const Math::Vec3& pos, const Math::Vec2& size, const TextureRegion& texture_region);
    static void draw_quad(const Math::Vec3& pos, const float angle, const Math::Vec2& size, const TextureRegion& texture);
    static void end_scene();
    static void shutdown();

private:
    static void create_vtx_buffers();
    static void create_index_buffers();
    static void generate_default_texture();
    static void create_shader();

    static void draw_command_queue();
    static void flush_batch();

public:
    struct QuadDrawCommand
    {
        Klein::Math::Mat4                   transform;
        Klein::Math::Vec4                   color;
        std::array<Klein::Math::Vec2, 4>    tex_coords;
        uint32_t                            tex_id;
        uint16_t                            depth;
    };

    struct QuadVertex
    {
        Klein::Math::Vec3 position;
        Klein::Math::Vec4 color;
        Klein::Math::Vec2 texture_coords;
        int               tex_slot_index;
    };

private:
    struct RenderState;
    static Uptr<RenderState> m_Rstate;
    inline static std::vector<QuadVertex> m_vertices;
    inline static std::vector<QuadDrawCommand> m_command_queue;

    inline static const std::array<Math::Vec4, 4> base_quad_positions = {{
        { -0.5f, -0.5f, 0.0f, 1.0f },
        {  0.5f, -0.5f, 0.0f, 1.0f },
        {  0.5f,  0.5f, 0.0f, 1.0f },
        { -0.5f,  0.5f, 0.0f, 1.0f }
    }};

    inline static const std::array<Math::Vec2, 4> base_quad_tex_pos = {{
        { 0.0f, 0.0f },
        { 1.0f, 0.0f },
        { 1.0f, 1.0f },
        { 0.0f, 1.0f }
    }};

};


}
