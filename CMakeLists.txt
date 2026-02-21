cmake_minimum_required(VERSION 3.15)
project(main)
set(CMAKE_CXX_STANDARD 20)

string(ASCII 27 Esc)
set(Red         "${Esc}[31m")
set(Green       "${Esc}[32m")
set(Yellow      "${Esc}[33m")
set(Blue        "${Esc}[34m")
set(ColourReset "${Esc}[m")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(source_dir src)

find_program(MOLD_EXECUTABLE mold)

# Use the mold linker
if(MOLD_EXECUTABLE)
    # Use the new (CMake 3.29+) CMAKE_LINKER_TYPE variable
    set(CMAKE_LINKER_TYPE "MOLD")
    message(STATUS "Using the mold linker.")
else()
    message(STATUS "mold linker not found, using default linker.")
endif()
#-------------------------------------------------------------------


file(GLOB_RECURSE sources ${source_dir}/*.cpp ${source_dir}/*.c ${source_dir}/*.h)
file(GLOB_RECURSE global_headers ${source_dir}/global/*.hpp)

add_executable(main ${sources})
target_include_directories(main PRIVATE ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}src/include)

# Enable for SDL3
find_package(SDL3 REQUIRED)
target_link_libraries(main PRIVATE SDL3::SDL3)
#
find_package(OpenGL REQUIRED)

find_package(spdlog REQUIRED)
target_link_libraries(main PRIVATE spdlog::spdlog)

option(DEBUG_TEST "Enable debug test mode" OFF)
add_compile_options(-Wno-tautological-constant-compare)
target_compile_options(main PRIVATE
    -include ${global_headers}
)

target_precompile_headers(main PRIVATE ${CMAKE_SOURCE_DIR}/src/pch.hpp)

if(DEBUG_TEST)
    message(STATUS "${Red}Debug test mode is ON${ColourReset}")
    target_compile_definitions(main PRIVATE DEBUG_TEST)
endif()

if (CMAKE_BUILD_TYPE MATCHES Debug)
    message(STATUS "${Red}Debug mode is ON${ColourReset}")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -pg")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -pg")
    target_compile_definitions(main PRIVATE DEBUG)
endif()
