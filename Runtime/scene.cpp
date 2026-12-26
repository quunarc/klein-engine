#include "scene.hpp"

namespace Klein
{

SceneElement& SceneElement::add_child(std::unique_ptr<SceneElement> child)
{
    child->m_owner = this;
    SceneElement* scene_ptr = child.get();
    if (!element_map.emplace(scene_ptr->get_name(), scene_ptr).second)
        K_ERROR("Can't add duplicated scenes with name: {}", scene_ptr->get_name());
    m_elements.push_back(std::move(child));
    return *m_elements.back();
}

SceneElement* SceneElement::get_child(std::string_view name)
{
    auto it = element_map.find(std::string(name));
    return it == element_map.end() ? nullptr : it->second;
}


}
