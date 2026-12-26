#pragma once

#include "platform/logger.hpp"

namespace Klein
{

class SceneElement
{
public:
    explicit SceneElement(std::string name, SceneElement* owner = nullptr) : m_owner(owner), m_name(std::move(name)) {}

    inline SceneElement*       get_owner() const   { return m_owner; }
    inline std::string_view    get_name() const    { return m_name; }

    template<std::derived_from<SceneElement> T, typename... Args>
    T& add_child(Args&&... args)
    {
        auto child = std::make_unique<T>(
            std::forward<Args>(args)...
        );

        const std::string name(child->get_name());

        if (m_element_map.contains(name))
            K_ERROR("Duplicate child name: {}", name);

        T& ref = *child;

        child->m_owner = this;
        m_elements.push_back(std::move(child));
        m_element_map.emplace(name, &ref);

        return ref;
    }

    SceneElement* get_child(std::string_view name);

    virtual ~SceneElement() = default;

public:
    std::vector<Uptr<SceneElement>> m_elements;

protected:
    SceneElement* m_owner;
    std::string m_name;
    std::unordered_map<std::string, SceneElement*> m_element_map;
};

class Scene : public SceneElement
{
public:
    explicit Scene(std::string name) : SceneElement(std::move(name)) {}

};

}
