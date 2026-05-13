#include <glad.h>
#include "buffer.hpp"
#include "renderer/debug.hpp"
#include <core/math/math.hpp>

namespace Klein
{

using namespace Klein::Math;

VertexBuffer::VertexBuffer(std::vector<float>& data, DrawType draw_type)
{
    GLCALL(glCreateBuffers(1, &vbo_id));
    GLCALL(glBindBuffer(GL_ARRAY_BUFFER, vbo_id));
    GLCALL(glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), draw_type == DrawType::DYNAMIC ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW));
}

VertexBuffer::VertexBuffer(uint32_t size, DrawType draw_type)
{
    GLCALL(glCreateBuffers(1, &vbo_id));
    GLCALL(glBindBuffer(GL_ARRAY_BUFFER, vbo_id));
    GLCALL(glBufferData(GL_ARRAY_BUFFER, size, nullptr, draw_type == DrawType::DYNAMIC ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW));
}

VertexBuffer::VertexBuffer(std::vector<Vertex>& vertices, DrawType draw_type)
{
    GLCALL(glCreateBuffers(1, &vbo_id));
    GLCALL(glBindBuffer(GL_ARRAY_BUFFER, vbo_id));
    GLCALL(glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * vertices.size(), vertices.data(), draw_type == DrawType::DYNAMIC ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW));
}

VertexBuffer::VertexBuffer(VertexBuffer&& other) noexcept
    : vbo_id(other.vbo_id)
{
    other.vbo_id = 0; // Reset the old object so its destructor does nothing
}

VertexBuffer& VertexBuffer::operator=(VertexBuffer&& other) noexcept
{
    if (this != &other) {
        if (vbo_id) {
            GLCALL(glDeleteBuffers(1, &vbo_id));
        }

        vbo_id = other.vbo_id;
        other.vbo_id = 0;
    }
    return *this;
}

VertexBuffer::~VertexBuffer() {
    GLCALL(glDeleteBuffers(1, &vbo_id));
}

void VertexBuffer::update(uint32_t offset, std::vector<float>& data)
{
    GLCALL(glBindBuffer(GL_ARRAY_BUFFER, vbo_id));
    GLCALL(glBufferSubData(GL_ARRAY_BUFFER, offset, data.size() * sizeof(float), data.data()));
}

void VertexBuffer::bind() {
    GLCALL(glBindBuffer(GL_ARRAY_BUFFER, vbo_id));
}

void VertexBuffer::unbind() {
    GLCALL(glBindBuffer(GL_ARRAY_BUFFER, 0));
}

// VERTEX ARRAY
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

VertexArray::VertexArray() {
    GLCALL(glCreateVertexArrays(1, &vao_id));
}

VertexArray::~VertexArray()
{
    GLCALL(glDeleteVertexArrays(1, &vao_id));
}

void VertexArray::bind() {
    GLCALL(glBindVertexArray(vao_id));
}

void VertexArray::unbind() {
    GLCALL(glBindVertexArray(0));
}

void VertexArray::attrib_pointer(VertexBuffer& vertex_buffer)
{
    glBindVertexArray(vao_id);
    vertex_buffer.bind();
    GLCALL(glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position)));
    GLCALL(glEnableVertexAttribArray(0));
}

}
