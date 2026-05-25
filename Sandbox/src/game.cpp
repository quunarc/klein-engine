#include <imgui.h>
#include <Klein.hpp>

using namespace Klein;
using namespace Math;

GAME_BEGIN(Game)

private:

Engine& engine = Engine::Get();
Input& input = engine.get_input();

Ref<Texture> tex;
Ref<Texture> tex2;
Ref<Texture> cot;

Ref<Camera> player_cam;

uint32_t quad_color = 0xffdd61ff;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
public:

void on_create() override
{
    std::cout << "Game has been created!!!\n";

    engine.get_window().set_bg_color() = 0x171715;
    player_cam = Camera::CreateOrthographic((float)engine.get_window().get_width() / (float)engine.get_window().get_height());

    // EventBus::Get().add_listener<WindowQuitEvent>(BIND_FN(Game::on_quit));

    tex = Texture::Create("assets/textures/rain_world.jpeg");
    tex2 = Texture::Create("assets/textures/shiina_mayuri.jpg");
    cot = Texture::Create("assets/textures/cot_hk_real.png");

    Renderer2D::set_data();
}

void on_update(float dt) override
{
    if (input.is_key_pressed_once(Key::C))
        engine.get_timer_manager().get_timer(1).stop();

    player_cam->update(dt);

    Renderer2D::begin_scene(*player_cam);

    Renderer2D::draw_quad({0.0f, 0.0f, -0.1f}, {12.39f, 7.00f}, cot);
    Renderer2D::draw_quad({0.0f, 0.0f, 0.0f}, {0.25f, 0.25f}, {K_HEX_RGBA(quad_color)});
    Renderer2D::draw_quad({2.0f, 0.0f, 0.0f}, {1.25f, 0.25f}, {K_HEX_RGBA(0x24a4ffff)});
    Renderer2D::draw_quad({2.0f, 2.0f, 0.0f}, {1.00f, 1.00f}, tex2);
    Renderer2D::draw_quad({3.0f, 2.0f, 0.0f}, {1.00f, 1.00f}, tex);

    Renderer::end_scene();
}

void on_quit(const WindowQuitEvent&)
{
    // Renderer2D::shutdown();
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

GAME_END


REGISTER_GAME(Game)
