project(KleinGame)

set(game_target KleinGame)

#---------------------------------- FILES -------------------------------------------

file(GLOB_RECURSE sandbox_sources src/*.cpp)

add_executable(${game_target} ${sandbox_sources})

target_link_libraries(${game_target}
    PRIVATE
        KleinRuntime
)

target_include_directories(${game_target}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/Sandbox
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
