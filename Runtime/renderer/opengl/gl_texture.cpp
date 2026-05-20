#include <glad.h>

#include "gl_texture.hpp"
#include "platform/logger.hpp"
#include <external/stb_image/stb_image.h>

namespace Klein
{

GLTexture::GLTexture(const fs::path& tex_path, TexType type) : m_path(tex_path)
{
    switch (type)
    {
    case TexType::Type2D:
    {
        int32_t width, height, nr_channels;
        std::string path_abs = FileSystem::get_absolute_path(tex_path).value_or("");

        stbi_set_flip_vertically_on_load(1);
        stbi_uc* data = stbi_load(path_abs.c_str(), &width, &height, &nr_channels, 0);

        m_width = width;
        m_height = height;

        glCreateTextures(GL_TEXTURE_2D, 1, &m_texid);
        glTextureStorage2D(m_texid, 1, GL_RGB8, m_width, m_height);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        glTextureSubImage2D(m_texid, 0, 0, 0, m_width, m_height, GL_RGB, GL_UNSIGNED_BYTE, data);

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
    glBindTexture(GL_TEXTURE_2D, m_texid);
}

GLTexture::~GLTexture() { glDeleteTextures(1, &m_texid); }

}
