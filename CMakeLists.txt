cmake_minimum_required(VERSION 3.16)
project(My3DEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Key change: Find the SDL3 installed on the system, no longer compiling from source
find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)

add_executable(MyEngine src/main.cpp)

# Link to the system SDL3
target_link_libraries(MyEngine PRIVATE SDL3::SDL3)
