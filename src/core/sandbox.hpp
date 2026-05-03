#pragma once

class Sandbox
{
public:
    virtual ~Sandbox() = default;

    virtual void OnCreate() {}
    virtual void OnUpdate() {}

};
