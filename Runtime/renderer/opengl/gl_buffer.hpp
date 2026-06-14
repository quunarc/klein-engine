#pragma once

#include <glm/geometric.hpp>
#include <glm/fwd.hpp>
#include <renderer/buffer.hpp>

namespace Klein
{

struct Vertex;

class GLVertexBuffer : public VertexBuffer
{
public:
    GLVertexBuffer() = default;
    GLVertexBuffer(uint32_t size, DrawType = DrawType::STATIC);
    GLVertexBuffer(std::vector<float>&, DrawType = DrawType::STATIC);
    GLVertexBuffer(std::vector<Vertex>&, DrawType = DrawType::STATIC);
    ~GLVertexBuffer();

    virtual uint32_t                    get_id()        const override { return vbo_id; }
    virtual const VertexBufferLayout    get_layout()    const override { return m_layout; }

    virtual void set_layout(const VertexBufferLayout& layout) override { m_layout = layout; }

    void update(uint32_t, const void*, size_t) override;

    virtual void bind()     override;
    virtual void unbind()   override;

private:
    uint32_t vbo_id{0};
    VertexBufferLayout m_layout;
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class GLIndexBuffer : public IndexBuffer
{
public:
    GLIndexBuffer(std::vector<uint32_t>& data, uint32_t, DrawType = DrawType::STATIC); // vector reference because data is copied to VRAM
    ~GLIndexBuffer();

    virtual void bind() override;
    virtual void unbind() override;

    virtual uint32_t get_count() const override     { return m_count; }

private:
    uint32_t ibo_id{0};
    uint32_t m_count{0};
};


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class GLVertexArray : public VertexArray
{
public:
    GLVertexArray();
    ~GLVertexArray();

    virtual uint32_t    get_id() const override    { return vao_id; }

    virtual const std::vector<Ref<VertexBuffer>> get_vertex_buffers()   const   override { return m_vertex_buffers; }
    virtual const Ref<IndexBuffer>&              get_index_buffer()     const   override { return m_index_buffer; }

    virtual void bind() override;
    virtual void unbind() override;

    virtual void set_vertex_buffer(const Ref<VertexBuffer>&) override;
    virtual void set_index_buffer(const Ref<IndexBuffer>&) override;

private:
    uint32_t vao_id{0};
    uint32_t vbo_index{0};

    std::vector<Ref<VertexBuffer>>  m_vertex_buffers;
    Ref<IndexBuffer>                m_index_buffer;

};

}
