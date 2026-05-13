#pragma once

#include <spdlog/fwd.h>
#include <spdlog/logger.h>

namespace Klein {

class KLogger {
public:
    KLogger();
    static KLogger& Get()
    {
        static KLogger instance;
        return instance;
    }

    K_DISABLE_COPY(KLogger);

    void init(const std::string&, const int, const int);

    // Templates do not work when declared inside cpp files so we have to init them here
    template<typename... Args>
    void info(spdlog::format_string_t<Args...> fmt, Args&&... args) {
        klogger->info(fmt, std::forward<Args>(args)...);
    }

    template<typename... Args>
    void warn(spdlog::format_string_t<Args...> fmt, Args&&... args) {
        klogger->warn(fmt, std::forward<Args>(args)...);
    }

    template<typename... Args>
    void error(spdlog::format_string_t<Args...> fmt, Args&&... args) {
        klogger->error(fmt, std::forward<Args>(args)...);
    }

    template<typename... Args>
    void debug(spdlog::format_string_t<Args...> fmt, Args&&... args) {
        klogger->debug(fmt, std::forward<Args>(args)...);
    }

    template<typename... Args>
    void critical(spdlog::format_string_t<Args...> fmt, Args&&... args) {
        klogger->critical(fmt, std::forward<Args>(args)...);
    }

    void change_rotating_log_file(std::string&);

private:
    std::shared_ptr<spdlog::logger> klogger;
    std::filesystem::path           log_file_rotating;
};

// We will use macros to access the logger
#define K_INFO(...)         Klein::KLogger::Get().info(__VA_ARGS__)
#define K_WARN(...)         Klein::KLogger::Get().warn(__VA_ARGS__)
#define K_ERROR(...)        Klein::KLogger::Get().error(__VA_ARGS__)
#define K_CRITICAL(...)     Klein::KLogger::Get().critical("[{}:{}] {}", __FILE__, __LINE__, fmt::format(__VA_ARGS__))

#ifdef DEBUG
    #define K_DEBUG(...)        Klein::KLogger::Get().debug(__VA_ARGS__)
#else
    #define K_DEBUG(...)
#endif

}
