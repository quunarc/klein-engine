#include <Klein.hpp>
#include <core/entry.hpp>
#include <core/performance/profiler.hpp>
#include <renderer/sprite_sheet.hpp>
#include <core/component.hpp>
#include <core/components/test_component.hpp>
#include <core/game_object.hpp>

using namespace Klein;
using namespace Math;

GAME_BEGIN(Game)

private:

Engine& engine = Engine::Get();
Input& input = engine.get_input();

Ref<Texture> tex;
Ref<Texture> tex2;
Ref<Texture> cot;
Ref<Texture> quad_glow;
Ref<SpriteSheet> sheet;

Ref<Camera> player_cam;

uint32_t quad_color = 0xffdd61ff;
ImVec4 imgui_quad_color = {K_HEX_RGBA(quad_color)};

// Custom Events
NEW_EVENT(PlayerHealEvent)
{
public: PlayerHealEvent(int health) : m_health(health) {}
        int m_health;
};

Ref<GameObject> wowobject;
TestComponent text_comp;

float delta;

ProfilerDB game_profiler_db;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
public:

void on_create() override
{
    std::cout << "Game has been created!!!\n";

    EventBus::Get().add_listener<PlayerHealEvent>(BIND_FN(Game::heal_player));
    EventBus::Get().add_listener<ImGuiUpdate>(BIND_FN(Game::on_imgui));

    engine.get_window().set_bg_color() = 0x171715;
    player_cam = Camera::CreateOrthographic((float)engine.get_window().get_width() / (float)engine.get_window().get_height());

    // EventBus::Get().add_listener<WindowQuitEvent>(BIND_FN(Game::on_quit));

    tex = Texture::Create("assets/textures/rain_world.jpeg");
    tex2 = Texture::Create("assets/textures/shiina_mayuri.jpg");
    cot = Texture::Create("assets/textures/cot_hk_real.png");
    quad_glow = Texture::Create("assets/textures/circle_glow.png");
    sheet = SpriteSheet::Create("assets/textures/character_sheet.png", 32);

    wowobject = MakeRef<GameObject>();
    text_comp.name = "damn";

    auto& comp = wowobject->add_component<TestComponent>();
    comp.name = "damn";

    K_INFO("wowobject has a component with text {}", wowobject->get_component<TestComponent>().name);

    Renderer2D::set_data();
}

void on_update(float dt) override
{
    delta = dt;
    if (input.is_key_pressed_once(Key::C))
        EventBus::Get().emit_queue<PlayerHealEvent>(10);

    player_cam->update(dt);

    Renderer2D::begin_scene(*player_cam);

    // Renderer2D::draw_quad({0.0f, 0.0f, -0.1f}, {12.39f, 7.00f}, cot);
    // Renderer2D::draw_quad({0.0f, 0.0f, 0.0f}, {0.50f, 0.50f}, quad_glow);
    Renderer2D::draw_quad({1.0f * 2 * sin(SDL_GetTicks() / 1000.0f), 0.0f, 0.0f}, {1.00f , 1.00f}, {K_HEX_RGBA(quad_color)});
    Renderer2D::draw_quad({0.0f, 4.0f, 0.0f}, {1.00f, 1.00f}, {K_HEX_RGBA(0x24a4ffff)});
    Renderer2D::draw_quad({6.0f, 0.0f, 0.0f}, Radians(45.0f), {4.00f, 1.00f}, {K_HEX_RGBA(0x24a4ffff)});
    Renderer2D::draw_quad({2.0f, 2.0f, 0.0f}, Radians(SDL_GetTicks() / 100.0f), {1.00f, 1.00f}, tex2);

    Renderer2D::draw_quad({3.0f, 2.0f, 0.0f}, {1.00f, 1.00f}, sheet->at(0, 2));

    // Renderer2D::draw_quad({3.0f, 2.0f, 0.0f}, {1.00f, 1.00f}, tex);

    Renderer2D::end_scene();
}

void on_imgui(const ImGuiUpdate&)
{
    ImGui::Begin("Debug");

    ImGui::Text("Draw Calls: %d", Renderer2D::get_draw_calls());

    ImGui::Separator();
    if (ImGui::ColorEdit4("quad color", (float*)&imgui_quad_color)) {
        quad_color = [](const ImVec4& color) {
    return (uint32_t(color.x * 255) << 24) |
           (uint32_t(color.y * 255) << 16) |
           (uint32_t(color.z * 255) << 8)  |
           (uint32_t(color.w * 255));
        }(imgui_quad_color);
    }
    ImGui::Separator();

    // for (int i{0}; i < game_profiler_db.profiler_data.size(); i++) {
    //     ImGui::Text("%s : %f", game_profiler_db.profiler_data[i].name, game_profiler_db.profiler_data[i].time_ms);
    // }

    // for (int i{0}; i < EventBus::Get().get_profiler_db().profiler_data.size(); i++) {
    //     ImGui::Text("%s : %f", EventBus::Get().get_profiler_db().profiler_data[i].name, EventBus::Get().get_profiler_db().profiler_data[i].time_ms );
    //     if (i >= 40) break;
    // }

    ImGui::End();
}

int player_health{100};

void heal_player(const PlayerHealEvent& e)
{
    player_health += e.m_health;
    K_INFO("Player health: {}", player_health);
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

GAME_END


REGISTER_GAME(Game)
