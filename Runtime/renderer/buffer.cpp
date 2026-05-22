#include <glad.h>

#include "buffer.hpp"

#include <core/math/math.hpp>
#include <platform/logger.hpp>
#include <renderer/renderer_api.hpp>
#include <core/assert.hpp>
#include <renderer/opengl/gl_buffer.hpp>
#include <renderer/debug.hpp>


namespace Klein
{

using namespace Klein::Math;

// VERTEX BUFFER
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

Ref<VertexBuffer> VertexBuffer::Create(std::vector<float>& data, DrawType draw_type)
{
    switch (RendererAPI::get_backend())
    {
        case Backend::None:
            K_ASSERT_CORE(false, "Cannot initialize Vertex Buffer with no Backend!");
            break;

        case Backend::OpenGL:
            return MakeRef<GLVertexBuffer>(data, draw_type);
    }

    return nullptr;
}

Ref<VertexBuffer> VertexBuffer::Create(uint32_t size, DrawType draw_type)
{
    switch (RendererAPI::get_backend())
    {
        case Backend::None:
            K_ASSERT_CORE(false, "Cannot initialize Vertex Buffer with no Backend!");
            break;

        case Backend::OpenGL:
            return MakeRef<GLVertexBuffer>(size, draw_type);
    }

    return nullptr;
}

Ref<VertexBuffer> VertexBuffer::Create(std::vector<Vertex>& vertices, DrawType draw_type)
{
    switch (RendererAPI::get_backend())
    {
        case Backend::None:
            K_ASSERT_CORE(false, "Cannot initialize Vertex Buffer with no Backend!");
            break;

        case Backend::OpenGL:
            return MakeRef<GLVertexBuffer>(vertices, draw_type);
    }

    return nullptr;
}

// VERTEX ARRAY
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

Ref<VertexArray> VertexArray::Create()
{
    switch (RendererAPI::get_backend())
    {
        case Backend::None:
            K_ASSERT_CORE(false, "Cannot initialize Vertex Array with no Backend!");
            break;

        case Backend::OpenGL:
            return MakeRef<GLVertexArray>();

    }

    return nullptr;
}

// INDEX BUFFER
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

Ref<IndexBuffer> IndexBuffer::Create(std::vector<uint32_t>& indices, uint32_t count, DrawType draw_type)
{
    switch (RendererAPI::get_backend())
    {
        case Backend::None:
            K_ASSERT_CORE(false, "Cannot initialize Index Buffer with no Backend!");
            break;

        case Backend::OpenGL:
            return MakeRef<GLIndexBuffer>(indices, count, draw_type);
    }

    return nullptr;
}

}
