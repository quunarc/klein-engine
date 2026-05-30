#pragma once

#include <Klein.hpp>

class Planet
{
public:
    Planet(float mass, Klein::Math::Vec3 pos, Klein::Math::Vec3 vel) :
          m_mass(mass), m_position(pos), m_velocity(vel) {}

    float get_mass() { return m_mass; }
    float&  set_mass() { return m_mass; }

    const Klein::Math::Vec3& get_position() const { return m_position; }
    const Klein::Math::Vec3& get_velocity() const { return m_velocity; }

    Klein::Math::Vec3& set_position() { return m_position; }
    Klein::Math::Vec3& set_velocity() { return m_velocity; }

private:
    float m_mass;
    Klein::Math::Vec3 m_position;
    Klein::Math::Vec3 m_velocity;

};

void add_force(Planet& planet, float force, Klein::Math::Vec3 direction, float dt);
void add_gravity(Planet& planet1, Planet& planet2, float dt);
Planet create_orbiting_planet(float mass, Planet& sun, float distance);
