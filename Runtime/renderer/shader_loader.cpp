#include <glad.h>
#include <string>

#include "shader_loader.hpp"
#include "core/math/math_types.hpp"
#include <platform/logger.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <renderer/renderer_api.hpp>
#include <renderer/opengl/gl_shader_loader.hpp>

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
        K_CRITICAL("Can't create Shader with no backend");
        break;
    }

    }

    return nullptr;
}

}
