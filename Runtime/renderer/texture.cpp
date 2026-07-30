#include "texture.hpp"

#include <core/assert.hpp>
#include <renderer/opengl/gl_texture.hpp>
#include <renderer/renderer_api.hpp>
#include <platform/logger.hpp>

namespace Klein
{

Ref<Texture> Texture::Create(const fs::path& tex_path, TexType type)
{
    switch (RendererAPI::get_backend())
    {
    case Backend::OpenGL:
        return MakeRef<GLTexture>(tex_path, type);
        break;

    case Backend::None:
        K_ASSERT_CORE(false, "Can't create texture for no backend");
        break;
    }

    return nullptr;
}

Ref<Texture> Texture::Create(const uint32_t& width, const uint32_t& height, const uint64_t& color, TexType type)
{
    switch (RendererAPI::get_backend())
    {
    case Backend::OpenGL:
        return MakeRef<GLTexture>(width, height, color, type);
        break;

    case Backend::None:
        K_ASSERT_CORE(false, "Can't create texture for no backend");
        break;
    }

    return nullptr;
}

TextureRegion::TextureRegion(const Ref<Texture>& texture)
{
    m_region_tex_coord = {{
        { 0.0f, 0.0f },
        { 1.0f, 0.0f },
        { 1.0f, 1.0f },
        { 0.0f, 1.0f }
    }};

    m_texture = texture;
}

TextureRegion::TextureRegion(const Ref<Texture>& texture, const std::array<Math::Vec2, 4>& region_coords)
{
    m_region_tex_coord = region_coords;
    m_texture = texture;
}

}
