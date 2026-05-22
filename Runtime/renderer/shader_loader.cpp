#include <glad.h>
#include <string>
#include <glm/gtc/type_ptr.hpp>

#include "shader_loader.hpp"

#include <core/assert.hpp>
#include <core/math/math_types.hpp>
#include <renderer/renderer_api.hpp>
#include <renderer/opengl/gl_shader_loader.hpp>
#include <platform/logger.hpp>

namespace Klein
{

using namespace FileSystem;
using namespace Math;

Ref<Shader> Shader::Create(const FileSystem::fs::path& path)
{
    switch (RendererAPI::get_backend())
    {
    case Backend::OpenGL: {
        return MakeRef<GLShader>(path);
        break;
    }
    case Backend::None: {
        K_ASSERT_CORE(false, "Can't create Shader with no backend");
        break;
    }

    }

    return nullptr;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void ShaderDepository::add(const Ref<Shader>& shader)
{
    const std::string& name = shader->get_name();
    K_ASSERT_CORE_SOFT(m_shader_sources.find(name) == m_shader_sources.end(), return, "Shader {} already exists", name);
    m_shader_sources[name] = shader;
}

Ref<Shader> ShaderDepository::load(const FileSystem::fs::path& path)
{
    std::string name = path.stem().string();
    Ref<Shader> shader = get(name);
    if (!shader) {
        K_INFO("Creating a new shader for {}", name);
        shader = Shader::Create(path);
        add(shader);
    }
    return shader;
}

bool ShaderDepository::exists(const std::string& name) {
    return m_shader_sources.contains(name);
}

Ref<Shader> ShaderDepository::get(const std::string& shader_name)
{
    if (exists(shader_name)) return m_shader_sources[shader_name];
    else K_ASSERT_CORE_SOFT(false, return nullptr, "Shader {} wasn't found: returning nullptr", shader_name);
}


}
