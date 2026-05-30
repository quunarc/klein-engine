#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_opengl3.h>

#include "imgui_stm.hpp"
#include "events/window_events.hpp"
#include <platform/logger.hpp>
#include <platform/filesystem.hpp>
#include <engine/engine.hpp>
#include <core/window.hpp>
#include <events/event.hpp>
#include <events/event_bus.hpp>
#include <core/time/time.hpp>
#include <fstream>

namespace Klein
{

// NOTE: These two functions need to go the files of their domain
int parseLine(char* line){
    int i = strlen(line);
    const char* p = line;
    while (*p <'0' || *p > '9') p++;
    line[i-3] = '\0';
    i = atoi(p);
    return i;
}
int get_ram_usage(){
    // NOTE: will not work for windows
    FILE* file = fopen("/proc/self/status", "r");
    int result = -1;
    char line[128];

    while (fgets(line, 128, file) != NULL){
        if (strncmp(line, "VmSize:", 7) == 0){
            result = parseLine(line);
            break;
        }
    }
    fclose(file);
    return result;
}

void ImGuiSTM::init()
{
    Engine& engine = Engine::Get();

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
    // NOTE: will not work for windows
    io.Fonts->AddFontFromFileTTF("/home/quun/.local/share/fonts/ttf/Hack-Regular.ttf", 15.0f, &config);
    // io.Fonts->AddFontFromFileTTF("../../assets/fonts/Hack-Regular.ttf", 15.0f, &config);

    ImGuiStyle& style = ImGui::GetStyle();
    style.FontScaleDpi = 1.25f;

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
    // ImGui::ShowDemoWindow();
}

void ImGuiSTM::update()
{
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
