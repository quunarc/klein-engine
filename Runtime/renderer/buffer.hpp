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

class VertexBuffer {
public:
    VertexBuffer() = default;
    VertexBuffer(std::vector<float>&, DrawType = DrawType::STATIC);
    VertexBuffer(uint32_t size, DrawType = DrawType::STATIC);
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

class IndexBuffer {
public:


private:


};


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class VertexArray {
public:
    VertexArray();
    ~VertexArray();

    K_DISABLE_COPY(VertexArray)

    uint32_t    get_id()    { return vao_id; }

    void bind();
    void unbind();
    void attrib_pointer(VertexBuffer&);

private:
    uint32_t vao_id;
    uint32_t vbo_index;

};

}
