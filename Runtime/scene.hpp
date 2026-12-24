#pragma once

#include "platform/logger.hpp"

namespace Klein
{

class Scene
{
public:
    Scene(std::string name, Scene* owner = nullptr) : m_owner(owner), m_name(std::move(name)) {}

    Scene* get_owner() const { return m_owner; }
    std::string_view    get_name() const    { return m_name; }

    // TODO: think of an ID system to refer scenes by
    // Currently accessing scenes by name but this means scenes with same name cannot be added
    // An ID system ensures unique scenes with same name as well
    Scene& add_scene(std::unique_ptr<Scene> scene)
    {
        scene->m_owner = this;
        Scene* scene_ptr = scene.get();
        if (!scene_map.emplace(scene_ptr->get_name(), scene_ptr).second)
            K_ERROR("Can't add duplicated scenes with name: {}", scene_ptr->get_name());
        m_scenes.push_back(std::move(scene));
        return *m_scenes.back();
    }

    Scene* get_scene(std::string_view name) {
        auto it = scene_map.find(std::string(name));
        return it == scene_map.end() ? nullptr : it->second;
    }

public:
    std::vector<Uptr<Scene>> m_scenes;

    // m_game_objects: a game object array storing game objects

private:
    Scene* m_owner;
    std::string m_name;
    std::unordered_map<std::string, Scene*> scene_map;

};

}
