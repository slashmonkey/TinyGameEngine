cmake_minimum_required(VERSION 3.29)
project(TinyGameEngine)

set(CMAKE_CXX_STANDARD 20)

# ── Source files ─────────────────────────────────────────────────
set(SOURCES
    main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/glad.c
    src/Window.cpp
    src/Shader.cpp
    src/Camera.cpp
    src/VAO.cpp
    src/VBO.cpp
    src/Mesh.cpp
    src/Cube.cpp
    src/LitCube.cpp
    src/Light.cpp
    src/Drawable.cpp
    src/World.cpp
    src/ResourceManager.cpp
    src/Grid.cpp
    src/Input.cpp
)

# ── GLFW (static library) ───────────────────────────────────────
add_library(glfw STATIC IMPORTED)
set_target_properties(glfw PROPERTIES
    IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/lib/libglfw3.a"
)

# ── Executable ───────────────────────────────────────────────────
add_executable(TinyGameEngine ${SOURCES})

target_include_directories(TinyGameEngine PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/include"
)

# Silence macOS OpenGL deprecation warnings; prevent GLFW from including system GL
target_compile_definitions(TinyGameEngine PRIVATE
    GL_SILENCE_DEPRECATION
    GLFW_INCLUDE_NONE
)

target_link_libraries(TinyGameEngine
    glfw
    "-framework OpenGL"
    "-framework Cocoa"
    "-framework IOKit"
    "-framework CoreVideo"
    "-framework CoreFoundation"
)

# ── Copy shaders to build directory ─────────────────────────────
file(GLOB SHADER_FILES "${CMAKE_CURRENT_SOURCE_DIR}/shaders/*")
file(COPY ${SHADER_FILES} DESTINATION "${CMAKE_CURRENT_BINARY_DIR}/shaders")
