#include <glad.h>
#include <string>
#include <glm/gtc/type_ptr.hpp>

#include "gl_shader_loader.hpp"

#include <core/assert.hpp>
#include <core/math/math_types.hpp>
#include <platform/logger.hpp>

namespace Klein
{

using namespace FileSystem;
using namespace Math;

ShaderSource GLShader::extract_shaders(const fs::path& combined_source_path) const
{
    std::string combined_source = FileSystem::read(combined_source_path).value_or("");
    std::stringstream stream(combined_source);
    std::string line;

    std::stringstream vertex_stream;
    std::stringstream fragment_stream;

    int current_type = 0;

    while (std::getline(stream, line)) {
        if (line.find("@shad_type") != std::string::npos) {
            if (line.find("vertex") != std::string::npos) {
                current_type = 1;
            }
            else if (line.find("fragment") != std::string::npos) {
                current_type = 2;
            }
            // we can use more else ifs for more shader types in the future. Not needed rn tho
        }
        else
        {
            if (current_type == 1) {
                vertex_stream << line << "\n";
            } else if (current_type == 2) {
                fragment_stream << line << "\n";
            }
        }
    }

    return { vertex_stream.str(), fragment_stream.str() };
}

// Currently processing shaders only supports 2 shaders in a single file, a vertex and a fragment. This is what
// we will use most of the time. In the future we can use an array to store shaders and process
// them by iterating over it.

void GLShader::process_shader(const std::string& vertex_source, const std::string& fragment_source)
{
    std::string vertexSource = std::string(vertex_source);
    std::string fragmentSource = std::string(fragment_source);

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);

    const GLchar *source = (const GLchar *)vertexSource.c_str();
    glShaderSource(vertexShader, 1, &source, 0);

    glCompileShader(vertexShader);

    // Error handling : Vertex GLShader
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

    // Error handling : Fragment GLShader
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

    // Error handling : GLShader Program
    GLint isLinked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, (int *)&isLinked);
    if (isLinked == GL_FALSE)
    {
        GLint maxLength = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &maxLength);

        std::vector<GLchar> infoLog(maxLength);
        glGetProgramInfoLog(program, maxLength, &maxLength, &infoLog[0]);
        K_ERROR("GLShader program failed to load");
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

void GLShader::process_shader(const fs::path& vertex_path,const fs::path& fragment_path)
{
    std::string vertexSource = FileSystem::read(vertex_path.string()).value();
    std::string fragmentSource = FileSystem::read(fragment_path.string()).value();

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);

    const GLchar *source = (const GLchar *)vertexSource.c_str();
    glShaderSource(vertexShader, 1, &source, 0);

    glCompileShader(vertexShader);

    // Error handling : Vertex GLShader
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

    // Error handling : Fragment GLShader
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

    // Error handling : GLShader Program
    GLint isLinked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, (int *)&isLinked);
    if (isLinked == GL_FALSE)
    {
        GLint maxLength = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &maxLength);

        std::vector<GLchar> infoLog(maxLength);
        glGetProgramInfoLog(program, maxLength, &maxLength, &infoLog[0]);
        K_ERROR("GLShader program failed to load");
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

void GLShader::load_shader(const fs::path& combined_shader_path)
{
    auto [v,f] = extract_shaders(combined_shader_path);
    process_shader(v, f);
}

std::string GLShader::isolate_shader_name(const fs::path& path) {
    K_ASSERT_CORE_SOFT(!path.string().empty(), return "", "Empty shader file path provided");
    return path.stem().string();
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// METHODS
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void GLShader::use() const {
    glUseProgram(m_shaderid);
}

void GLShader::set(const std::string& name, bool value)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform1i(location, value ? 1 : 0);
}

void GLShader::set(const std::string& name, int value)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform1i(location, value);
}

void GLShader::set(const std::string& name, int v1, int v2)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform2i(location, v1, v2);
}

void GLShader::set(const std::string& name, int v1, int v2, int v3)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform3i(location, v1, v2, v3);
}

void GLShader::set(const std::string& name, int v1, int v2, int v3, int v4)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform4i(location, v1, v2, v3, v4);
}

void GLShader::set(const std::string& name, uint32_t value)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform1ui(location, value);
}

void GLShader::set(const std::string& name, uint32_t v1, uint32_t v2)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform2ui(location, v1, v2);
}

void GLShader::set(const std::string& name, uint32_t v1, uint32_t v2, uint32_t v3)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform3ui(location, v1, v2, v3);
}

void GLShader::set(const std::string& name, uint32_t v1, uint32_t v2, uint32_t v3, uint32_t v4)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform4ui(location, v1, v2, v3, v4);
}

void GLShader::set(const std::string& name, float value)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform1f(location, value);
}

void GLShader::set(const std::string& name, float v1, float v2)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform2f(location, v1, v2);
}

void GLShader::set(const std::string& name, float v1, float v2, float v3)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform3f(location, v1, v2, v3);
}

void GLShader::set(const std::string& name, float v1, float v2, float v3, float v4)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform4f(location, v1, v2, v3, v4);
}

void GLShader::set(const std::string& name, std::span<float> values)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform1fv(location, static_cast<GLsizei>(values.size()), values.data());
}

void GLShader::set(const std::string& name, std::span<int> values)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform1iv(location, static_cast<GLsizei>(values.size()), values.data());
}

void GLShader::set(const std::string& name, const glm::vec2& vector)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform2fv(location, 1, glm::value_ptr(vector));
}

void GLShader::set(const std::string& name, const glm::vec3& vector)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform3fv(location, 1, glm::value_ptr(vector));
}

void GLShader::set(const std::string& name, const glm::vec4& vector)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniform4fv(location, 1, glm::value_ptr(vector));
}

void GLShader::set(const std::string& name, const glm::mat2& matrix)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniformMatrix2fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

void GLShader::set(const std::string& name, const glm::mat3& matrix)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniformMatrix3fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

void GLShader::set(const std::string& name, const glm::mat4& matrix)
{
    GLint location = glGetUniformLocation(m_shaderid, name.c_str());
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

}
