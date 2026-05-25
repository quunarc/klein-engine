#include <glad.h>

#include "gl_renderer_api.hpp"
#include "platform/logger.hpp"
#include "renderer/buffer.hpp"

namespace Klein
{

void GLRendererAPI::init()
{
    K_INFO("OpenGL Renderer created!");
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_DEPTH_TEST);
}

void GLRendererAPI::set_viewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) {
    glViewport(x, y, width, height);
}

void GLRendererAPI::clear_window(uint32_t color_hex) {
    glClearColor(K_HEX_RGB(color_hex));
}

void GLRendererAPI::clear_buffer() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void GLRendererAPI::draw_elements(const Ref<VertexArray>& vtx_array, uint32_t)
{
    glDrawElements(GL_TRIANGLES, vtx_array->get_index_buffer()->get_count(), GL_UNSIGNED_INT, nullptr);
}

}
