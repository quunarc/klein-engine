#pragma once

namespace Klein {

// Since SDL_Window is an incomplete type and just a pointer. The compiler doesn't know how to destruct the
// unique_ptr to SDL_Window which is this is needed to explicitly tell how the destructer looks like
struct SDL_WindowDeleter {
    void operator()(SDL_Window* window) const {
        if (window) {
            SDL_DestroyWindow(window);
        }
    }
};

struct WindowCreationSpec
{
    std::string  title;
    uint32_t width;
    uint32_t height;

    WindowCreationSpec(std::string title, int width, int height) : title(title), width(width), height(height) {}
};

class Window
{
public:
    static Uptr<Window> CreateWindow(WindowCreationSpec&&);

    SDL_Window*         get_sdl_window_ptr()    {   return m_sdl_window.get(); }
    SDL_GLContext       get_sdl_gl_context()    {   return m_sdl_glcontext; }

    const std::string&  get_title() const       {   return m_window_properties.title; }
    uint32_t                get_width() const       {   return m_window_properties.width; }
    uint32_t                get_height() const      {   return m_window_properties.height; }
    uint32_t            get_bg_color() const    {   return m_window_properties.bg_color; }

    float&              set_bg_color()          {   return m_window_properties.bg_color; }

    void swap_window();

    bool running = true;

private:
    void init_sdl();
    void init_glad();

    Window(WindowCreationSpec&&);
    void set_sdl_attributes();

    struct WindowProperties
    {
        std::string title;
        uint32_t        width;
        uint32_t        height;
        float       bg_color = 0x171715;
    };

private:
    // unique_ptr can take custom deleters as a second argument, used for opaque handles like SDL_Window
    std::unique_ptr<SDL_Window, SDL_WindowDeleter>  m_sdl_window;
    SDL_GLContext                                   m_sdl_glcontext;


    WindowProperties m_window_properties;
};

}
