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
    static void init(Backend);

    static void begin_scene(Camera& camera);
    static void end_scene();

    static void submit(const Ref<Shader>& shader, const Ref<VertexArray>&);

    static RendererAPI&     get_api()       { return *s_rapi; }

private:
    static Uptr<RendererAPI> s_rapi;
    static Math::Mat4 camera_view_proj;

};


}
