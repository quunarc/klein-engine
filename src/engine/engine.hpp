#pragma once

#include "core/window.hpp"
#include "core/config.hpp"
#include "core/sandbox.hpp"

class KLogger;
class Window;
class Config;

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
    Config&     get_config()        { return *m_engine_config; }
    MetaData&   get_metadata()      { return m_metadata; }
    Window&     get_window()        { return *m_window; }

    void run(std::unique_ptr<Sandbox>);

public:
    struct MetaData
    {
        std::string                 engine_name;
        std::string                 engine_version;
        std::filesystem::path       project_directory;
    };

private:
    void init_logger();
    void setup_metadata();

private:
    std::unique_ptr<Config> m_engine_config;
    std::unique_ptr<Window> m_window;
    MetaData m_metadata;

    Engine();
    ~Engine() {}
};
