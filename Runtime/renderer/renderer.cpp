#include "renderer.hpp"
#include <renderer/opengl/gl_renderer_api.hpp>

namespace Klein
{

std::unique_ptr<RendererAPI> Renderer::s_rapi = nullptr;

void Renderer::init()
{
    s_rapi = std::make_unique<GLRendererAPI>();
    s_rapi->init();
}

}
