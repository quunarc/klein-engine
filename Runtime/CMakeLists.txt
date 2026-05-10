project(KleinRuntime)

set(source_dir ${CMAKE_CURRENT_SOURCE_DIR})
set(engine_target KleinRuntime)

#---------------------------------- FILES -------------------------------------------

file(GLOB_RECURSE   engine_sources      ${source_dir}/*.cpp ${source_dir}/*.c)
file(GLOB_RECURSE   global_headers      ${source_dir}/global/*.hpp)

add_library(${engine_target} SHARED ${engine_sources})

target_include_directories(${engine_target}
    PUBLIC
        ${source_dir}
        ${source_dir}/include
        ${source_dir}/external
)

# ------------------------------- LIBRARIES -----------------------------------------
#
find_package(SDL3           REQUIRED)
find_package(OpenGL         REQUIRED)
find_package(spdlog         REQUIRED)
find_package(imgui CONFIG   REQUIRED)

target_link_libraries(${engine_target}
    PUBLIC
        SDL3::SDL3
        spdlog::spdlog
        OpenGL::GL
        imgui::imgui
)

# -----------------------------------------------------------------------------------

# set_target_properties(${engine_target} PROPERTIES
#     CXX_VISIBILITY_PRESET hidden
#     VISIBILITY_INLINES_HIDDEN ON
# )

option(DEBUG_TEST "Enable debug test mode" OFF)

add_compile_options(-Wno-tautological-constant-compare)

target_precompile_headers(${engine_target}
    PRIVATE
        ${source_dir}/pch.hpp
)

# target_compile_options(KleinRuntime PRIVATE -Wall -Wextra)

# ---------------------------- DEBUG SETTINGS ---------------------------------------
if(DEBUG_TEST)
    message(STATUS "${Red}Debug test mode is ON${ColourReset}")
    target_compile_definitions(${engine_target} PRIVATE DEBUG_TEST)
endif()

if (CMAKE_BUILD_TYPE MATCHES Debug)
    message(STATUS "${Red}Debug mode is ON${ColourReset}")
    target_compile_options(${engine_target} PRIVATE -pg)
    target_link_options(${engine_target} PRIVATE -pg)
    target_compile_definitions(${engine_target} PRIVATE DEBUG)
    target_compile_definitions(${engine_target} PRIVATE SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_DEBUG)
endif()
