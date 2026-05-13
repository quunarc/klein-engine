#pragma once

#include <glm/geometric.hpp>
#include <glm/fwd.hpp>

namespace Klein
{

struct Vertex
{
    glm::vec3 position;
};

class BufferLayout;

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

    inline uint32_t     get_id()    { return vbo_id; }

    void update(uint32_t, std::vector<float>&);
    void bind();
    void unbind();

private:
    uint32_t vbo_id;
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

};

}
