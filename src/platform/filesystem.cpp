#include "filesystem.hpp"
#include <filesystem>
#include <ios>
#include <optional>
#include <fstream>
#include <iostream>

namespace FileSystem
{

std::optional<fs::path> get_project_directory()
{
    fs::path current = fs::current_path();

    if (current.filename() == "build") {
        return current.parent_path();
    }

    return std::nullopt;
}

std::optional<std::string> get_file_contents(std::string path)
{
    fs::path file_path = path;
    fs::path project_directory = get_project_directory().value();
    fs::path file_path_absolute;

    if (file_path.is_relative())
        file_path_absolute = project_directory / file_path;
    else if (file_path.is_absolute())
        file_path_absolute = file_path;

    if (!fs::exists(file_path_absolute)) return std::nullopt;

    // binary mode for better byte accuracy
    // ate to seek to end of file
    std::ifstream file(file_path_absolute, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cout << "Couldn't read file: " << file_path_absolute << std::endl;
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
        return (get_project_directory().value() / file);
    else return file;
}

}
