#pragma once

namespace Klein
{

class Component;

class GameObject
{
public:
    GameObject(){}
    virtual ~GameObject() = default;

    template <typename T, typename... Args>
    T& add_component(Args&&... args)
    {
        // m_components.reserve(m_components.size() + sizeof...(args));

        // fold expressions used to combine multiple args into a single variable
        auto component = MakeUptr<T>( std::forward<Args>(args)... );
        component->owner = this;

        T& ref = *component;
        m_components.push_back(std::move(component));
        return ref;
    }

    template <typename T>
    T& get_component()
    {
        // if (!std::derived_from<Component, T>) return;

        for (auto& comp : m_components)
        {
            if (auto t = dynamic_cast<T*>(comp.get())) {
                return *t;
            }
        }
    }

private:
    std::vector<Uptr<Component>> m_components;

};

}
