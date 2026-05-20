#pragma once

#include <renderer/renderer_api.hpp>

namespace Klein
{

class GLRendererAPI : public RendererAPI
{
public:
    virtual void init() override;
    virtual void set_viewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) override;
    virtual void clear_window(uint32_t) override;
    virtual void clear_buffer() override;

    virtual void draw_elements(const Ref<VertexArray>&, uint32_t index_count = 0) override;
};

}

