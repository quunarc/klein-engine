#pragma once
#include <external/toml_klein.hpp>
#include <platform/filesystem.hpp>

class Config
{
public:
    Config(std::filesystem::path path);

    auto operator[](std::string_view key) const {
        return m_table[key];
    }

    // diable copying for now, may implement later
    Config          (const Config& config) = delete;
    Config operator=(const Config& config) = delete;

private:
    toml::table m_table;
};
