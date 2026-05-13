#pragma once

namespace Klein
{

enum class BufferDataType
{
    None = 0,
    Int,
    Float,
    Vec2,
    Vec3,
    Vec4,
    Mat3,
    Mat4
};

struct VertexBufferElement
{
    std::string     name;
    BufferDataType  type = BufferDataType::Vec3;
    uint64_t        offset = 0;
    bool            normalised = false;

    uint8_t get_datatype_elements_number() const
    {
        switch(type)
        {
            case BufferDataType::Float:  return 1;
            case BufferDataType::Vec2:   return 2;
            case BufferDataType::Vec3:   return 3;
            case BufferDataType::Vec4:   return 4;
            case BufferDataType::Mat3:   return 3;
            case BufferDataType::Mat4:   return 4;
            case BufferDataType::Int:    return 1;
            // case BufferDataType::IVec2:  return 2;
            // case BufferDataType::IVec3:  return 3;
            // case BufferDataType::IVec4:  return 4;
            default: return 0;
        }
    }
};

class VertexBufferLayout
{
using Layout = std::vector<VertexBufferElement>;

public:
    VertexBufferLayout() {}

    inline const uint32_t&  get_stride() const  { return m_stride; }
    inline const Layout&    get_layout() const  { return m_elements; }

    std::vector<VertexBufferElement>::iterator begin() { return m_elements.begin(); }
    std::vector<VertexBufferElement>::iterator end() { return m_elements.end(); }
    std::vector<VertexBufferElement>::const_iterator begin() const { return m_elements.begin(); }
    std::vector<VertexBufferElement>::const_iterator end() const { return m_elements.end(); }

    void add_element(const std::string&, BufferDataType = BufferDataType::Vec3, bool = false);

private:
    uint32_t sizeof_buffer_data_type(BufferDataType&);

private:
    uint32_t m_stride{0};
    Layout m_elements;

};

}
