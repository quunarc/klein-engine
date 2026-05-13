#include "core/math/math.hpp"

#include "buffer_layout.hpp"

namespace Klein
{

void VertexBufferLayout::add_element(const std::string& name, BufferDataType type, bool normalised)
{
    uint32_t offset = m_stride;
    m_elements.push_back({name, type, offset, normalised});
    m_stride += sizeof_buffer_data_type(type);
}

uint32_t VertexBufferLayout::sizeof_buffer_data_type(BufferDataType& type)
{
    switch (type) {
        case BufferDataType::None:  return 0;
        case BufferDataType::Vec2:  return sizeof(Math::Vec2);
        case BufferDataType::Vec3:  return sizeof(Math::Vec3);
        case BufferDataType::Vec4:  return sizeof(Math::Vec4);
        default:                    return 0;
    }
}

}
