#pragma once

namespace Klein {

class Sandbox
{
public:
    virtual ~Sandbox() = default;

    virtual void on_create() {}
    virtual void on_update(float dt) {}

};

Uptr<Sandbox> CreateSandbox();

}
