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

    SceneElement& add_child(std::unique_ptr<SceneElement> child);
    SceneElement* get_child(std::string_view name);

    virtual ~SceneElement() = default;

public:
    std::vector<Uptr<SceneElement>> m_elements;

protected:
    SceneElement* m_owner;
    std::string m_name;
    std::unordered_map<std::string, SceneElement*> element_map;
};

class Scene : public SceneElement
{
public:
    explicit Scene(std::string name) : SceneElement(std::move(name)) {}

};

}
