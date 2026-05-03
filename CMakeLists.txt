cmake_minimum_required(VERSION 3.15)
project(Klein)
set(CMAKE_CXX_STANDARD 20)

string(ASCII 27 Esc)
set(Red         "${Esc}[31m")
set(Green       "${Esc}[32m")
set(Yellow      "${Esc}[33m")
set(Blue        "${Esc}[34m")
set(ColourReset "${Esc}[m")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(source_dir src)

# ---------------------------- PROGRAM DETECTION -----------------------------------
#
find_program(MOLD_EXECUTABLE mold)

# Use the mold linker
if(MOLD_EXECUTABLE)
    # Use the new (CMake 3.29+) CMAKE_LINKER_TYPE variable
    set(CMAKE_LINKER_TYPE "MOLD")
    message(STATUS "Using the mold linker.")
else()
    message(STATUS "mold linker not found, using default linker.")
endif()

find_program(CCACHE_EXECUTABLE ccache)
if(CCACHE_EXECUTABLE)
    foreach(LANG C CXX)
        # Check if a launcher hasn't already been set or if the compiler itself is not ccache
        if(NOT DEFINED CMAKE_${LANG}_COMPILER_LAUNCHER AND NOT CMAKE_${LANG}_COMPILER MATCHES ".*/ccache")
            message(STATUS "Enabling ccache for ${LANG}")
            set(CMAKE_${LANG}_COMPILER_LAUNCHER ${CCACHE_EXECUTABLE} CACHE STRING "Compiler launcher" FORCE)
        endif()
    endforeach()
endif()

#---------------------------------- FILES -------------------------------------------

file(GLOB_RECURSE   engine_sources          ${source_dir}/*.cpp ${source_dir}/*.c)
file(GLOB_RECURSE   sandbox_sources         Sandbox/*.cpp)
list(REMOVE_ITEM    engine_sources          ${sandbox_sources})
file(GLOB_RECURSE   global_headers          ${source_dir}/global/*.hpp)

add_library(KleinEngine SHARED ${engine_sources})
add_executable(Klein ${sandbox_sources})

target_include_directories(KleinEngine PUBLIC ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}src/include ${CMAKE_SOURCE_DIR}src/external)
target_include_directories(Klein PUBLIC ${CMAKE_SOURCE_DIR})

# ------------------------------- LIBRARIES -----------------------------------------
#
find_package(SDL3       REQUIRED)
find_package(OpenGL     REQUIRED)
find_package(spdlog     REQUIRED)

target_link_libraries(KleinEngine PUBLIC
    SDL3::SDL3
    spdlog::spdlog
    OpenGL::GL
)

target_link_libraries(Klein PRIVATE KleinEngine)

# -----------------------------------------------------------------------------------

# set_target_properties(KleinEngine PROPERTIES
#     CXX_VISIBILITY_PRESET hidden
#     VISIBILITY_INLINES_HIDDEN ON
# )

option(DEBUG_TEST "Enable debug test mode" OFF)
add_compile_options(-Wno-tautological-constant-compare)
target_compile_options(KleinEngine PRIVATE
    -include ${global_headers}
)

target_precompile_headers(KleinEngine PRIVATE ${CMAKE_SOURCE_DIR}/src/pch.hpp)
target_precompile_headers(Klein PRIVATE ${CMAKE_SOURCE_DIR}/src/pch.hpp)

# ---------------------------- DEBUG SETTINGS ---------------------------------------
if(DEBUG_TEST)
    message(STATUS "${Red}Debug test mode is ON${ColourReset}")
    target_compile_definitions(KleinEngine PRIVATE DEBUG_TEST)
endif()

if (CMAKE_BUILD_TYPE MATCHES Debug)
    message(STATUS "${Red}Debug mode is ON${ColourReset}")
    target_compile_options(KleinEngine PRIVATE -pg)
    target_link_options(KleinEngine PRIVATE -pg)
    target_compile_definitions(KleinEngine PRIVATE DEBUG)
    target_compile_definitions(KleinEngine PRIVATE SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_DEBUG)
endif()
