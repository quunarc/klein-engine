#pragma once
#include <external/toml_klein.hpp>
#include <filesystem>
#include <platform/filesystem.hpp>

class Config
{
public:
    using fspath = std::filesystem::path;

    Config(fspath path);

    inline fspath   get_path()                      const   { return m_path; }
    inline bool     contains(std::string_view path) const   { return !!m_table.at_path(path); }

    // default_value is a forwarding reference which means it can reference both lvalues and
    // rvalues. Helpful if we do something like get_or("field", 20). 20 is passed as a reference
    // and then forwarded to table preserving its rvalue. Same with lvalues.
    template <typename T>
    T get_or(std::string_view key, T&& default_value) const {
        return m_table.at_path(key).value_or(std::forward<T>(default_value));
    }

    auto operator[](std::string_view key) const {
        return m_table[key];
    }

    // diable copying for now, may implement later
    K_DISABLE_COPY(Config)

private:
    toml::table m_table;
    fspath m_path;
};
