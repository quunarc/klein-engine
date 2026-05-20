#include <glad.h>

#include "gl_buffer.hpp"

#include <core/math/math.hpp>
#include <platform/logger.hpp>
#include <renderer/buffer.hpp>
#include <renderer/debug.hpp>
#include <renderer/renderer_api.hpp>

namespace Klein
{

using namespace Klein::Math;

GLVertexBuffer::GLVertexBuffer(std::vector<float>& data, DrawType draw_type)
{
    auto usage = draw_type == DrawType::DYNAMIC ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW;
    GLCALL(glCreateBuffers(1, &vbo_id));
    GLCALL(glBindBuffer(GL_ARRAY_BUFFER, vbo_id));
    GLCALL(glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), usage));
    K_DEBUG("Generated Vertex Buffer: {}", vbo_id);
}

GLVertexBuffer::GLVertexBuffer(uint32_t size, DrawType draw_type)
{
    auto usage = draw_type == DrawType::DYNAMIC ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW;
    GLCALL(glCreateBuffers(1, &vbo_id));
    GLCALL(glBindBuffer(GL_ARRAY_BUFFER, vbo_id));
    GLCALL(glBufferData(GL_ARRAY_BUFFER, size, nullptr, usage));
    K_DEBUG("Generated Vertex Buffer: {}", vbo_id);
}

GLVertexBuffer::GLVertexBuffer(std::vector<Vertex>& vertices, DrawType draw_type)
{
    auto usage = draw_type == DrawType::DYNAMIC ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW;
    GLCALL(glCreateBuffers(1, &vbo_id));
    GLCALL(glBindBuffer(GL_ARRAY_BUFFER, vbo_id));
    GLCALL(glBufferData(GL_ARRAY_BUFFER, sizeof(Vertex) * vertices.size(), vertices.data(), usage));
    K_DEBUG("Generated Vertex Buffer: {}", vbo_id);
}

GLVertexBuffer::~GLVertexBuffer() {
    K_DEBUG("Deleting Vertex Buffer: {}", vbo_id);
    GLCALL(glDeleteBuffers(1, &vbo_id));
}

void GLVertexBuffer::bind() {
    GLCALL(glBindBuffer(GL_ARRAY_BUFFER, vbo_id));
}

void GLVertexBuffer::unbind() {
    GLCALL(glBindBuffer(GL_ARRAY_BUFFER, 0));
}

void GLVertexBuffer::update(uint32_t offset, std::vector<float>& data)
{
    GLCALL(glBindBuffer(GL_ARRAY_BUFFER, vbo_id));
    GLCALL(glBufferSubData(GL_ARRAY_BUFFER, offset, data.size() * sizeof(float), data.data()));
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

GLIndexBuffer::GLIndexBuffer(std::vector<uint32_t>& indices, uint32_t count, DrawType draw_type)
{
    auto usage = draw_type == DrawType::DYNAMIC ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW;
    m_count = count;
    GLCALL(glCreateBuffers(1, &ibo_id));
    GLCALL(glBindBuffer(GL_ARRAY_BUFFER, ibo_id));
    GLCALL(glBufferData(GL_ARRAY_BUFFER, count * sizeof(uint32_t), indices.data(), usage));
    K_DEBUG("Generated Index Buffer: {}", ibo_id);
}

GLIndexBuffer::~GLIndexBuffer() {
    K_DEBUG("Deleting Index Buffer: {}", ibo_id);
    GLCALL(glDeleteBuffers(1, &ibo_id));
}

void GLIndexBuffer::bind() {
    GLCALL(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo_id));
}

void GLIndexBuffer::unbind() {
    GLCALL(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0));
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// In case you forgot, static function in global namespace means its not visible to other translation units
// except this one (where it is defined)
static GLenum gltype_of_buffer_datatype(BufferDataType type)
{
    switch (type)
    {
        case BufferDataType::Float:     return GL_FLOAT;
        case BufferDataType::Vec2:      return GL_FLOAT;
        case BufferDataType::Vec3:      return GL_FLOAT;
        case BufferDataType::Vec4:      return GL_FLOAT;
        case BufferDataType::Mat3:      return GL_FLOAT;
        case BufferDataType::Mat4:      return GL_FLOAT;
        case BufferDataType::Int:       return GL_INT;
        default:;
    }

    return 0;
}

