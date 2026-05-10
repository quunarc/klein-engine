#include <glad.h>
#include <string>

#include "shader_loader.hpp"
#include <platform/logger.hpp>

namespace Klein
{

using namespace FileSystem;

// file based shader loading
Shader::Shader(fs::path vertex_path, fs::path fragment_path)
{
    std::string vertexSource = FileSystem::get_file_contents(vertex_path.string()).value();
    std::string fragmentSource = FileSystem::get_file_contents(fragment_path.string()).value();

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);

    const GLchar *source = (const GLchar *)vertexSource.c_str();
    glShaderSource(vertexShader, 1, &source, 0);

    glCompileShader(vertexShader);

    // Error handling : Vertex Shader
    GLint isCompiled = 0;
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &isCompiled);
    if(isCompiled == GL_FALSE)
    {
        GLint maxLength = 0;
        glGetShaderiv(vertexShader, GL_INFO_LOG_LENGTH, &maxLength);

        std::vector<GLchar> infoLog(maxLength);
        glGetShaderInfoLog(vertexShader, maxLength, &maxLength, &infoLog[0]);

        K_ERROR("Vertex shader failed to load: {} ", vertex_path.string());
        K_ERROR("   {}", infoLog.data());

        glDeleteShader(vertexShader);
        return;
    }

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

    source = (const GLchar *)fragmentSource.c_str();
    glShaderSource(fragmentShader, 1, &source, 0);

    glCompileShader(fragmentShader);

    // Error handling : Fragment Shader
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &isCompiled);
    if (isCompiled == GL_FALSE)
    {
        GLint maxLength = 0;
        glGetShaderiv(fragmentShader, GL_INFO_LOG_LENGTH, &maxLength);

        std::vector<GLchar> infoLog(maxLength);
        glGetShaderInfoLog(fragmentShader, maxLength, &maxLength, &infoLog[0]);

        K_ERROR("Fragment shader failed to load: {} ", fragment_path.string());
        K_ERROR("   {}", infoLog.data());

        glDeleteShader(fragmentShader);
        glDeleteShader(vertexShader);

        return;
    }

    m_shaderid = glCreateProgram();
    GLuint program = m_shaderid;

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);

    glLinkProgram(program);

    // Error handling : Shader Program
    GLint isLinked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, (int *)&isLinked);
    if (isLinked == GL_FALSE)
    {
        GLint maxLength = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &maxLength);

        std::vector<GLchar> infoLog(maxLength);
        glGetProgramInfoLog(program, maxLength, &maxLength, &infoLog[0]);
        K_ERROR("Shader program failed to load");
        K_ERROR("   id: {}", m_shaderid);
        K_ERROR("   {}", infoLog.data());

        glDeleteProgram(program);
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        return;
    }

    glDetachShader(program, vertexShader);
    glDetachShader(program, fragmentShader);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// direct string based shader loading
Shader::Shader(std::string_view vertex_source, std::string_view fragment_source)
{
    std::string vertexSource = std::string(vertex_source);
    std::string fragmentSource = std::string(fragment_source);

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);

    const GLchar *source = (const GLchar *)vertexSource.c_str();
    glShaderSource(vertexShader, 1, &source, 0);

    glCompileShader(vertexShader);

    // Error handling : Vertex Shader
    GLint isCompiled = 0;
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &isCompiled);
    if(isCompiled == GL_FALSE)
    {
        GLint maxLength = 0;
        glGetShaderiv(vertexShader, GL_INFO_LOG_LENGTH, &maxLength);

        std::vector<GLchar> infoLog(maxLength);
        glGetShaderInfoLog(vertexShader, maxLength, &maxLength, &infoLog[0]);

        K_ERROR("Vertex shader failed to load");
        K_ERROR("   {}", infoLog.data());

        glDeleteShader(vertexShader);
        return;
    }

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

    source = (const GLchar *)fragmentSource.c_str();
    glShaderSource(fragmentShader, 1, &source, 0);

    glCompileShader(fragmentShader);

    // Error handling : Fragment Shader
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &isCompiled);
    if (isCompiled == GL_FALSE)
    {
        GLint maxLength = 0;
        glGetShaderiv(fragmentShader, GL_INFO_LOG_LENGTH, &maxLength);

        std::vector<GLchar> infoLog(maxLength);
        glGetShaderInfoLog(fragmentShader, maxLength, &maxLength, &infoLog[0]);

        K_ERROR("Fragment shader failed to load");
        K_ERROR("   {}", infoLog.data());

        glDeleteShader(fragmentShader);
        glDeleteShader(vertexShader);

        return;
    }

    m_shaderid = glCreateProgram();
    GLuint program = m_shaderid;

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);

    glLinkProgram(program);

    // Error handling : Shader Program
    GLint isLinked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, (int *)&isLinked);
    if (isLinked == GL_FALSE)
    {
        GLint maxLength = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &maxLength);

        std::vector<GLchar> infoLog(maxLength);
        glGetProgramInfoLog(program, maxLength, &maxLength, &infoLog[0]);
        K_ERROR("Shader program failed to load");
        K_ERROR("   id: {}", m_shaderid);
        K_ERROR("   {}", infoLog.data());

        glDeleteProgram(program);
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        return;
    }

    glDetachShader(program, vertexShader);
    glDetachShader(program, fragmentShader);
}

void Shader::use() {
    glUseProgram(m_shaderid);
}

}
