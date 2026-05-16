#include <Klein.hpp>

#include "renderer/debug.hpp"
#include "renderer/buffer.hpp"
#include "renderer/renderer.hpp"
#include "renderer/camera.hpp"
#include <core/math/math.hpp>
#include <core/math/math_io.hpp>

using namespace Klein;

using namespace Math;

GAME_BEGIN(Game)

// std::vector<Vertex> vertices = {
//     {{-0.5f, -0.5f, 0.0f}}, // 0: Bottom-left
//     {{ 0.5f, -0.5f, 0.0f}}, // 1: Bottom-right
//     {{-0.5f,  0.5f, 0.0f}}, // 2: Top-left
//     // {{ 0.5f,  0.5f, 0.0f}}  // 3: Top-right
// };
//
std::vector<float> vertices = {
    -0.5f, -0.5f, 0.0f, K_HEX_RGBA(0xa5f2d1),
     0.5f, -0.5f, 0.0f, K_HEX_RGBA(0x11f182),
    -0.5f,  0.5f, 0.0f, K_HEX_RGBA(0xe3a6da),
};

std::vector<uint32_t> tri_indices = { 1, 0, 2};

std::shared_ptr<IndexBuffer> tri_ibo;
std::shared_ptr<VertexArray> tri_vao;
std::shared_ptr<VertexBuffer> tri_vbo;
std::unique_ptr<Shader> shad;

Camera player_cam;

void on_create() override
{
    Engine& engine = Engine::Get();
    std::cout << "Game has been created!!!\n";

    // Timer showcase : changing background colors
    std::vector<uint32_t> color_list = { 0xe5f5ab, 0xa5f2d1, 0xa0c1f2, 0xbba4e0, 0xe3a6da, 0xe09494};
    Timer& t1 = engine.get_timer_manager().create_timer(2.0f, [colors = std::move(color_list), &engine]() {

        static int color_index = 0;
        engine.get_window().set_bg_color() = colors[ color_index % colors.size()];
        ++color_index;

    }, TimerMode::Repeat);

    Renderer::init();
    player_cam = Camera::CreateOrthographic(-1.6f, 1.6f, -0.9f, 0.9f);

    //---------------------

    std::string_view vert = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos; // Input vertex data from CPU
        layout (location = 1) in vec4 aColor;

        uniform mat4 view_proj;

        out vec4 oColor;

        void main() {
            // Transform local vertex position to screen space
            gl_Position = view_proj * vec4(aPos, 1.0);
            oColor = aColor;
        }
    )";

    std::string_view frag = R"(
        #version 330 core
        out vec4 FragColor; // Output color to the screen

        in vec4 oColor;

        void main() {
            // Output a simple solid red color (RGBA)
            // FragColor = vec4(0.7, 0.3, 0.3, 1.0);
            FragColor = oColor;
        }
    )";

    std::cout << player_cam.get_view_x_proj()[3][1] << std::endl;

    tri_vao = std::make_shared<VertexArray>();
    tri_vbo = std::make_shared<VertexBuffer>(vertices);
    tri_ibo = std::make_shared<IndexBuffer>(tri_indices, sizeof(tri_indices) / sizeof(uint32_t));

    VertexBufferLayout tri_layout;
    tri_layout.add_element("position");
    tri_layout.add_element("color", BufferDataType::Vec4);

    tri_vbo->set_layout(tri_layout);

    shad = std::make_unique<Shader>(vert, frag);

    tri_vao->set_vertex_buffer(tri_vbo);
    tri_vao->set_index_buffer(tri_ibo);
}

float posx{0.0f};

void on_update(float dt) override
{
    if (Engine::Get().get_input().is_key_pressed_once(Key::C))
        Engine::Get().get_timer_manager().get_timer(1).stop();

    float time = sin(SDL_GetTicks() / 1000.0f);
    std::vector<float> vtx = {-0.5f * time, -0.5f * time, 0.0f * time};
    tri_vbo->update(0, vtx);

    if (Engine::Get().get_input().is_key_pressed(Key::A)) {
        posx -= 0.2f * dt * 5;
    }

    if (Engine::Get().get_input().is_key_pressed(Key::D)) {
        posx += 0.2f * dt * 5;
    }

    player_cam.set_position({posx, 0.0f, 0.0f});

    shad->use();
    shad->set("view_proj", player_cam.get_view_x_proj());
    Renderer::submit(tri_vao);
}

GAME_END

REGISTER_GAME(Game)
