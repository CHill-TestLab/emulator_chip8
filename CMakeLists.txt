cmake_minimum_required (VERSION 3.15)

# Setup Project
project (Chip8_Emulator)


if(not CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

find_package(SDL2 REQUIRED)

add_library(core
    src/opcodes.cpp
    )

# Compile and link C++ files to .exe
add_executable(Chip8 src/opcodes.cpp src/chip8_display.cpp)


