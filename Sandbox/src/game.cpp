#include <Klein.hpp>

using namespace Klein;
using namespace Math;

GAME_BEGIN(Game)

private:

std::vector<float> vertices = {
    // positions (x, y, z)    colors (RGBA)         texture coords (u, v)
    -0.5f, -0.5f, 0.0f,       K_HEX_RGBA(0xa5f2d1), 0.0f, 0.0f,  // bottom-left
     0.5f, -0.5f, 0.0f,       K_HEX_RGBA(0x11f182), 1.0f, 0.0f,  // bottom-right
     0.5f,  0.5f, 0.0f,       K_HEX_RGBA(0xe3a6da), 1.0f, 1.0f,  // top-right
    -0.5f,  0.5f, 0.0f,       K_HEX_RGBA(0xe3a6da), 0.0f, 1.0f,  // top-left
};

float camera_posx{0.0f};
float angle_to_rotate{0.0f};

Mat4 rotater{1.0f};

std::vector<uint32_t> tri_indices = { 1, 0, 2, 2, 3, 0};

Ref<IndexBuffer> tri_ibo;
Ref<VertexArray> tri_vao;
Ref<VertexBuffer> tri_vbo;
Ref<Shader> shad;
Ref<Texture> tex;

Camera player_cam;

Engine& engine = Engine::Get();
Input& input = engine.get_input();

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
public:

void on_create() override
{
    std::cout << "Game has been created!!!\n";

    // Timer showcase : changing background colors
    std::vector<float> color_list = { 0xe5f5ab, 0xa5f2d1, 0xa0c1f2, 0xbba4e0, 0xe3a6da, 0xe09494};
    Timer& t1 = engine.get_timer_manager().create_timer(2.0f, [colors = std::move(color_list), this]() {

        static int color_index = 0;
        engine.get_window().set_bg_color() = colors[ color_index % colors.size()];
        ++color_index;

    }, TimerMode::Repeat);

    Renderer::init(Backend::OpenGL);
    player_cam = Camera::CreateOrthographic(-1.6f, 1.6f, -0.9f, 0.9f);

    //---------------------

    std::string_view vert = R"(
        #version 330 core
        layout (location = 0) in vec3 aPos; // Input vertex data from CPU
        layout (location = 1) in vec4 aColor;
        layout (location = 2) in vec2 aTexCoord;

        uniform mat4 view_proj;
        uniform mat4 rotater;

        out vec4 oColor;
        out vec2 oTexCoord;

        void main() {
            // Transform local vertex position to screen space
            gl_Position = view_proj * rotater * vec4(aPos, 1.0);
            oTexCoord = aTexCoord;
        }
    )";

    std::string_view frag = R"(
        #version 330 core
        out vec4 FragColor; // Output color to the screen

        in vec4 oColor;
        in vec2 oTexCoord;
        uniform sampler2D u_tex;

        void main() {
            FragColor = texture(u_tex, oTexCoord);
        }
    )";

    tri_vao = VertexArray::Create();
    tri_vbo = VertexBuffer::Create(vertices);
    tri_ibo = IndexBuffer::Create(tri_indices, sizeof(tri_indices) / sizeof(uint32_t));

    VertexBufferLayout tri_layout;
    tri_layout.add_element("position");
    tri_layout.add_element("color", BufferDataType::Vec4);
    tri_layout.add_element("texture", BufferDataType::Vec2);

    tri_vbo->set_layout(tri_layout);

    shad = MakeUptr<Shader>(vert, frag);

    tex = Texture::Create("assets/textures/rain_world.jpeg");

    tri_vao->set_vertex_buffer(tri_vbo);
    tri_vao->set_index_buffer(tri_ibo);

    tex->bind();
    shad->set("u_tex", 0);
}

void on_update(float dt) override
{
    if (input.is_key_pressed_once(Key::C))
        Engine::Get().get_timer_manager().get_timer(1).stop();

    // float time = sin(SDL_GetTicks() / 1000.0f);
    // std::vector<float> vtx = {-0.5f * time, -0.5f * time, 0.0f * time};
    // tri_vbo->update(0, vtx);

    angle_to_rotate += 0.005f;

    rotater = Rotate(angle_to_rotate, {1.0f, 1.0f, 1.0f});
    rotater = Scale(rotater, {1 + 0.5 * sin(angle_to_rotate), 1 + 0.5 * sin(angle_to_rotate), 1 + 0.5 * sin(angle_to_rotate)});

    move_camera(dt);

    Renderer::begin_scene(player_cam);

    shad->use();
    tex->bind();
    shad->set("rotater", rotater);
    Renderer::submit(shad, tri_vao);

    Renderer::end_scene();
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
private:

void move_camera(float dt)
{
    if (input.is_key_pressed(Key::A)) {
        camera_posx -= 0.2f * dt * 5;
    }

    if (input.is_key_pressed(Key::D)) {
        camera_posx += 0.2f * dt * 5;
    }

    player_cam.set_position({camera_posx, 0.0f, 0.0f});
}

GAME_END


REGISTER_GAME(Game)
