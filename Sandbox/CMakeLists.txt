project(KleinGame)

set(game_target KleinGame)

file(GLOB_RECURSE sandbox_sources src/*.cpp)

add_library(${game_target} SHARED ${sandbox_sources})

target_include_directories(${game_target}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/Sandbox
        ${CMAKE_SOURCE_DIR}/Runtime
        ${CMAKE_SOURCE_DIR}/Runtime/external/imgui
)

target_precompile_headers(${game_target}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/Runtime/pch.hpp
)

if (CMAKE_BUILD_TYPE MATCHES Debug)
    target_compile_options(${game_target} PRIVATE -pg)
    target_link_options(${game_target} PRIVATE -pg)
    target_compile_definitions(${game_target} PRIVATE DEBUG)
    target_compile_definitions(${game_target} PRIVATE SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_DEBUG)
endif()
