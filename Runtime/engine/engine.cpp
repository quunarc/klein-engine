#include <include/glad.h>

#include "engine.hpp"
#include "core/config.hpp"
#include "core/window.hpp"
#include "events/keyEvents.hpp"
#include "platform/filesystem.hpp"
#include "platform/logger.hpp"
#include "events/event.hpp"
#include "events/windowEvents.hpp"
#include <thread>

namespace Klein {

Engine::Engine()
{
    m_engine_config = std::make_unique<Config>("engine.toml");

    init_logger();

    K_INFO("Starting the Engine");

    setup_metadata();

    K_INFO("Klein Version: {}", m_metadata.engine_version);

    m_window = Window::CreateWindow(WindowCreationSpec(m_metadata.engine_name,
                                                    m_engine_config->get_or("window.width", 1200),
                                                    m_engine_config->get_or("window.height", 800)));

    // std::bind converts a function of N args to few so that it can be passed to someone expecting only one argument. in this case std::function
    ListenerID WindowResizedEvent_id    = get_event_bus().add_listener<WindowResizedEvent>(BIND_FN(Engine::OnWindowResize));
    ListenerID KeyPressEvent_id         = get_event_bus().add_listener<KeyPressedEvent>(BIND_FN(Engine::OnWindowQuit));

    K_INFO("Klein Started");
}

void Engine::run(std::unique_ptr<Sandbox> sandbox)
{
    bool& running = m_window->running;

    sandbox->OnCreate();

    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_KEY_DOWN) {
                get_event_bus().emit(KeyPressedEvent{static_cast<Key>(e.key.scancode)});
            }
            else if (e.type == SDL_EVENT_QUIT) {
                running = false;
            }
            else if (e.type == SDL_EVENT_WINDOW_RESIZED) {
                get_event_bus().emit(WindowResizedEvent{(uint)e.window.data1, (uint)e.window.data2});
            }
        }

        glClearColor(K_HEX_RGB(0xFFB09E));
        glClear(GL_COLOR_BUFFER_BIT);

        sandbox->OnUpdate();

        m_window->swap_window();

        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // ~60 FPS
    }
}

KLogger& Engine::get_logger() {
    return KLogger::Get();
}

EventBus& Engine::get_event_bus() {
    return EventBus::Get();
}

void Engine::init_logger()
{
    KLogger::Get(m_engine_config->get_or("paths.log_file", std::string("logs.txt")),
                m_engine_config->get_or("logger.max_size", static_cast<std::size_t>(1048576 * 5)),
                m_engine_config->get_or("logger.max_files", 2));
}

void Engine::setup_metadata()
{
    K_INFO("Setting up Klein Metadata");

    m_metadata.engine_name = m_engine_config->get_or("metadata.engine_name", std::string("Klein"));
    m_metadata.engine_version = m_engine_config->get_or("metadata.version", std::string("0.0.0"));
    m_metadata.project_directory = FileSystem::get_project_directory().value();
}

void Engine::OnWindowResize(const WindowResizedEvent& e) {
    K_INFO("Window size changed to {}x{}", e.m_width, e.m_height);
}

void Engine::OnWindowQuit(const KeyPressedEvent& e) {
    K_INFO("Shutting down Klein");
    if (e.get_keycode() == Key::ESCAPE) m_window->running = false;
}

}
