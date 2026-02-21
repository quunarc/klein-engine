#include <SDL3/SDL.h>
#include <include/glad.h>
#include <glm/glm.hpp>
#include <iostream>
#include <thread>
#include <spdlog/spdlog.h>

#include "global/macros.hpp"
#include "platform/filesystem.hpp"

#include "core/config.hpp"
#include "core/math/math.hpp"

#ifdef DEBUG
    #include "core/math/math_io.hpp"
#endif

// Window size
unsigned int WIDTH;
unsigned int HEIGHT;

bool running = false;

int main(int argc, char* argv[]) {
    SDL_Window* window = nullptr;
    SDL_GLContext context;

    if (0 > SDL_Init(SDL_INIT_VIDEO)) {
      fprintf(stderr, "Video initialization failed: %s\n", SDL_GetError());
      return -1;
    }

    spdlog::info("Starting the engine");

    SDL_GL_LoadLibrary(NULL);

    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 5);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 5);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 5);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    Config config("engine.toml");
    // WIDTH = config["window"]["width"].value_or(800);
    // HEIGHT = config["window"]["height"].value_or(600);
    // std::cout << config.get_path();
    // std::cout << config.contains("window.width");
    // std::cout << config.contains("ada.width");
    WIDTH = config.get_or("window.width", 800);
    HEIGHT = config.get_or("window.height", 600);

    ABMath::Vector<3> pos(1.0f,2.0f,3.0f);
    ABMath::Vector<3> pos2(1.0f,9.0f,8.0f);
#ifdef DEBUG
    std::cout << "Player Position: " << pos << std::endl;
    std::cout << "Crossed: " << ABMath::Cross(pos,pos2) << std::endl;
#endif

    // Create the window with proper dimensions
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

    // Check OpenGL properties
    if (!gladLoadGL(SDL_GL_GetProcAddress)) {
        fprintf(stderr, "Failed to initialize GLAD\n");
        SDL_GL_DestroyContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

#ifdef DEBUG
    printf("OpenGL loaded\n");
    printf("Vendor:   %s\n", glGetString(GL_VENDOR));
    printf("Renderer: %s\n", glGetString(GL_RENDERER));
    printf("Version:  %s\n", glGetString(GL_VERSION));
    // std::cout << FileSystem::get_project_directory().value_or("Dir invalid");
    // std::cout << FileSystem::get_file_contents("src/test.txt").value_or("file not found");
#endif // DEBUG

    // auto config_file = toml::parse_file("../src/config.toml");
    // std::cout << config_file["system"]["language"];

    spdlog::info("Engine Started!");
    // Main loop
    while (!running) {
        SDL_Event e;
        // Handle all pending events
        while (SDL_PollEvent(&e)) {
            // User has pressed a key?
            if (e.type == SDL_EVENT_KEY_DOWN) {
                // The pressed key was Escape?
                if (e.key.key == SDLK_ESCAPE) {
                    running = true;
                }
            }
            // Also handle window close events
            else if (e.type == SDL_EVENT_QUIT) {
                running = true;
            }
        }

        // Render after handling events
        glClearColor(K_HEX_RGB(0xFFB09E));
        glClear(GL_COLOR_BUFFER_BIT);

        // Swap buffers to display rendered content
        SDL_GL_SwapWindow(window);

        // Optional: Small delay to prevent high CPU usage
        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // ~60 FPS
    }

    // Cleanup
    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
