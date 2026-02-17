#pragma once
#include <filesystem>
#include <optional>


namespace FileSystem
{
    namespace fs = std::filesystem;

    // File Handling
    std::optional<fs::path>     get_project_directory();
    std::optional<std::string>  get_file_contents(std::string path);
    std::optional<fs::path>     get_absolute_path(fs::path file);

    inline bool                 file_exists(fs::path file) { return fs::exists(file); }

    // TODO: Implement this method
    void        write(std::string path, std::string content);
}
