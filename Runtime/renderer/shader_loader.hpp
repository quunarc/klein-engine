#pragma once

#include <platform/filesystem.hpp>
#include <core/math/math_types.hpp>

namespace Klein
{

struct ShaderSource {
    std::string vertex_source;
    std::string fragment_source;
};

class Shader
{

public:
    Shader(){}
    Shader(const FileSystem::fs::path& path) {
        auto [v,f] = extract_shaders(path);
        process_shader(v, f);
    }

    ShaderSource    extract_shaders(const FileSystem::fs::path&);
    void            process_shader(const std::string&, const std::string&);
    void            process_shader(const FileSystem::fs::path&, const FileSystem::fs::path&);
    void            load_shader(const FileSystem::fs::path&);

    uint32_t get_id() { return m_shaderid; }

    void use();

    // -------------------------- UNIFORM OVERLOADS ---------------------------
    // boolean
    void set(const std::string& name, bool value);

    // integers
    void set(const std::string& name, int value);
    void set(const std::string& name, int v1, int v2);
    void set(const std::string& name, int v1, int v2, int v3);
    void set(const std::string& name, int v1, int v2, int v3, int v4);

    // uints
    void set(const std::string& name, uint32_t value);
    void set(const std::string& name, uint32_t v1, uint32_t v2);
    void set(const std::string& name, uint32_t v1, uint32_t v2, uint32_t v3);
    void set(const std::string& name, uint32_t v1, uint32_t v2, uint32_t v3, uint32_t v4);

    // floats
    void set(const std::string& name, float value);
    void set(const std::string& name, float v1, float v2);
    void set(const std::string& name, float v1, float v2, float v3);
    void set(const std::string& name, float v1, float v2, float v3, float v4);

    // vectors
    void set(const std::string& name, const Math::Vec2& vector);
    void set(const std::string& name, const Math::Vec3& vector);
    void set(const std::string& name, const Math::Vec4& vector);

    // matrices
    void set(const std::string& name, const Math::Mat2& matrix);
    void set(const std::string& name, const Math::Mat3& matrix);
    void set(const std::string& name, const Math::Mat4& matrix);

    // optional, might be removed later
    void set(const std::string& name, const std::vector<Math::Vec2>& vectors);
    void set(const std::string& name, const std::vector<Math::Vec3>& vectors);
    void set(const std::string& name, const std::vector<Math::Vec4>& vectors);

private:
    uint32_t m_shaderid;

};

}
