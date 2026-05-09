#include "config.hpp"
#include "platform/filesystem.hpp"
#include "platform/logger.hpp"

namespace Klein {

Config::Config(std::filesystem::path path)
{
    std::string file_path = FileSystem::get_absolute_path(path).value();
    this->m_path = file_path;

    if (!FileSystem::exists(file_path)) {
        std::cout << path.string() << " doesn't seem to exist at searched path: " << file_path << std::endl;
        FileSystem::new_file(file_path);
        std::cout << path.string() << " has been created at searched path: " << file_path << std::endl;
    }
    // K_DEBUG("{} found at {}", path.string(), file_path);

    toml::table parsed_table = toml::parse_file(file_path);
    m_table = std::move(parsed_table);
}

}
