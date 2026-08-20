#include "window.hpp"
#include "platform/logger.hpp"
#include <include/glad.h>
#include <SDL3/SDL.h>

namespace Klein {

Uptr<Window> Window::CreateWindow(WindowCreationSpec&& spec) {
    // Since the constructor is private we will just give it the raw pointer
    return Uptr<Window>(new Window(std::move(spec)));
}

Window::Window(WindowCreationSpec&& spec)
{
    K_INFO("Creating Window");
    m_window_properties.title = spec.title;
    m_window_properties.width = spec.width;
    m_window_properties.height = spec.height;
    init_sdl();

    // we did this way because SDL_Window is an incomplete type and the function returns a raw pointer.
    // This is the common way to deal with C APIs.
    K_INFO("Creating SDL Window");
    m_sdl_window.reset( SDL_CreateWindow(spec.title.c_str(), spec.width, spec.height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY) );
    if (!m_sdl_window) {
        K_ERROR("Window Creation Failed MISERABLY: {}", SDL_GetError());
        SDL_Quit();
    }

    K_INFO("Creating SDL_GL Context");
    m_sdl_glcontext = SDL_GL_CreateContext(m_sdl_window.get());
    if (!m_sdl_glcontext) {
        fprintf(stderr, "OpenGL context creation failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(m_sdl_window.get());
        SDL_Quit();
    }

    init_glad();

    K_INFO("Window Created");
}

void Window::init_sdl()
{
    K_INFO("Initializating SDL");
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        K_ERROR("SDL Video Initialization failed: {}", SDL_GetError());
    }

    K_INFO("Setting SDL_GL Attributes");
    SDL_GL_LoadLibrary(NULL);
    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetSwapInterval(1);
}

void Window::init_glad()
{
    K_INFO("Initializating GLAD");
    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
        fprintf(stderr, "Failed to initialize GLAD\n");
        SDL_GL_DestroyContext(m_sdl_glcontext);
        SDL_DestroyWindow(m_sdl_window.get());
        SDL_Quit();
    }
}

void Window::swap_window() {
    SDL_GL_SwapWindow(m_sdl_window.get());
}

}
