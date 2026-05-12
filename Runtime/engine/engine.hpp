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

    void init();
    void run(std::unique_ptr<Klein::Sandbox>);
    void set_fps(uint8_t);

public:
    struct MetaData
    {
        std::string                 engine_name;
        std::string                 engine_version;
        std::filesystem::path       project_directory;

        uint8_t                     target_fps;
    };

private:
    void init_logger();
    void setup_metadata();

    // Events
    void on_window_resize(const WindowResizedEvent& e);
    void on_window_quit(const WindowQuitEvent& e);

private:
    std::unique_ptr<Config>     m_engine_config;
    std::unique_ptr<Window>     m_window;
    std::unique_ptr<Input>      m_input;
    std::unique_ptr<Time>       m_time;
    std::unique_ptr<ImGuiSTM>   m_imgui;

    MetaData m_metadata;

    Engine();
    ~Engine();
};

}
