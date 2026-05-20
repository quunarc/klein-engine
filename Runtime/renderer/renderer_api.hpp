#pragma once


namespace Klein
{

class VertexArray;

enum class Backend
{
    None = 0,
    OpenGL
};

class RendererAPI
{
public:
    virtual ~RendererAPI() = default;

    virtual void init() = 0;
    virtual void set_viewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) = 0;
    virtual void clear_window(uint32_t) = 0;
    virtual void clear_buffer() = 0;

    virtual void draw_elements(const Ref<VertexArray>&, uint32_t index_count = 0) = 0;

    inline static Backend   get_backend()                   { return backend_type; }
    inline static void      set_backend(Backend backend)    { backend_type = backend; }

private:
    static Backend backend_type;

};


}
