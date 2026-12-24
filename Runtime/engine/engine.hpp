#pragma once

namespace Klein {

// class fwd
class KLogger;
class Window;
class Config;
class Time;
class Input;
class Sandbox;
class EventBus;
class TimerManager;
class ImGuiSTM;
class Scene;

// Events fwd
class WindowResizedEvent;
class WindowQuitEvent;

class Engine
{
public:
    // Meyers singleton used here, a modern approach to the singleton pattern :>
    static Engine& Get();

    K_DISABLE_COPY(Engine);

    struct MetaData;

    // Singletons
    EventBus&       get_event_bus();
    TimerManager&   get_timer_manager();

    KLogger&     get_logger();
    inline Config&      get_config()        { return *m_engine_config; }
    inline Input&       get_input()         { return *m_input; }
    inline Window&      get_window()        { return *m_window; }
    inline MetaData&    get_metadata()      { return m_metadata; }
    inline Scene&       get_base_scene()    { return *m_base_scene; }

    void init();
    void run(Uptr<Klein::Sandbox> sandbox = nullptr);
    void set_fps(uint8_t);

    // Does not change the base scene, helper function to directly add to base scene
    Scene& add_scene(std::unique_ptr<Scene> scene);

public:
    struct MetaData
    {
        std::string                 engine_name;
        std::string                 engine_version;
        std::filesystem::path       project_directory;

        uint8_t                     target_fps;
    };

    bool sandbox_present;

private:
    void init_logger();
    void setup_metadata();

    // Events
    void on_window_resize(const WindowResizedEvent& e);
    void on_window_quit(const WindowQuitEvent& e);

private:
    Uptr<Config>     m_engine_config;
    Uptr<Window>     m_window;
    Uptr<Input>      m_input;
    Uptr<Time>       m_time;
    Uptr<ImGuiSTM>   m_imgui;
    Uptr<Scene>      m_base_scene;

    MetaData m_metadata;

    Engine();
    ~Engine();
};

}
