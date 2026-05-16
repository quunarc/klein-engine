#include "renderer.hpp"
#include "renderer/buffer.hpp"
#include <renderer/opengl/gl_renderer_api.hpp>

namespace Klein
{

std::unique_ptr<RendererAPI> Renderer::s_rapi = nullptr;

void Renderer::init()
{
    s_rapi = std::make_unique<GLRendererAPI>();
    s_rapi->init();
}

void Renderer::begin_scene()
{

}

void Renderer::end_scene()
{

}

void Renderer::submit(const std::shared_ptr<VertexArray>& vtx_array)
{
    vtx_array->bind();
    s_rapi->draw_indexed(vtx_array);
}

}
