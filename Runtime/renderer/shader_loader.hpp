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
    virtual ~Shader() = default;
    static Ref<Shader> Create(const FileSystem::fs::path&);

    virtual ShaderSource    extract_shaders(const FileSystem::fs::path&) const = 0;
    virtual void            process_shader(const std::string&, const std::string&) = 0;
    virtual void            process_shader(const FileSystem::fs::path&, const FileSystem::fs::path&) = 0;
    virtual void            load_shader(const FileSystem::fs::path&) = 0;

    virtual uint32_t get_id() const = 0;

    const std::string& get_name() const { return m_shader_name; }

    virtual void use() const = 0;

    // TODO: Add override for simple integer array

    // -------------------------- UNIFORM OVERLOADS ---------------------------
    // boolean
    virtual void set(const std::string& name, bool value) = 0;

    // integers
    virtual void set(const std::string& name, int value) = 0;
    virtual void set(const std::string& name, int v1, int v2) = 0;
    virtual void set(const std::string& name, int v1, int v2, int v3) = 0;
    virtual void set(const std::string& name, int v1, int v2, int v3, int v4) = 0;

    // uints
    virtual void set(const std::string& name, uint32_t value) = 0;
    virtual void set(const std::string& name, uint32_t v1, uint32_t v2) = 0;
    virtual void set(const std::string& name, uint32_t v1, uint32_t v2, uint32_t v3) = 0;
    virtual void set(const std::string& name, uint32_t v1, uint32_t v2, uint32_t v3, uint32_t v4) = 0;

    // floats
    virtual void set(const std::string& name, float value) = 0;
    virtual void set(const std::string& name, float v1, float v2) = 0;
    virtual void set(const std::string& name, float v1, float v2, float v3) = 0;
    virtual void set(const std::string& name, float v1, float v2, float v3, float v4) = 0;

    virtual void set(const std::string& name, std::span<float> values) = 0;
    virtual void set(const std::string& name, std::span<int> values) = 0;

    // vectors
    virtual void set(const std::string& name, const Math::Vec2& vector) = 0;
    virtual void set(const std::string& name, const Math::Vec3& vector) = 0;
    virtual void set(const std::string& name, const Math::Vec4& vector) = 0;

    // matrices
    virtual void set(const std::string& name, const Math::Mat2& matrix) = 0;
    virtual void set(const std::string& name, const Math::Mat3& matrix) = 0;
    virtual void set(const std::string& name, const Math::Mat4& matrix) = 0;

    // optional, might be removed later
    virtual void set(UNUSED const std::string& name, UNUSED const std::vector<Math::Vec2>& vectors){}
    virtual void set(UNUSED const std::string& name, UNUSED const std::vector<Math::Vec3>& vectors){}
    virtual void set(UNUSED const std::string& name, UNUSED const std::vector<Math::Vec4>& vectors){}

protected:
    std::string m_shader_name;
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class ShaderDepository
{
public:
    void add(const Ref<Shader>&);
    Ref<Shader> load(const FileSystem::fs::path&);
    bool exists(const std::string&);

    Ref<Shader> get(const std::string&);

private:
    std::unordered_map<std::string, Ref<Shader>> m_shader_sources;

};

}
