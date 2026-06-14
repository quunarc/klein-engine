#include "renderer2d.hpp"

#include <core/math/math.hpp>
#include <renderer/camera.hpp>
#include <renderer/buffer.hpp>
#include <renderer/shader_loader.hpp>
#include <renderer/renderer.hpp>
#include <renderer/texture.hpp>
#include <platform/logger.hpp>

#include <glad.h>

// TODO:
// 1. (inside draw_quad) Make a draw command and assign the args into it then push it back into m_command_queue
// 2. Make a new execute queue function that iterates over all the commands then sets the individual vertices of quads
// 3. Make a new flush or draw function that glSubData the vertices and draws the batch

namespace Klein
{

// Even though they are globally visible, these are defined here so the renderer is
// not dependent on the engine to provide a conversion macro
#define K_HEX_RGBA(hex) \
    ((float)((hex >> 24) & 0xFF) / 255.0f), \
    ((float)((hex >> 16) & 0xFF) / 255.0f), \
    ((float)((hex >> 8)  & 0xFF) / 255.0f), \
    ((float)((hex)       & 0xFF) / 255.0f)

#define K_HEX_RGB(hex) \
    ((float)((hex >> 16) & 0xFF) / 255.0f), \
    ((float)((hex >> 8)  & 0xFF) / 255.0f), \
    ((float)((hex)       & 0xFF) / 255.0f), \
    1.0f

using namespace Math;

struct Renderer2D::RenderState
{
    const uint32_t      MAX_QUADS = 1000;
    const uint32_t      MAX_VERTICES = MAX_QUADS * 4;
    const uint32_t      MAX_INDICES = MAX_QUADS * 6;

    uint32_t    vertex_curr{0};
    uint32_t    draw_calls{0};

