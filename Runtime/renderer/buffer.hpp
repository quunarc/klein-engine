#pragma once

#include <glm/geometric.hpp>
#include <glm/fwd.hpp>
#include "buffer_layout.hpp"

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
    VertexBuffer(uint32_t size, DrawType = DrawType::STATIC);
    VertexBuffer(std::vector<float>&, DrawType = DrawType::STATIC);
    VertexBuffer(std::vector<Vertex>&, DrawType = DrawType::STATIC);
    ~VertexBuffer();

    K_DISABLE_COPY(VertexBuffer)

    VertexBuffer(VertexBuffer&& other) noexcept;
    VertexBuffer& operator=(VertexBuffer&& other) noexcept;

    inline uint32_t             get_id()        { return vbo_id; }
    inline VertexBufferLayout   get_layout()    { return m_layout; }

    void    set_layout(const VertexBufferLayout& layout)    { m_layout = layout; }

    void update(uint32_t, std::vector<float>&);
    void bind();
    void unbind();

private:
    uint32_t vbo_id;
    VertexBufferLayout m_layout;
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class IndexBuffer
{
public:
    IndexBuffer(std::vector<uint32_t>&, uint32_t count, DrawType = DrawType::STATIC);

    void bind();
    void unbind();

    inline uint32_t    get_count()     { return m_count; }

private:
    uint32_t ibo_id;
    uint32_t m_count;
};


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class VertexArray
{
public:
    VertexArray();
    ~VertexArray();

    K_DISABLE_COPY(VertexArray)

    inline uint32_t    get_id()    { return vao_id; }

    inline const std::vector<std::shared_ptr<VertexBuffer>> get_vertex_buffers() const  { return m_vertex_buffers; }
    inline const std::shared_ptr<IndexBuffer>&              get_index_buffer() const    { return m_index_buffer; }

    void bind() const;
    void unbind() const;

    void set_vertex_buffer(const std::shared_ptr<VertexBuffer>&);
    void set_index_buffer(const std::shared_ptr<IndexBuffer>&);

private:
    uint32_t vao_id;
    uint32_t vbo_index;

    std::vector<std::shared_ptr<VertexBuffer>>  m_vertex_buffers;
    std::shared_ptr<IndexBuffer>                m_index_buffer;

};

}
