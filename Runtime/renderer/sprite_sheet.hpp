#pragma once

namespace Klein
{

class Texture;
class TextureRegion;

class SpriteSheet
{
public:
    SpriteSheet(const Ref<Texture>& texture, uint16_t tile_size);
    SpriteSheet(const std::filesystem::path& path, uint16_t tile_size);

    static Ref<SpriteSheet> Create(const Ref<Texture>& texture, uint16_t tile_size);
    static Ref<SpriteSheet> Create(const std::filesystem::path& path, uint16_t tile_size);

    inline const Ref<Texture>& get_texture() const { return m_texture; }

    TextureRegion at(uint16_t x, uint16_t y);

private:
    Ref<Texture> m_texture;
    uint16_t m_tile_size;

};

}