GLVertexArray::GLVertexArray() {
    K_DEBUG("Generating Vertex Array: {}", vao_id);
    GLCALL(glCreateVertexArrays(1, &vao_id));
}

GLVertexArray::~GLVertexArray()
{
    K_DEBUG("Deleting Vertex Array: {}", vao_id);
    GLCALL(glDeleteVertexArrays(1, &vao_id));
}

void GLVertexArray::bind() {
    GLCALL(glBindVertexArray(vao_id));
}

void GLVertexArray::unbind() {
    GLCALL(glBindVertexArray(0));
}

void GLVertexArray::set_vertex_buffer(const Ref<VertexBuffer>& vertex_buffer)
{
    GLCALL(glBindVertexArray(vao_id));
    vertex_buffer->bind();

    const auto& layout = vertex_buffer->get_layout();
    for (const auto& element : layout)
    {
        switch (element.type)
        {
            case BufferDataType::Float:
            case BufferDataType::Vec2:
            case BufferDataType::Vec3:
            {
                GLCALL(glEnableVertexAttribArray(vbo_index));
                GLCALL(glVertexAttribPointer(vbo_index, element.get_datatype_elements_number(),
                                            gltype_of_buffer_datatype(element.type),
                                            element.normalised ? GL_TRUE : GL_FALSE,
                                            layout.get_stride(),
                                            (const void*)element.offset));

                K_DEBUG("Attributes set for Vertex Array: {}", vao_id);
                K_DEBUG("       Element Index:      {}", vbo_index);
                K_DEBUG("       Element Offset:     {}", element.offset);
                K_DEBUG("       Element normalised: {}", element.normalised);
                K_DEBUG("       DataType:           {}", (int)element.type);
                K_DEBUG("       DataType Elements:  {}", element.get_datatype_elements_number());
                K_DEBUG("       Layout Stride:      {}", layout.get_stride());
                vbo_index++;
                break;
            }
            case BufferDataType::Vec4:
            {
                GLCALL(glEnableVertexAttribArray(vbo_index));
                GLCALL(glVertexAttribPointer(vbo_index, element.get_datatype_elements_number(),
                                            gltype_of_buffer_datatype(element.type),
                                            element.normalised ? GL_TRUE : GL_FALSE,
                                            layout.get_stride(),
                                            (const void*)element.offset));

                K_DEBUG("Attributes set for Vertex Array: {}", vao_id);
                K_DEBUG("       Element Index:      {}", vbo_index);
                K_DEBUG("       Element Offset:     {}", element.offset);
                K_DEBUG("       Element normalised: {}", element.normalised);
                K_DEBUG("       DataType:           {}", (int)element.type);
                K_DEBUG("       DataType Elements:  {}", element.get_datatype_elements_number());
                K_DEBUG("       Layout Stride:      {}", layout.get_stride());
                vbo_index++;
                break;
            }
            case BufferDataType::Int:
            case BufferDataType::Mat3:
            case BufferDataType::Mat4:
            {
                K_DEBUG("Attributes set for Vertex Array: {}", vao_id);
                uint8_t count = element.get_datatype_elements_number();
                for (uint8_t i = 0; i < count; i++)
                {
                    GLCALL(glEnableVertexAttribArray(vbo_index));
                    GLCALL(glVertexAttribPointer(vbo_index, count,
                                                gltype_of_buffer_datatype(element.type),
                                                element.normalised ? GL_TRUE : GL_FALSE,
                                                layout.get_stride(),
                                                (const void*)(element.offset + sizeof(float) * count * i)));

                    K_DEBUG("       Element Index:      {}", vbo_index);
                    GLCALL(glVertexAttribDivisor(vbo_index, 1));
                    vbo_index++;
                }

                K_DEBUG("       Element Offset:     {}", element.offset);
                K_DEBUG("       Element normalised: {}", element.normalised);
                K_DEBUG("       DataType:           {}", (int)element.type);
                K_DEBUG("       DataType Elements:  {}", element.get_datatype_elements_number());
                K_DEBUG("       Layout Stride:      {}", layout.get_stride());
                break;
            }
            default:;
        }
    }
}

void GLVertexArray::set_index_buffer(const Ref<IndexBuffer>& index_buffer)
{
    glBindVertexArray(vao_id);
    index_buffer->bind();

    m_index_buffer = index_buffer;
}


}
