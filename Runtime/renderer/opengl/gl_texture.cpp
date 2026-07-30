#include <glad.h>

#include "gl_texture.hpp"
#include "platform/logger.hpp"
#include <external/stb_image/stb_image.h>
#include <renderer/debug.hpp>

namespace Klein
{

GLTexture::GLTexture(const fs::path& tex_path, TexType type) : m_path(tex_path)
{
    switch (type)
    {
    case TexType::Type2D:
    {
        int32_t width, height, nr_channels;
        GLenum internalformat{0}, format{0};
        std::string path_abs = FileSystem::get_absolute_path(tex_path).value_or("");

        stbi_set_flip_vertically_on_load(1);
        stbi_uc* data = stbi_load(path_abs.c_str(), &width, &height, &nr_channels, 0);
        if (!data)
        {
            K_ERROR("Failed to load texture: {}", path_abs);
            K_ERROR("stb reason: {}", stbi_failure_reason());
            return;
        }

        // Resolve channels
        switch (nr_channels)
        {
        case 1:
            internalformat = GL_R8;
            format = GL_RED;
            break;

        case 2:
            internalformat = GL_RG8;
            format = GL_RG;
            break;

        case 3:
            internalformat = GL_RGB8;
            format = GL_RGB;
            break;

        case 4:
            internalformat = GL_RGBA8;
            format = GL_RGBA;
            break;

        default:
            K_ERROR("Unsupported channel count: {}", nr_channels);
            stbi_image_free(data);
            return;
        }

        m_width = width;
        m_height = height;

        GLCALL(glCreateTextures(GL_TEXTURE_2D, 1, &m_texid));
        GLCALL(glTextureStorage2D(m_texid, 1, internalformat, m_width, m_height));

        GLCALL(glTextureParameteri(m_texid, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
        GLCALL(glTextureParameteri(m_texid, GL_TEXTURE_MAG_FILTER, GL_NEAREST));
        GLCALL(glTextureParameteri(m_texid, GL_TEXTURE_WRAP_S, GL_REPEAT));
        GLCALL(glTextureParameteri(m_texid, GL_TEXTURE_WRAP_T, GL_REPEAT));

        GLCALL(glTextureSubImage2D(m_texid, 0, 0, 0, m_width, m_height, format, GL_UNSIGNED_BYTE, data));

        stbi_image_free(data);
        break;
    }

    case TexType::Type3D:
    {
        K_WARN("Not Implemented Yet");
        break;
    }

    }
}

GLTexture::GLTexture(const uint32_t& width, const uint32_t& height, const uint64_t& color, TexType type)
{
    switch (type)
    {
    case TexType::Type2D:
    {
        m_width = width;
        m_height = height;

        GLCALL(glCreateTextures(GL_TEXTURE_2D, 1, &m_texid));
        GLCALL(glTextureStorage2D(m_texid, 1, GL_RGBA8, m_width, m_height));

        GLCALL(glTextureParameteri(m_texid, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
        GLCALL(glTextureParameteri(m_texid, GL_TEXTURE_MAG_FILTER, GL_NEAREST));
        GLCALL(glTextureParameteri(m_texid, GL_TEXTURE_WRAP_S, GL_REPEAT));
        GLCALL(glTextureParameteri(m_texid, GL_TEXTURE_WRAP_T, GL_REPEAT));

        GLCALL(glTextureSubImage2D(m_texid, 0, 0, 0, m_width, m_height, GL_RGBA, GL_UNSIGNED_BYTE, &color))

        break;
    }

    case TexType::Type3D:
    {
        K_WARN("Not Implemented Yet");
        break;
    }

    }
}

void GLTexture::bind()
{
    GLCALL(glBindTexture(GL_TEXTURE_2D, m_texid));
}

uint32_t GLTexture::get_id()
{
    return m_texid;
}

Math::Vec2 GLTexture::get_size()
{
    // return Math::Vec2(m_width, m_height);
    return {m_width, m_height};
}

GLTexture::~GLTexture() { GLCALL(glDeleteTextures(1, &m_texid); )}

}
