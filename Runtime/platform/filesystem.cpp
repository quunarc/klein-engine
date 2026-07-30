#include "filesystem.hpp"
#include "platform/logger.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>

#ifdef K_PLATFORM_WINDOWS
#include <windows.h>
#endif

namespace Klein {

namespace FileSystem
{

static fs::path project_directory_cached;

std::optional<fs::path> get_executable_directory()
{
#ifdef K_PLATFORM_WINDOWS
    wchar_t path[MAX_PATH];
    DWORD length = GetModuleFileNameW(NULL, path, MAX_PATH);
    if (length == 0 || length == MAX_PATH) return std::nullopt;
    return fs::path(path).parent_path();
#else
    return fs::read_symlink("/proc/self/exe").parent_path();
#endif
}

std::optional<fs::path> get_project_directory()
{
    if (!project_directory_cached.empty())
        return project_directory_cached;

    fs::path current = get_executable_directory().value_or("");

    // there must be a engine.toml
    while (current.has_relative_path()) {
        if (fs::exists(current / "engine.toml")) {
            project_directory_cached = current;
            return current;
        }
        if (!current.has_parent_path()) break;
        current = current.parent_path();
    }

    return std::nullopt;
}

std::optional<std::string> read(std::string path)
{
    fs::path file_path = path;
    fs::path project_directory = get_project_directory().value_or("");
    fs::path file_path_absolute;

    if (file_path.is_relative())
        file_path_absolute = project_directory / file_path;
    else if (file_path.is_absolute())
        file_path_absolute = file_path;

    if (!fs::exists(file_path_absolute)) {
        K_ERROR("{} doesn't seem to exist", file_path_absolute.string());
        return std::nullopt;
    }
    // binary mode for better byte accuracy
    // ate to seek to end of file
    std::ifstream file(file_path_absolute, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        K_ERROR("Failed to read file: {}", file_path_absolute.string());
        return std::nullopt;
    }

    // Current position is at the end of file due to opening with `std::ios::ate`
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::string buffer;
    buffer.resize(static_cast<size_t>(size));

    if (file.read(buffer.data(), size)) {
        file.close();
        return buffer;
    }

    file.close();
    return std::nullopt;
}

std::optional<fs::path> get_absolute_path(fs::path file)
{
    if (file.is_relative())
        return (get_project_directory().value_or("") / file);
    else return file;
}

bool exists(fs::path file)
{
    return fs::exists(get_absolute_path(file).value_or(""));
}

void new_file(std::string name) {
    std::ofstream file(get_absolute_path(name)->string());
}

void new_directory(std::string name) {
    if (fs::create_directories(get_absolute_path(name)->string())) {
        std::cout << "Directory created successfully\n";
    } else {
        std::cout << "Directory already exists or could not be created\n";
    }
}


}

}
