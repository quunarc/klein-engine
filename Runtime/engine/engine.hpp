#pragma once

#include "core/window.hpp"
#include "core/config.hpp"
#include "core/sandbox.hpp"
#include "core/input.hpp"
#include "events/eventBus.hpp"
#include "events/keyEvents.hpp"

namespace Klein {

class KLogger;
class Window;
class Config;

// Events fwd
class WindowResizedEvent;
class WindowQuitEvent;

class Engine
{
public:
    // Meyers singleton used here, a modern approach to the singleton pattern
    static Engine& Get()
    {
        static Engine instance;
        return instance;
    }

    K_DISABLE_COPY(Engine);

    struct MetaData;

    KLogger&    get_logger();
    EventBus&   get_event_bus();

    inline Config&     get_config()        { return *m_engine_config; }
    inline Input&      get_input()         { return *m_input; }
    inline MetaData&   get_metadata()      { return m_metadata; }
    inline Window&     get_window()        { return *m_window; }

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
    void OnWindowResize(const WindowResizedEvent& e);
    void OnWindowQuit(const WindowQuitEvent& e);

private:
    std::unique_ptr<Config> m_engine_config;
    std::unique_ptr<Window> m_window;
    std::unique_ptr<Input> m_input;

    MetaData m_metadata;

    Engine();
    ~Engine() {}
};

}
