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

# ---------------------------- PROGRAM DETECTION -----------------------------------
#
find_program(MOLD_EXECUTABLE mold)

# Use the mold linker
if(MOLD_EXECUTABLE)
    set(CMAKE_LINKER_TYPE "MOLD")
    message(STATUS "Using the mold linker.")
else()
    message(STATUS "mold linker not found, using default linker.")
endif()

find_program(CCACHE_EXECUTABLE ccache)
if(CCACHE_EXECUTABLE)
    foreach(LANG C CXX)
        if(NOT DEFINED CMAKE_${LANG}_COMPILER_LAUNCHER AND NOT CMAKE_${LANG}_COMPILER MATCHES ".*/ccache")
            message(STATUS "Enabling ccache for ${LANG}")
            set(CMAKE_${LANG}_COMPILER_LAUNCHER ${CCACHE_EXECUTABLE} CACHE STRING "Compiler launcher" FORCE)
        endif()
    endforeach()
endif()

# -----------------------------------------------------------------------------------

add_subdirectory(Runtime)
add_subdirectory(Sandbox)
