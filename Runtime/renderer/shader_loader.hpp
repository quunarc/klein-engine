#pragma once

#include <platform/filesystem.hpp>

namespace Klein
{

class Shader
{
public:
    Shader(FileSystem::fs::path, FileSystem::fs::path);
    Shader(std::string_view, std::string_view);

    uint32_t get_id() { return m_shaderid; }

    void use();

private:
    uint32_t m_shaderid;

};

}
