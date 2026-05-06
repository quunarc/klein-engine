#pragma once

namespace Klein {

class Sandbox
{
public:
    virtual ~Sandbox() = default;

    virtual void OnCreate() {}
    virtual void OnUpdate() {}

};

}
