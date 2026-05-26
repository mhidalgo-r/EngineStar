cmake_minimum_required(VERSION 3.20)
project(EngineStar)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# vcpkg toolchain se pasa en CLI, no hardcodear aquí

find_package(SDL2 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(GLEW REQUIRED)

add_executable(EngineStar
    src/main.cpp
    src/core/Application.cpp
    src/core/InputManager.cpp
    src/core/Camera.cpp
    src/core/Renderer.cpp
    src/core/Shader.cpp
)

target_include_directories(EngineStar PRIVATE
    src
)

target_link_libraries(EngineStar PRIVATE
    SDL2::SDL2
    SDL2::SDL2main
    glm::glm
    GLEW::GLEW
    "-framework OpenGL"
)