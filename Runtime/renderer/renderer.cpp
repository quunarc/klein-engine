#include "renderer.hpp"
#include "renderer/buffer.hpp"
#include <renderer/opengl/gl_renderer_api.hpp>
#include <renderer/shader_loader.hpp>
#include "camera.hpp"

namespace Klein
{

std::unique_ptr<RendererAPI> Renderer::s_rapi = nullptr;
Math::Mat4 Renderer::camera_view_proj = Math::Mat4(1.0f);

void Renderer::init()
{
    s_rapi = std::make_unique<GLRendererAPI>();
    s_rapi->init();
}

void Renderer::begin_scene(Camera& camera)
{
    camera_view_proj = camera.get_view_x_proj();
}

void Renderer::end_scene()
{
    // does nothing
}

void Renderer::submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>& vtx_array)
{
    vtx_array->bind();
    shader->use();
    shader->set("view_proj", camera_view_proj);
    s_rapi->draw_indexed(vtx_array);
}

}
