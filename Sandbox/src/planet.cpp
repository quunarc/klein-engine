#include "planet.hpp"

using namespace Klein::Math;

static constexpr float G = 1.0f;

void add_force(Planet& planet, float force, Vec3 direction, float dt)
{
    Vec3 force_vector = Normalize(direction) * force;
    Vec3 acceleration = force_vector / planet.get_mass();
    Vec3 new_velocity = planet.get_velocity() + (acceleration * dt);

    planet.set_velocity() = new_velocity;

    Vec3 new_position = planet.get_position() + (new_velocity * dt);
    planet.set_position() = new_position;
}

void add_gravity(Planet& planet1, Planet& planet2, float dt)
{
    Vec3 direction = planet2.get_position() - planet1.get_position();

    float distance = direction.length();
    if (distance < 0.01f) return;

    float force_magnitude = G * (planet1.get_mass() * planet2.get_mass()) / (distance * distance);

    add_force(planet1, force_magnitude, direction, dt);

    Vec3 opposite_direction = direction * -1.0f;
    add_force(planet2, force_magnitude, opposite_direction, dt);
}

Planet create_orbiting_planet(float mass, Planet& sun, float distance)
{
    Klein::Math::Vec3 planet_pos = sun.get_position();
    planet_pos.x += distance;

    float orbital_speed = std::sqrt((G * sun.get_mass()) / distance);

    Klein::Math::Vec3 initial_velocity{0.0f, orbital_speed, 0.0f};

    return Planet(mass, planet_pos, initial_velocity);
}

