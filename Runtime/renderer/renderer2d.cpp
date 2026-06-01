#include "renderer2d.hpp"

#include <core/math/math.hpp>
#include <renderer/camera.hpp>
#include <renderer/buffer.hpp>
#include <renderer/shader_loader.hpp>
#include <renderer/renderer.hpp>
#include <renderer/texture.hpp>
#include <platform/logger.hpp>

namespace Klein
{

using namespace Math;

struct Renderer2D::RenderState
{
    Ref<VertexArray>    quad_vertex_array;
    Ref<Shader>         quad_texture_shader;
    Ref<Texture>        quad_solid_color_texture;
};

Uptr<Renderer2D::RenderState> Renderer2D::m_Rstate = nullptr;

void Renderer2D::set_data()
{
    m_Rstate = MakeUptr<RenderState>();
    m_Rstate->quad_vertex_array = VertexArray::Create();

    std::vector<float> quad_vertices = {
        // positions (x, y, z)    colors (RGBA)           texture coords (u, v)
        -0.5f, -0.5f, 0.0f,       K_HEX_RGBA(0xffdd61ff), 0.0f, 0.0f,  // bottom-left
         0.5f, -0.5f, 0.0f,       K_HEX_RGBA(0xffdd61ff), 1.0f, 0.0f,  // bottom-right
         0.5f,  0.5f, 0.0f,       K_HEX_RGBA(0xffdd61ff), 1.0f, 1.0f,  // top-right
        -0.5f,  0.5f, 0.0f,       K_HEX_RGBA(0xffdd61ff), 0.0f, 1.0f,  // top-left
    };

    Ref<VertexBuffer> quad_data = VertexBuffer::Create(quad_vertices);
    VertexBufferLayout quad_layout;
    quad_layout.add_element("position");
    quad_layout.add_element("color", BufferDataType::Vec4);
    quad_layout.add_element("texture", BufferDataType::Vec2);
    quad_data->set_layout(quad_layout);
    m_Rstate->quad_vertex_array->set_vertex_buffer(quad_data);

    std::vector<uint32_t> quad_indices = { 1, 0, 2, 2, 3, 0 };
    Ref<IndexBuffer> quad_ibo = IndexBuffer::Create(quad_indices, sizeof(quad_indices) / sizeof(uint32_t));
    m_Rstate->quad_vertex_array->set_index_buffer(quad_ibo);

    m_Rstate->quad_solid_color_texture = Texture::Create(1,1);

    m_Rstate->quad_texture_shader = Shader::Create("assets/shaders/quad_texture.glsl");
    m_Rstate->quad_texture_shader->use();
    m_Rstate->quad_texture_shader->set("u_Texture", 0);
}

void Renderer2D::begin_scene(const Camera& camera)
{
    m_Rstate->quad_texture_shader->use();
    m_Rstate->quad_texture_shader->set("u_view_x_projection", camera.get_view_x_proj());
}

void Renderer2D::draw_quad(const Math::Vec3& position, const Math::Vec2 size, [[maybe_unused]] const Math::Vec4 color)
{
    m_Rstate->quad_texture_shader->use();
    m_Rstate->quad_solid_color_texture->bind();

    Mat4 transform = Translate(glm::mat4(1.0f), position) * Scale(glm::mat4(1.0f), { size.x, size.y, 1.0f });
    m_Rstate->quad_texture_shader->set("u_transform", transform);
    m_Rstate->quad_texture_shader->set("u_Color", color);

    m_Rstate->quad_vertex_array->bind();
    Renderer::api().draw_elements(m_Rstate->quad_vertex_array);
}

// Quad with rotation
void Renderer2D::draw_quad(const Math::Vec3& position, const float angle, const Math::Vec2 size, const Math::Vec4 color)
{
    m_Rstate->quad_texture_shader->use();
    m_Rstate->quad_solid_color_texture->bind();

    Mat4 transform = Translate(position);
    transform = Rotate(transform, angle, { 0.0f, 0.0f, 1.0f });
    transform = Scale(transform, { size.x, size.y, 1.0f });

    m_Rstate->quad_texture_shader->set("u_transform", transform);
    m_Rstate->quad_texture_shader->set("u_Color", color);

    m_Rstate->quad_vertex_array->bind();
    Renderer::api().draw_elements(m_Rstate->quad_vertex_array);
}

void Renderer2D::draw_quad(const Math::Vec3& position, const Math::Vec2 size, const Ref<Texture> texture)
{
    m_Rstate->quad_texture_shader->use();
    m_Rstate->quad_texture_shader->set("u_Color", Vec4(1.0f));

    Mat4 transform = Translate(glm::mat4(1.0f), position) * Scale(glm::mat4(1.0f), { size.x, size.y, 1.0f });
    m_Rstate->quad_texture_shader->set("u_transform", transform);

    m_Rstate->quad_vertex_array->bind();
    texture->bind();

    Renderer::api().draw_elements(m_Rstate->quad_vertex_array);
}

// Quad with rotation and texture
void Renderer2D::draw_quad(const Math::Vec3& position, const float angle, const Math::Vec2 size, const Ref<Texture> texture)
{
    m_Rstate->quad_texture_shader->use();
    m_Rstate->quad_texture_shader->set("u_Color", Vec4(1.0f));

    Mat4 transform = Translate(position);
    transform = Rotate(transform, angle, { 0.0f, 0.0f, 1.0f });
    transform = Scale(transform, { size.x, size.y, 1.0f });

    m_Rstate->quad_texture_shader->set("u_transform", transform);

    m_Rstate->quad_vertex_array->bind();
    texture->bind();

    Renderer::api().draw_elements(m_Rstate->quad_vertex_array);
}

void Renderer2D::shutdown() {
    m_Rstate.reset();
}

}
