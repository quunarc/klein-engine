#pragma once


namespace Klein
{

class VertexArray;

class RendererAPI
{
public:
    virtual ~RendererAPI() = default;

    virtual void init() = 0;
    virtual void set_viewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) = 0;
    virtual void clear_window(uint32_t) = 0;
    virtual void clear_buffer() = 0;

    virtual void draw_indexed(const std::shared_ptr<VertexArray>&, uint32_t index_count = 0) = 0;

};


}
