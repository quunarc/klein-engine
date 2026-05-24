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

        // Resolve channels
        if      (nr_channels == 4) { internalformat = GL_RGBA8; format = GL_RGBA; }
        else if (nr_channels == 3) { internalformat = GL_RGB8;  format = GL_RGB; }

        m_width = width;
        m_height = height;

        GLCALL(glCreateTextures(GL_TEXTURE_2D, 1, &m_texid));
        GLCALL(glTextureStorage2D(m_texid, 1, internalformat, m_width, m_height));

        GLCALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR));
        GLCALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST));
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

void GLTexture::bind()
{
    GLCALL(glBindTexture(GL_TEXTURE_2D, m_texid));
}

GLTexture::~GLTexture() { GLCALL(glDeleteTextures(1, &m_texid); )}

}
