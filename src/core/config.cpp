#include "config.hpp"
#include "platform/filesystem.hpp"

#include <iostream>

Config::Config(std::filesystem::path path)
{
    std::string file_path = FileSystem::get_absolute_path(path).value();
    if (!FileSystem::file_exists(file_path)) {
        std::cout << path << " doesn't exist!" << std::endl;
        return;
    }

    toml::table parsed_table = toml::parse_file(file_path);
    m_table = std::move(parsed_table);
}
