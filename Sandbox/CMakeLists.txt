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
        ${CMAKE_SOURCE_DIR}/Runtime
        ${CMAKE_SOURCE_DIR}/Sandbox
)

target_precompile_headers(${game_target}
    PRIVATE
        ${CMAKE_SOURCE_DIR}/Runtime/pch.hpp
)
