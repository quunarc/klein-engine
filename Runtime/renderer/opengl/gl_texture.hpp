#pragma once

#include <renderer/texture.hpp>

namespace Klein
{

class GLTexture : public Texture
{
public:
    GLTexture(const fs::path&, TexType);
    GLTexture(const uint32_t& width, const uint32_t& height, const uint64_t&, TexType);
    ~GLTexture();

    virtual void bind() override;
    virtual uint32_t get_id() override;
    virtual Math::Vec2 get_size() override;

private:
    fs::path m_path;
    uint32_t m_width;
    uint32_t m_height;
    uint32_t m_texid;

};

}
