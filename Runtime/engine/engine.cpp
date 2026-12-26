#include <include/glad.h>

#include <core/serialize/config.hpp>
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
#include <renderer/renderer.hpp>
#include <renderer/renderer2d.hpp>
#include <imgui/imgui_stm.hpp>
#include <scene.hpp>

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
    m_engine_config = MakeUptr<Config>("engine.toml");

    init_logger();

    StopWatch engine_start_timer;
    K_INFO("Starting the Engine");

    setup_metadata();

    K_INFO("Klein Version: {}", m_metadata.engine_version);

    m_window = Window::CreateWindow(
            WindowCreationSpec
            (
                m_metadata.engine_name,
                m_engine_config->get_or("window.width", 1200),
                m_engine_config->get_or("window.height", 800))
            );

    Renderer::init(Backend::OpenGL);

    m_imgui->init();

    m_input = MakeUptr<Input>();
    m_time = MakeUptr<Time>();

    m_base_scene = MakeUptr<Scene>("Base");

    // std::bind converts a function of N args to few so that it can be passed to someone expecting only one argument. in this case std::function
    get_event_bus().add_listener<WindowResizedEvent>(BIND_FN(Engine::on_window_resize));
    get_event_bus().add_listener<WindowQuitEvent>(BIND_FN(Engine::on_window_quit));


    K_INFO("Klein Started");
    K_INFO("Engine Started in: {:.2f}ms", engine_start_timer.elapsed_time_ms());
}

void Engine::run(Uptr<Sandbox> sandbox)
{
    bool& running = m_window->running;

    if (sandbox_present) sandbox->on_create();
    std::cout << "----------------------------------------------------------------------\n";
    std::cout << "----------------------------------------------------------------------\n";

    while (running) {
        m_time->tick();
        float dt = m_time->delta_time();

        Renderer::api().clear_window(m_window->get_bg_color());
        Renderer::api().clear_buffer();

        get_timer_manager().tick(dt);

        m_input->poll_events();
        get_event_bus().process_queue();

        if (sandbox_present) sandbox->on_update(dt);

        m_imgui->begin();
        m_imgui->update();
        m_imgui->end();

        m_window->swap_window();

        std::this_thread::sleep_for(std::chrono::milliseconds(1000 / m_metadata.target_fps));
    }

    m_imgui->destroy();
    Renderer2D::shutdown();
}

void Engine::set_fps(uint8_t target_fps) {
    m_metadata.target_fps = target_fps;
}


Scene& Engine::add_scene(std::unique_ptr<Scene> scene) {
    Scene* raw = scene.get();
    m_base_scene->add_child(std::move(scene));
    return *raw;
}

// get them singletons!!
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
    get_logger().init(m_engine_config->get_or("paths.log_file", std::string("logs.txt")),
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

////////////////////////////// EVENTS //////////////////////////////////

void Engine::on_window_resize(const WindowResizedEvent& e) {
    glViewport(0, 0, e.m_width, e.m_height);
}

void Engine::on_window_quit(const WindowQuitEvent&) {
    K_INFO("Shutting down Klein");
    // Renderer2D::shutdown();
    m_window->running = false;
}

}
