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

    static Ref<Texture> Create(const fs::path&, TexType = TexType::Type2D);
};


}
