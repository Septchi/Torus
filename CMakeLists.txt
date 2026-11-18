cmake_minimum_required(VERSION 3.16)
project(Torus LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)
find_package(glm REQUIRED)
find_package(OpenGL REQUIRED)

file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS 
  "src/*.cpp"
  "external/glad/src/glad.c"
)

add_executable(Torus ${ENGINE_SOURCES})

add_custom_command(TARGET Torus POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:Torus>/assets
)

target_link_libraries(Torus PRIVATE
    SDL3::SDL3
    glm::glm
    OpenGL::GL
)

target_include_directories(Torus PRIVATE 
  src
  external/glad/include
)
