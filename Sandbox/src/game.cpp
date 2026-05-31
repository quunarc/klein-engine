#include <Klein.hpp>
#include <core/entry.hpp>
#include "planet.hpp"

using namespace Klein;
using namespace Math;

GAME_BEGIN(Game)

private:

Engine& engine = Engine::Get();
Input& input = engine.get_input();

Ref<Texture> mars_tex;
Ref<Texture> earth_tex;
Ref<Texture> starry_tex;
Ref<Camera> player_cam;

float sim_speed = 50.0f;
bool stop_sim = false;

// Game variables and constants
Planet Earth{50.0f, {0.0f, 0.0f, 0.0f}, {0.0f, 2.0f, 0.0f} };
Planet Mars{50.0f, {2.0f, 0.0f, 0.0f}, {0.0f, -2.0f, 0.0f} };
// Planet Mars = create_orbiting_planet(1.0f, Earth, 1.0f);
float earth_force = 0.0f;
float mars_force = 0.0f;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
public:

void on_create() override
{
    EventBus::Get().add_listener<ImGuiUpdate>(BIND_FN(Game::on_imgui));
    engine.get_window().set_bg_color() = 0x171715;
    player_cam = Camera::CreateOrthographic((float)engine.get_window().get_width() / (float)engine.get_window().get_height());
    player_cam->set_position({1.0f, 0.0f, 0.0f});
    player_cam->set_zoom(0.33f);
    mars_tex = Texture::Create("assets/textures/mars.png");
    earth_tex = Texture::Create("assets/textures/earth.png");
    starry_tex = Texture::Create("assets/textures/star_bg.jpg");
    Renderer2D::set_data();
}

void on_update(float dt) override
{
    player_cam->update(dt);

    Renderer2D::begin_scene(*player_cam);
    Renderer2D::draw_quad(Mars.get_position(), {0.40f, 0.40f}, mars_tex);
    Renderer2D::draw_quad(Earth.get_position(), {0.50f, 0.50f}, earth_tex);
    Renderer::end_scene();

    // ----------------- logic ------------------------

    if (!stop_sim)
    {

    add_gravity(Earth, Mars, dt / 1000.0f * sim_speed);

    }
}

void on_imgui(const ImGuiUpdate&)
{
    ImGui::Begin("Simulation");

    ImGui::Checkbox("Stop Simulation", &stop_sim);
    ImGui::SliderFloat("Simulation speed", &sim_speed, 1.0f, 200.0f);
    ImGui::SliderFloat("Earth Mass", &Earth.set_mass(), 0.1f, 200.0f);
    ImGui::SliderFloat("Mars Mass", &Mars.set_mass(), 0.1f, 200.0f);

    ImGui::End();
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


GAME_END


REGISTER_GAME(Game)