    Ref<VertexArray>    quad_vertex_array;
    Ref<VertexBuffer>   quad_vertex_buffer;
    Ref<Shader>         quad_texture_shader;
    Ref<Texture>        quad_solid_color_texture;
};

// allocate memory for static declaration in header
Uptr<Renderer2D::RenderState> Renderer2D::m_Rstate = nullptr;

void Renderer2D::set_data()
{
    m_Rstate = MakeUptr<RenderState>();
    m_Rstate->quad_vertex_array = VertexArray::Create();

    // std::vector<float> base_quad_vertices = {
    //     // positions (x, y, z)    colors (RGBA)           texture coords (u, v)
    //     -0.5f, -0.5f, 0.0f,       K_HEX_RGBA(0xffdd61ff), 0.0f, 0.0f,  // bottom-left
    //      0.5f, -0.5f, 0.0f,       K_HEX_RGBA(0xffdd61ff), 1.0f, 0.0f,  // bottom-right
    //      0.5f,  0.5f, 0.0f,       K_HEX_RGBA(0xffdd61ff), 1.0f, 1.0f,  // top-right
    //     -0.5f,  0.5f, 0.0f,       K_HEX_RGBA(0xffdd61ff), 0.0f, 1.0f,  // top-left
    // };

    // Vertex buffer later to be filled with individual draw calls.
    m_Rstate->quad_vertex_buffer = VertexBuffer::Create(m_Rstate->MAX_VERTICES * sizeof(QuadVertex)); // 4000 vertices per batch
    VertexBufferLayout quad_layout;
    quad_layout.add_element("position");
    quad_layout.add_element("color", BufferDataType::Vec4);
    quad_layout.add_element("texture", BufferDataType::Vec2);
    m_Rstate->quad_vertex_buffer->set_layout(quad_layout);
    m_Rstate->quad_vertex_array->set_vertex_buffer(m_Rstate->quad_vertex_buffer);

    m_vertices.resize(m_Rstate->MAX_VERTICES);
    // m_command_queue.reserve(m_Rstate->MAX_VERTICES * sizeof(QuadVertex));

    std::vector<uint32_t> quad_indices;
    quad_indices.resize(m_Rstate->MAX_INDICES);

    // Set the indices of the subsequent quads beforehand
    uint32_t offset = 0;
    for (uint32_t i = 0; i < m_Rstate->MAX_INDICES; i += 6)
    {
        quad_indices[i + 0] = offset + 0;
        quad_indices[i + 1] = offset + 1;
        quad_indices[i + 2] = offset + 2;

        quad_indices[i + 3] = offset + 2;
        quad_indices[i + 4] = offset + 3;
        quad_indices[i + 5] = offset + 0;

        offset += 4; // a quad has 4 vertices, in case you think this should be 6!
    }

    Ref<IndexBuffer> quad_ibo = IndexBuffer::Create(quad_indices, quad_indices.size());
    m_Rstate->quad_vertex_array->set_index_buffer(quad_ibo);

    // Create 1x1 texture with a solid default color
    m_Rstate->quad_solid_color_texture = Texture::Create(1,1);
    m_Rstate->quad_texture_shader = Shader::Create("assets/shaders/quad_texture.glsl");
    m_Rstate->quad_texture_shader->use();
    m_Rstate->quad_texture_shader->set("u_Texture", 0);
}

uint32_t Renderer2D::get_draw_calls() { return m_Rstate->draw_calls; }

void Renderer2D::begin_scene(const Camera& camera)
{
    m_Rstate->quad_texture_shader->use();
    m_Rstate->quad_texture_shader->set("u_view_x_projection", camera.get_view_x_proj());
}

// Quad with color | base quad
void Renderer2D::draw_quad(const Math::Vec3& position, const Math::Vec2& size, const Math::Vec4& color)
{
    QuadDrawCommand cmd;

    Mat4 transform = Translate(glm::mat4(1.0f), position) * Scale(glm::mat4(1.0f), { size.x, size.y, 1.0f });

    cmd.transform = transform;
    cmd.color = color;
    cmd.tex_id = 0;
    cmd.depth = position.z;

    m_command_queue.push_back(cmd);
}

// Quad with rotation and color
void Renderer2D::draw_quad(const Math::Vec3& position, const float angle, const Math::Vec2& size, const Math::Vec4& color)
{
    QuadDrawCommand cmd;

    Mat4 transform = Translate(position);
    transform = Rotate(transform, angle, { 0.0f, 0.0f, 1.0f });
    transform = Scale(transform, { size.x, size.y, 1.0f });

    cmd.transform = transform;
    cmd.color = color;
    cmd.tex_id = 0;
    cmd.depth = position.z;

    m_command_queue.push_back(cmd);
}

// Quad with texture
void Renderer2D::draw_quad(const Math::Vec3& position, const Math::Vec2& size, const Ref<Texture> texture)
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
void Renderer2D::draw_quad(const Math::Vec3& position, const float angle, const Math::Vec2& size, const Ref<Texture> texture)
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

void Renderer2D::flush_batch()
{
    if (m_Rstate->vertex_curr == 0) return;

    m_Rstate->quad_texture_shader->use();
    m_Rstate->quad_vertex_array->bind();

    m_Rstate->quad_vertex_buffer->bind();

    // glBufferSubData(
    //     GL_ARRAY_BUFFER,
    //     0,
    //     (m_Rstate->vertex_curr) * sizeof(QuadVertex), // Exact byte size!
    //     m_vertices.data()                       // .data() gives the raw C-array pointer
    // );

    m_Rstate->quad_vertex_buffer->update(0, m_vertices);

    Renderer::api().draw_elements(m_Rstate->quad_vertex_array);

    ++m_Rstate->draw_calls;
    int indices_count = ((m_Rstate->vertex_curr + 1) / 4) * 6;
    glDrawElements(GL_TRIANGLES, indices_count, GL_UNSIGNED_INT, nullptr);
}

void Renderer2D::draw_command_queue()
{
    m_Rstate->vertex_curr = 0;
    m_Rstate->draw_calls = 0;

    for (const auto& cmd : m_command_queue)
    {
        if (m_Rstate->vertex_curr >= m_Rstate->MAX_VERTICES) flush_batch();

        for (int i{0}; i < 4; i++)
        {
            // K_INFO("Vertex count: {}", m_Rstate->vertex_curr);
            Vec3 world_position = Vec3(cmd.transform * base_quad_positions[i]);

            m_vertices[m_Rstate->vertex_curr].position = world_position;
            m_vertices[m_Rstate->vertex_curr].color = cmd.color;
            m_vertices[m_Rstate->vertex_curr].texture_coords = base_quad_tex_pos[i];

            m_Rstate->vertex_curr++;
        }
    }

    if (m_Rstate->vertex_curr > 0) flush_batch();

    m_command_queue.clear();
}

void Renderer2D::end_scene()
{
    // sorting using depth so quads with more depth are drawn first
    std::sort(m_command_queue.begin(), m_command_queue.end(),
            [](const QuadDrawCommand& a, const QuadDrawCommand& b)
            { return a.depth < b.depth; }
    );

    draw_command_queue();
}

void Renderer2D::shutdown() {
    m_Rstate.reset();
}

}
