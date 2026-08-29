#pragma once

namespace Klein
{

class GameObject;

class Component
{
public:
    Component(){}
    virtual ~Component() = default;

    const GameObject* get_owner() const { return owner; }

    GameObject* owner = nullptr;

private:

};


}
