#include <glad.h>

#include "gl_renderer_api.hpp"
#include "platform/logger.hpp"

namespace Klein
{

void GLRendererAPI::init()
{
    K_INFO("OpenGL Renderer created!");
}

void GLRendererAPI::set_viewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
    glViewport(x, y, width, height);
}

void GLRendererAPI::clear_window(uint32_t color_hex)
{
    glClearColor(K_HEX_RGB(color_hex));
}

void GLRendererAPI::draw_indexed(const std::shared_ptr<VertexArray>& vtx_array, uint32_t index_count)
{

}

}
