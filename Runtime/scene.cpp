#include "scene.hpp"

namespace Klein
{

SceneElement* SceneElement::get_child(std::string_view name)
{
    auto it = m_element_map.find(std::string(name));
    return it == m_element_map.end() ? nullptr : it->second;
}


}
