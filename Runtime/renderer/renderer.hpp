#pragma once

#include "renderer_api.hpp"
#include <core/math/math_types.hpp>

namespace Klein
{

class Camera;
class Shader;

class Renderer
{
public:
    static void init();

    static void begin_scene(Camera& camera);
    static void end_scene();

    static void submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>&);

    static RendererAPI&     get_api()   { return *s_rapi; }

private:
    static std::unique_ptr<RendererAPI> s_rapi;
    static Math::Mat4 camera_view_proj;

};


}
