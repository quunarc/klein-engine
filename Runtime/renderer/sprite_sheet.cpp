#include "sprite_sheet.hpp"
#include "core/assert.hpp"
#include "core/math/math.hpp"
#include "texture.hpp"

namespace Klein
{

SpriteSheet::SpriteSheet(const Ref<Texture>& texture, uint16_t tile_size) : m_texture(texture), m_tile_size(tile_size) {}

SpriteSheet::SpriteSheet(const std::filesystem::path& path, uint16_t tile_size) : m_tile_size(tile_size)
{
    m_texture = Texture::Create(path);
}

Ref<SpriteSheet> SpriteSheet::Create(const Ref<Texture>& texture, uint16_t tile_size)
{
    return MakeRef<SpriteSheet>(texture, tile_size);
}

Ref<SpriteSheet> SpriteSheet::Create(const std::filesystem::path& path, uint16_t tile_size)
{
    return MakeRef<SpriteSheet>(path, tile_size);
}

TextureRegion SpriteSheet::at(uint16_t x, uint16_t y)
{
    Math::Vec2 texture_size = m_texture->get_size();
    K_ASSERT_CORE(x < texture_size.x / m_tile_size, "Tile index x should be less than max bounds");
    K_ASSERT_CORE(y < texture_size.y / m_tile_size, "Tile index y should be less than max bounds");

    float tex_x = (x * m_tile_size) / texture_size.x;
    float tex_y = (y * m_tile_size) / texture_size.y;
    float tex_w = (float)m_tile_size / m_texture->get_size().x;
    float tex_h = (float)m_tile_size / m_texture->get_size().y;

    float uv_top = 1.0f - tex_y;           // Convert to UV top
    float uv_bottom = 1.0f - (tex_y + tex_h); // Convert to UV bottom

    auto coords = Math::BuildQuadFromCorners(
        tex_x,          // left
        uv_top,         // top (flipped)
        tex_x + tex_w,  // right
        uv_bottom       // bottom (flipped)
    );

    return TextureRegion(m_texture, coords);
}

};
