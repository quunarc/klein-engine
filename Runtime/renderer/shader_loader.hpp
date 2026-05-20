#pragma once

#include <platform/filesystem.hpp>
#include <core/math/math_types.hpp>

namespace Klein
{

class Shader
{
public:
    Shader(const FileSystem::fs::path&, const FileSystem::fs::path&);
    Shader(std::string_view, std::string_view);

    uint32_t get_id() { return m_shaderid; }

    void use();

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
