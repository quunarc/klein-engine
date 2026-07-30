#pragma once

#include "core/math/math_types.hpp"
#include <platform/filesystem.hpp>

namespace Klein
{

using namespace FileSystem;

enum class TexType
{
    Type2D,
    Type3D
};

class Texture
{
public:
    virtual ~Texture() = default;

    virtual void bind() = 0;
    virtual uint32_t get_id() = 0;

    static Ref<Texture> Create(const fs::path&, TexType = TexType::Type2D);
    static Ref<Texture> Create(const uint32_t&, const uint32_t&, const uint64_t& color = 0xffffffff, TexType = TexType::Type2D);

    virtual Math::Vec2 get_size() = 0;
};

class TextureRegion
{
public:
    TextureRegion(const Ref<Texture>& texture);
    TextureRegion(const Ref<Texture>& texture, const std::array<Math::Vec2, 4>& region_coords);

    inline const std::array<Math::Vec2, 4>& get_region() const { return m_region_tex_coord; }
    inline const Ref<Texture>&              get_texture() const { return m_texture; }

private:
    Ref<Texture> m_texture;
    std::array<Math::Vec2, 4> m_region_tex_coord;

};


}
