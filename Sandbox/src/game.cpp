#include <Klein.hpp>
#include <glad.h>

using namespace Klein;


GAME_BEGIN(Game)

void on_create() override
{
    Engine& engine = Engine::Get();
    std::cout << "Game has been created!!!\n";

    // Timer showcase : changing background colors
    std::vector<uint32_t> color_list = { 0xe5f5ab, 0xa5f2d1, 0xa0c1f2, 0xbba4e0, 0xe3a6da, 0xe09494};
    Timer& a1 = engine.get_timer_manager().create_timer(2.0f, [colors = std::move(color_list), &engine]() {

        static int color_index = 0;
        engine.get_window().set_bg_color() = colors[ color_index % colors.size()];
        ++color_index;

    }, TimerMode::Repeat);

    Config game_conf("game_conf.toml");
    base_size = game_conf.get_or("player.size", 1);

    player.vel.x = game_conf.get_or("player.vel_x", 80);
    player.vel.y = game_conf.get_or("player.vel_y", 80);
    player.health = game_conf.get_or("player.health", 100);

    enemy.vel.x = game_conf.get_or("enemy.vel_x", 10);
    enemy.vel.y = game_conf.get_or("enemy.vel_y", 10);
    enemy.health = game_conf.get_or("enemy.health", 100);

    make_shaders();
    gen_buffers();
}

void on_update(float dt) override
{
    handle_input(Engine::Get(), dt);

    float distance = glm::length(player.pos - enemy.pos);

    // collision check
    if (distance <= 0.2f) {
        Math::Vec2 diff = player.pos - enemy.pos;
        float dist_sq = glm::length(diff) * glm::length(diff);
        float dist = glm::sqrt(dist_sq);

        Math::Vec2 collision_normal;

        if (dist > 0.0001f) {
            collision_normal = diff / dist;
        } else {
            collision_normal = Math::Vec2(0.0f, 1.0f);
        }

        float bounce_strength = 2.0f;

        enemy.pos -= collision_normal * (bounce_strength * dt);

        player.health -= 1;
        K_INFO("player health: {}", player.health);

        if (player.health <= 0) {
            K_INFO("Player died! GAME OVER");
            EventBus::Get().emit(WindowQuitEvent{});
        }
    }

    move();
    draw_scene();
}

private:

struct Object
{
    Math::Vec2 pos;
    Math::Vec2 vel;
    int health;
};

Object player;
Object enemy;

void make_shaders()
{
    std::string_view vert = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos; // Position attribute
        uniform vec2 offset;
        uniform float scale;

        void main() {
            // Set position, 1.0 for w-component
            gl_Position = vec4(aPos.x * scale + offset.x, aPos.y * scale + offset.y, aPos.z, 1.0f);
        }
    )";

    std::string_view e_vert = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos; // Position attribute
        uniform vec2 offset;
        uniform float scale;

        void main() {
            // Set position, 1.0 for w-component
            gl_Position = vec4(aPos.x * scale + offset.x, aPos.y * scale + offset.y, aPos.z, 1.0f);
        }
    )";


    std::string_view frag = R"(
        #version 330 core
        out vec4 FragColor; // Output color

        void main() {
            // Set color to white
            FragColor = vec4(1.0f, 0.8f, 0.2f, 1.0f);
        }
    )";

    std::string_view e_frag = R"(
        #version 330 core
        out vec4 FragColor; // Output color

        void main() {
            // Set color to white
            FragColor = vec4(0.8f, 0.4f, 0.8f, 1.0f);
        }
    )";

    shad1 = std::make_unique<Shader>(vert, frag);
    shad2 = std::make_unique<Shader>(e_vert, e_frag);
}

void gen_buffers()
{
    // player
    glGenVertexArrays(1, &p_vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(p_vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangle_data), triangle_data.data(), GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // enemy
    glGenVertexArrays(1, &e_vao);
    glBindVertexArray(e_vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangle_data), triangle_data.data(), GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}

void handle_input(Engine& engine, float dt)
{
    if (engine.get_input().is_key_pressed_once(Key::C)) {
        engine.get_timer_manager().get_timer(1).stop();
    }

    if (engine.get_input().is_key_pressed(Key::W)) player.pos.y += 0.01f * dt * player.vel.y;
    if (engine.get_input().is_key_pressed(Key::A)) player.pos.x -= 0.01f * dt * player.vel.x;
    if (engine.get_input().is_key_pressed(Key::S)) player.pos.y -= 0.01f * dt * player.vel.y;
    if (engine.get_input().is_key_pressed(Key::D)) player.pos.x += 0.01f * dt * player.vel.x;

    Math::Vec2 dir(player.pos - enemy.pos);

    enemy.pos.x += dir.x * dt * enemy.vel.x;
    enemy.pos.y += dir.y * dt * enemy.vel.y;

    if (engine.get_input().is_key_pressed_once(Key::P)) {
        K_INFO("Player: ({},{})", player.pos.x, player.pos.y);
        K_INFO("Enemy: ({},{})", enemy.pos.x, enemy.pos.y);
        K_INFO("Distance: {}", glm::length(player.pos - enemy.pos));
        K_INFO("-----------------------------");
    }
}

void move()
{
    shad1->use();
    int scale_loc_p = glGetUniformLocation(shad1->get_id(), "scale");
    glUniform1f(scale_loc_p, base_size);

    int offset_loc_p = glGetUniformLocation(shad1->get_id(), "offset");
    glUniform2f(offset_loc_p, player.pos.x, player.pos.y);

    shad2->use();
    int scale_loc_e = glGetUniformLocation(shad2->get_id(), "scale");
    glUniform1f(scale_loc_e, base_size);

    int offset_loc_e = glGetUniformLocation(shad2->get_id(), "offset");
    glUniform2f(offset_loc_e, enemy.pos.x, enemy.pos.y);
}

void draw_scene()
{
    // Draw player
    glBindVertexArray(p_vao);
    shad1->use();
    glDrawArrays(GL_TRIANGLES, 0, 3);

    // Draw Enemy
    glBindVertexArray(e_vao);
    shad2->use();
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

private:
// player, enemy : vaos and vbo
uint32_t p_vao, e_vao, vbo;

std::unique_ptr<Shader> shad1;
std::unique_ptr<Shader> shad2;

// data to display a triangle
std::vector<float> triangle_data = {
    0.0f,  0.1f,   // top
    -0.1f, -0.1f,   // bottom left
    0.1f, -0.1f,   // bottom right
};

float base_size{0.0f};

GAME_END

REGISTER_GAME(Game)
