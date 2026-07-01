#pragma once

#include <platform/filesystem.hpp>

namespace Klein
{

using namespace FileSystem;

enum class TexType
{
    Type2D,
    Type3D
};

class Texture
{
public:
    virtual ~Texture() = default;

    virtual void bind() = 0;
    virtual uint32_t get_id() = 0;

    static Ref<Texture> Create(const fs::path&, TexType = TexType::Type2D);
    static Ref<Texture> Create(const uint32_t&, const uint32_t&, const uint64_t& color = 0xffffffff, TexType = TexType::Type2D);
};


}
