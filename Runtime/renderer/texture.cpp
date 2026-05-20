#include "texture.hpp"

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
        K_CRITICAL("Can't create texture for no backend");
        break;
    }

    return nullptr;
}

}
