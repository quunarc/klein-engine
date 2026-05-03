#include <SDL3/SDL.h>
#include <filesystem>
#include <include/glad.h>
#include <glm/glm.hpp>
#include <iostream>
#include <spdlog/common.h>
#include <thread>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include "platform/filesystem.hpp"

#include "core/config.hpp"
#include "core/math/math.hpp"
#include "platform/logger.hpp"

#ifdef DEBUG
    #include "core/math/math_io.hpp"
#endif

// Window size
unsigned int WIDTH;
unsigned int HEIGHT;

bool running = false;

int main(int argc, char* argv[]) {
    Config engine_config("engine.toml");

    auto& klogger = KLogger::Get(engine_config.get_or("paths.log_file", std::string("logs.txt")),
                                 engine_config.get_or("logger.max_size", 1048576 * 5),
                                 engine_config.get_or("logger.max_files", 2));

    SDL_Window* window = nullptr;
    SDL_GLContext context;

    if (0 > SDL_Init(SDL_INIT_VIDEO)) {
      fprintf(stderr, "Video initialization failed: %s\n", SDL_GetError());
      return -1;
    }

    K_INFO("Starting the engine");

    SDL_GL_LoadLibrary(NULL);

    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 5);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 5);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 5);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    std::filesystem::path executable_directory  = FileSystem::get_executable_directory().value_or("");
    std::filesystem::path project_directory     = FileSystem::get_project_directory().value_or("");

    K_DEBUG("Exec Directory: {}", executable_directory.string());
    K_DEBUG("Project Directory: {}", project_directory.string());

    WIDTH = engine_config.get_or("window.width", 800);
    HEIGHT = engine_config.get_or("window.height", 600);
    std::string version = engine_config.get_or("metadata.version", std::string("0.0.0"));

    ABMath::Vector<3> pos(1.0f,2.0f,3.0f);
    ABMath::Vector<3> pos2(1.0f,9.0f,8.0f);

    K_DEBUG("Player Position: ({},{})\n", pos.x, pos.y);
    // K_DEBUG("Crossed: ({}, {}, {})", ABMath::Cross(pos, pos2).x)

    window = SDL_CreateWindow("Klein", WIDTH, HEIGHT, SDL_WINDOW_OPENGL);
    if (!window) {
        fprintf(stderr, "Window creation failed: %s\n", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    context = SDL_GL_CreateContext(window);
    if (!context) {
        fprintf(stderr, "OpenGL context creation failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    if (!gladLoadGL(SDL_GL_GetProcAddress)) {
        fprintf(stderr, "Failed to initialize GLAD\n");
        SDL_GL_DestroyContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    K_DEBUG("OpenGL loaded");
    K_DEBUG("Vendor: {}", reinterpret_cast<const char*>(glGetString(GL_VENDOR)));
    K_DEBUG("Renderer: {}", reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
    K_DEBUG("Version: {}\n", reinterpret_cast<const char*>(glGetString(GL_VERSION)));

    K_INFO("Engine Started!");

    while (!running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_KEY_DOWN) {
                if (e.key.key == SDLK_ESCAPE) {
                    running = true;
                }
            }
            else if (e.type == SDL_EVENT_QUIT) {
                running = true;
            }
        }

        glClearColor(K_HEX_RGB(0xFFB09E));
        glClear(GL_COLOR_BUFFER_BIT);

        SDL_GL_SwapWindow(window);

        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // ~60 FPS
    }

    // Cleanup
    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
