#include <Klein.hpp>
#include <glad.h>

#include "renderer/buffer.hpp"
#include "renderer/debug.hpp"
#include "renderer/renderer.hpp"
#include <core/math/math.hpp>

using namespace Klein;

using namespace Math;

GAME_BEGIN(Game)

std::vector<Vertex> vertices = {
    {{-0.5f, -0.5f, 0.0f}}, // 0: Bottom-left
    {{ 0.5f, -0.5f, 0.0f}}, // 1: Bottom-right
    {{-0.5f,  0.5f, 0.0f}}, // 2: Top-left
    {{ 0.5f,  0.5f, 0.0f}}  // 3: Top-right
};

VertexArray tri_vao;
std::shared_ptr<VertexBuffer> tri_vbo;
std::unique_ptr<Shader> shad;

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

    //---------------------

    std::string_view vert = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos; // Input vertex data from CPU

        void main() {
            // Transform local vertex position to screen space
            gl_Position = vec4(aPos, 1.0);
        }
    )";

    std::string_view frag = R"(
        #version 330 core
        out vec4 FragColor; // Output color to the screen

        void main() {
            // Output a simple solid red color (RGBA)
            FragColor = vec4(0.7, 0.3, 0.3, 1.0);
        }
    )";

    tri_vbo = std::make_shared<VertexBuffer>(vertices);
    VertexBufferLayout tri_layout;
    tri_layout.add_element("position");

    tri_vbo->set_layout(tri_layout);

    shad = std::make_unique<Shader>(vert, frag);

    tri_vao.set_vertex_buffer(tri_vbo);
}

void on_update(float dt) override
{
    if (Engine::Get().get_input().is_key_pressed_once(Key::C))
        Engine::Get().get_timer_manager().get_timer(1).stop();

    float time = sin(SDL_GetTicks() / 1000.0f);
    std::vector<float> vtx = {-0.5f * time, -0.5f * time, 0.0f * time};
    tri_vbo->update(0, vtx);

    shad->use();
    tri_vao.bind();
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

GAME_END

REGISTER_GAME(Game)
