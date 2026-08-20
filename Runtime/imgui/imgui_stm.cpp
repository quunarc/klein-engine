#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_opengl3.h>
#include <fstream>

#include "imgui_stm.hpp"
#include "core/serialize/config.hpp"
#include "events/window_events.hpp"
#include "core/performance/sys_usage.hpp"
#include "platform/logger.hpp"
#include "engine/engine.hpp"
#include "core/window.hpp"
#include "events/event.hpp"
#include "events/event_bus.hpp"
#include "core/time/time.hpp"

namespace Klein
{

void ImGuiSTM::init()
{
    Engine& engine = Engine::Get();
    float font_size = engine.get_config().get_or("window.imgui_font_size", 15.0f);
    float font_scale = engine.get_config().get_or("window.imgui_font_scale", 1.25f);

    StopWatch imgui_start;
    // IMGUI_CHECKVERSION();
    K_INFO("[ImGui] Creating ImGui Context");
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigViewportsNoAutoMerge = true;

    ImFontConfig config;
    config.OversampleH = 3;
    config.OversampleV = 3;
    // auto font_path = FileSystem::get_absolute_path("assets/fonts/Hack-Regular.ttf").value_or("");
    // io.Fonts->AddFontFromFileTTF(font_path.c_str(), 15.0f, &config);
#ifdef K_PLATFORM_LINUX
    io.Fonts->AddFontFromFileTTF("/home/quun/.local/share/fonts/ttf/Hack-Regular.ttf", font_size, &config);
#endif
    // io.Fonts->AddFontFromFileTTF("../../assets/fonts/Hack-Regular.ttf", 15.0f, &config);

    ImGuiStyle& style = ImGui::GetStyle();
    style.FontScaleDpi = font_scale;

    // Setup Platform/Renderer backends
    K_INFO("[ImGui] Initialising OpenGL");
    ImGui_ImplSDL3_InitForOpenGL(engine.get_window().get_sdl_window_ptr(), engine.get_window().get_sdl_gl_context());
    ImGui_ImplOpenGL3_Init();

    EventBus::Get().add_listener<SDLGeneralEvent>([](const SDLGeneralEvent& e) {
            ImGui_ImplSDL3_ProcessEvent(&e.m_event);
    });
    K_INFO("ImGui initialised in {:.2f}ms", imgui_start.elapsed_time_ms());
}

void ImGuiSTM::begin()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();
    // ImGui::DockSpaceOverViewport();
    ImGui::ShowDemoWindow();
}

static void AlignTextRight(const char* text)
{
    int end_spacing = 9;
    float text_width = ImGui::CalcTextSize(text).x;
    ImGui::SameLine(ImGui::GetWindowWidth() - text_width - ImGui::GetStyle().ItemSpacing.x - end_spacing);
    ImGui::Text("%s", text);
}

namespace {

bool show_style = false;
bool no_move = false;
int window_flags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoTitleBar;

}

void ImGuiSTM::update()
{
    // NOTE: Just a test window, will be replaced later
    ImGui::Begin("Debug", nullptr, window_flags);

    if (ImGui::BeginMenuBar()) {

        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("New", "Ctrl+N")) {  }
            if (ImGui::MenuItem("Open", "Ctrl+O")) {  }
            if (ImGui::MenuItem("Close", "Escape")) { EventBus::Get().emit_queue<WindowQuitEvent>(); }

            if (ImGui::BeginMenu("Recent Projects")) {
                ImGui::MenuItem("Project1.exe");
                ImGui::EndMenu();
            }
            ImGui::EndMenu();
        }
        if (ImGui::MenuItem("Edit")) {
            ImGui::EndMenu();
        }

        AlignTextRight("Editor");

        ImGui::EndMenuBar();
    }

    ImGui::Checkbox("Show Style Editor", &show_style);
    if (show_style) {
        ImGui::Begin("Style Editor", &show_style);
        ImGui::ShowStyleEditor();
        ImGui::End();
    }
    ImGui::Checkbox("No Move", &no_move);
    if (no_move) window_flags |= ImGuiWindowFlags_NoMove;
    ImGui::Separator();
    ImGui::Text("RAM Usage: %dMB", Vitals::get_ram_usage());

    ImGui::End();

    EventBus::Get().emit(ImGuiUpdate());
}

void ImGuiSTM::end()
{
    ImGui::Render();

    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void ImGuiSTM::destroy()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();
}

}
