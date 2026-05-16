#pragma once

#include "renderer_api.hpp"

namespace Klein
{

class Renderer
{
public:
    static void init();

    static void begin_scene();
    static void end_scene();

    static void submit(const std::shared_ptr<VertexArray>&);

    static RendererAPI&     get_api()   { return *s_rapi; }

private:
    static std::unique_ptr<RendererAPI> s_rapi;

};


}
