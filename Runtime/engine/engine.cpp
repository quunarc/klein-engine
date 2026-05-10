#include <include/glad.h>

#include <core/config.hpp>
#include <core/window.hpp>
#include <core/time/time.hpp>
#include <core/time/timer_manager.hpp>
#include <core/input.hpp>
#include <core/sandbox.hpp>
#include <events/event.hpp>
#include <events/event_bus.hpp>
#include <events/key_events.hpp>
#include <events/window_events.hpp>
#include <events/mouse_events.hpp>
#include <platform/filesystem.hpp>
#include <platform/logger.hpp>
#include <renderer/shader_loader.hpp>
#include <imgui/imgui_stm.hpp>

#include <imgui.h>

#include "engine.hpp"

namespace Klein {

Engine& Engine::Get()
{
    static Engine instance;
    return instance;

}

Engine::Engine() {}

Engine::~Engine() = default;

void Engine::init()
{
    m_engine_config = std::make_unique<Config>("engine.toml");

    init_logger();

    StopWatch engine_start_timer;
    K_INFO("Starting the Engine");

    setup_metadata();

    K_INFO("Klein Version: {}", m_metadata.engine_version);

    m_window = Window::CreateWindow(WindowCreationSpec(m_metadata.engine_name,
                m_engine_config->get_or("window.width", 1200),
                m_engine_config->get_or("window.height", 800)));

    m_imgui->init();

    m_input = std::make_unique<Input>();
    m_time = std::make_unique<Time>();

    // std::bind converts a function of N args to few so that it can be passed to someone expecting only one argument. in this case std::function
    get_event_bus().add_listener<WindowResizedEvent>(BIND_FN(Engine::on_window_resize));
    get_event_bus().add_listener<WindowQuitEvent>(BIND_FN(Engine::on_window_quit));

    std::string_view vert = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos; // Position attribute

        void main() {
            // Set position, 1.0 for w-component
            gl_Position = vec4(aPos.x, aPos.y, aPos.z);
        }
    )";

    std::string_view frag = R"(
        #version 330 core
        out vec4 FragColor; // Output color

        void main() {
            // Set color to white
            FragColor = vec4(1.0f, 1.0f, 1.0f, 1.0f);
        }
    )";

    Shader shad1(vert, frag);

    K_INFO("Klein Started");
    K_INFO("Engine Started in: {:.2f}ms", engine_start_timer.elapsed_time_ms());
}

void Engine::run(std::unique_ptr<Sandbox> sandbox)
{
    bool& running = m_window->running;

    sandbox->on_create();
    std::cout << "----------------------------------------------------------------------\n";
    std::cout << "----------------------------------------------------------------------\n";

    // Timer engine_total_time(5.0f, [this]()
    //         { K_INFO("Engine has been running for {:.0f}s", m_time->engine_total_running_time());
    //     }, TimerMode::Repeat);

    while (running) {
        m_time->tick();
        float dt = m_time->delta_time();

        m_input->poll_events();

        glClearColor(K_HEX_RGB(0xFFB09E));
        glClear(GL_COLOR_BUFFER_BIT);

        get_timer_manager().tick(dt);

        m_input->poll_events();

        m_imgui->begin();
        m_imgui->update();

        sandbox->on_update();
        m_window->swap_window();

        std::this_thread::sleep_for(std::chrono::milliseconds(1000 / m_metadata.target_fps));
    }

    m_imgui->end();
}

void Engine::set_fps(uint8_t target_fps) {
    m_metadata.target_fps = target_fps;
}

KLogger& Engine::get_logger() {
    return KLogger::Get();
}

EventBus& Engine::get_event_bus() {
    return EventBus::Get();
}

TimerManager& Engine::get_timer_manager() {
    return TimerManager::Get();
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

    m_metadata.target_fps = 144;
}

// --------------------------- EVENTS ----------------------------------

void Engine::on_window_resize(const WindowResizedEvent& e) {
    K_INFO("Window size changed to {}x{}", e.m_width, e.m_height);
}

void Engine::on_window_quit(const WindowQuitEvent&) {
    K_INFO("Shutting down Klein");
    m_window->running = false;
}

}
