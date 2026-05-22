#include "renderer.hpp"
#include "platform/logger.hpp"
#include "renderer/buffer.hpp"
#include <renderer/opengl/gl_renderer_api.hpp>
#include <renderer/shader_loader.hpp>
#include <core/assert.hpp>
#include "camera.hpp"

namespace Klein
{

Uptr<RendererAPI> Renderer::s_rapi = nullptr;
Math::Mat4 Renderer::camera_view_proj = Math::Mat4(1.0f);

void Renderer::init(Backend backend)
{
    RendererAPI::set_backend(backend);

    switch (backend)
    {
        case Backend::OpenGL:
            s_rapi = MakeUptr<GLRendererAPI>();
            break;

        case Backend::None:
            K_ASSERT_CORE(false, "Cannot initialize Renderer with no Backend!");
            break;
    }

    if (s_rapi) s_rapi->init();
}

void Renderer::begin_scene(Camera& camera)
{
    camera_view_proj = camera.get_view_x_proj();
}

void Renderer::end_scene()
{
    // does nothing
}

void Renderer::submit(const Ref<Shader>& shader, const Ref<VertexArray>& vtx_array)
{
    vtx_array->bind();
    shader->use();
    shader->set("view_proj", camera_view_proj);
    s_rapi->draw_elements(vtx_array);
}

}
