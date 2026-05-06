#include <filesystem>
#include <spdlog/common.h>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/rotating_file_sink.h>

#include "logger.hpp"
#include "core/config.hpp"
#include "platform/filesystem.hpp"

namespace Klein {

KLogger::KLogger(const std::string& log_file_path, const int max_size, const int max_files)
{
    Init(log_file_path, max_size, max_files);
}

void KLogger::Init(const std::string& log_file_path, const int max_size, const int max_files)
{
    log_file_rotating = log_file_path;

    std::vector<spdlog::sink_ptr> sinks;
    sinks.push_back(std::make_shared<spdlog::sinks::stdout_color_sink_mt>());
    sinks.push_back(std::make_shared<spdlog::sinks::rotating_file_sink_mt>(FileSystem::get_absolute_path(log_file_path).value(), max_size, max_files));

    klogger = std::make_shared<spdlog::logger>("Klogger", begin(sinks), end(sinks));

#ifdef DEBUG
    klogger->set_level(spdlog::level::debug);
#endif

    spdlog::register_logger(klogger);
    spdlog::set_default_logger(klogger);
}

void KLogger::change_rotating_log_file(std::string& new_file)
{
    std::filesystem::path abs_path = FileSystem::get_absolute_path(new_file).value();
    log_file_rotating = abs_path;
}

}
