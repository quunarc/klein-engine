#pragma once

#include <platform/filesystem.hpp>
#include <core/math/math_types.hpp>
#include <renderer/shader_loader.hpp>

namespace Klein
{

class GLShader : public Shader
{

public:
    GLShader(){}

    GLShader(const FileSystem::fs::path& path) {
        auto [v,f] = extract_shaders(path);
        process_shader(v, f);
        m_shader_name = isolate_shader_name(path);
    }

    virtual ShaderSource    extract_shaders(const FileSystem::fs::path&) const override;
    virtual void            process_shader(const std::string&, const std::string&) override;
    virtual void            process_shader(const FileSystem::fs::path&, const FileSystem::fs::path&) override;
    virtual void            load_shader(const FileSystem::fs::path&) override;

    virtual uint32_t get_id() const override { return m_shaderid; }

    virtual void use() const override;

    // -------------------------- UNIFORM OVERLOADS ---------------------------
    // boolean
    virtual void set(const std::string& name, bool value) override;

    // integers
    virtual void set(const std::string& name, int value) override;
    virtual void set(const std::string& name, int v1, int v2) override;
    virtual void set(const std::string& name, int v1, int v2, int v3) override;
    virtual void set(const std::string& name, int v1, int v2, int v3, int v4) override;

    // uints
    virtual void set(const std::string& name, uint32_t value) override;
    virtual void set(const std::string& name, uint32_t v1, uint32_t v2) override;
    virtual void set(const std::string& name, uint32_t v1, uint32_t v2, uint32_t v3) override;
    virtual void set(const std::string& name, uint32_t v1, uint32_t v2, uint32_t v3, uint32_t v4) override;

    // floats
    virtual void set(const std::string& name, float value) override;
    virtual void set(const std::string& name, float v1, float v2) override;
    virtual void set(const std::string& name, float v1, float v2, float v3) override;
    virtual void set(const std::string& name, float v1, float v2, float v3, float v4) override;

    // vectors
    virtual void set(const std::string& name, const Math::Vec2& vector) override;
    virtual void set(const std::string& name, const Math::Vec3& vector) override;
    virtual void set(const std::string& name, const Math::Vec4& vector) override;

    // arrays
    virtual void set(const std::string& name, std::span<float> values) override;
    virtual void set(const std::string& name, std::span<int> values) override;

    // matrices
    virtual void set(const std::string& name, const Math::Mat2& matrix) override;
    virtual void set(const std::string& name, const Math::Mat3& matrix) override;
    virtual void set(const std::string& name, const Math::Mat4& matrix) override;

    // optional, might be removed later
    virtual void set(UNUSED const std::string& name, UNUSED const std::vector<Math::Vec2>& vectors) override {}
    virtual void set(UNUSED const std::string& name, UNUSED const std::vector<Math::Vec3>& vectors) override {}
    virtual void set(UNUSED const std::string& name, UNUSED const std::vector<Math::Vec4>& vectors) override {}

private:
    std::string isolate_shader_name(const FileSystem::fs::path&);

private:
    uint32_t m_shaderid;

};

}
