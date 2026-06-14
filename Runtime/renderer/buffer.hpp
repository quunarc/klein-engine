#pragma once

#include <glm/geometric.hpp>
#include <glm/fwd.hpp>
#include "buffer_layout.hpp"
#include <renderer/renderer2d.hpp>

namespace Klein
{

struct Vertex
{
    glm::vec3 position;
};

enum class DrawType : uint8_t
{
    None    = 0,
    STATIC  = 1 << 0,
    DYNAMIC = 1 << 1
};

struct Vertex;

class VertexBuffer
{
public:
    VertexBuffer() = default;
    virtual ~VertexBuffer() = default;

    static Ref<VertexBuffer> Create(uint32_t size, DrawType = DrawType::STATIC);
    static Ref<VertexBuffer> Create(std::vector<float>&, DrawType = DrawType::STATIC);
    static Ref<VertexBuffer> Create(std::vector<Vertex>&, DrawType = DrawType::STATIC);

    K_DISABLE_COPY(VertexBuffer)

    virtual uint32_t get_id() const = 0;
    virtual const VertexBufferLayout   get_layout() const = 0;

    virtual void set_layout(const VertexBufferLayout& layout) = 0;


    virtual void bind()     = 0;
    virtual void unbind()   = 0;

    // type erasure to pass any vector to update
    template <typename T>
    void update(uint32_t offset, std::vector<T> data) {
        update(offset, data.data(), data.size() * sizeof(T));
    }

private:
    virtual void update(uint32_t offset, const void* data, size_t size) = 0;
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class IndexBuffer
{
public:
    IndexBuffer() = default;
    virtual ~IndexBuffer() = default;

    static Ref<IndexBuffer> Create(std::vector<uint32_t>&, uint32_t count, DrawType = DrawType::STATIC);

    K_DISABLE_COPY(IndexBuffer)

    virtual void bind()     = 0;
    virtual void unbind()   = 0;

    virtual uint32_t get_count() const = 0;
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class VertexArray
{
public:
    VertexArray() = default;
    virtual ~VertexArray() = default;

    static Ref<VertexArray> Create();

    K_DISABLE_COPY(VertexArray)

    virtual uint32_t get_id() const = 0;

    virtual const std::vector<Ref<VertexBuffer>> get_vertex_buffers() const = 0;
    virtual const Ref<IndexBuffer>&              get_index_buffer() const = 0;

    virtual void bind() = 0;
    virtual void unbind() = 0;

    virtual void set_vertex_buffer(const Ref<VertexBuffer>&) = 0;
    virtual void set_index_buffer(const Ref<IndexBuffer>&) = 0;

};

}
