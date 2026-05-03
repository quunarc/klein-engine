#include "engine.hpp"
#include "core/config.hpp"
#include "platform/filesystem.hpp"
#include "platform/logger.hpp"

Engine::Engine()
{
    m_engine_config = std::make_unique<Config>("engine.toml");

    init_logger();

    K_INFO("Starting the Engine");
    K_INFO("Setting up Klein Metadata");

    setup_metadata();

    K_INFO("Klein Version: {}", m_metadata.engine_version);
    K_INFO("Klein Started");
}

KLogger& Engine::get_logger() {
    return KLogger::Get();
}

void Engine::init_logger()
{
    KLogger::Get(m_engine_config->get_or("paths.log_file", std::string("logs.txt")),
                                 m_engine_config->get_or("logger.max_size", static_cast<std::size_t>(1048576 * 5)),
                                 m_engine_config->get_or("logger.max_files", 2));
}

void Engine::setup_metadata()
{
    m_metadata.engine_name = "Klein";
    m_metadata.engine_version = m_engine_config->get_or("metadata.version", std::string("0.0.0"));
    m_metadata.project_directory = FileSystem::get_project_directory().value();
}
