cmake_minimum_required(VERSION 3.16)
project(InfinityTrain LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(glfw3 3.4 REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm REQUIRED)

add_executable(InfinityTrain
    src/main.cpp
    src/effects/Fog.cpp
    src/effects/Lighting.cpp
    src/effects/PostProcessing.cpp
    src/graphics/FullscreenQuad.cpp
    src/graphics/GpuMesh.cpp
    src/graphics/Renderer.cpp
    src/graphics/Shader.cpp
    src/graphics/TextureGenerator.cpp
    src/procedural/MaterialGenerator.cpp
    src/procedural/MeshGenerator.cpp
    src/procedural/NoiseGenerator.cpp
    src/procedural/PrimitiveGenerator.cpp
    src/scene/HandStraps.cpp
    src/scene/Seats.cpp
    src/scene/Train.cpp
    src/scene/Tunnel.cpp
    src/scene/Windows.cpp
)

target_include_directories(InfinityTrain PRIVATE include)

target_link_libraries(InfinityTrain PRIVATE
    OpenGL::GL
    glfw
    GLEW::GLEW
    glm::glm
)

target_compile_definitions(InfinityTrain PRIVATE
    SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/shaders"
)

if(MSVC)
    target_compile_options(InfinityTrain PRIVATE /W4)
else()
    target_compile_options(InfinityTrain PRIVATE -Wall -Wextra -Wpedantic)
endif()