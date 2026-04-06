cmake_minimum_required(VERSION 3.29)
project(TinyGameEngine)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

# ── Assimp (FetchContent) ────────────────────────────────────────
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "")
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "")
set(ASSIMP_INSTALL OFF CACHE BOOL "")
set(ASSIMP_BUILD_ZLIB OFF CACHE BOOL "")
set(ASSIMP_BUILD_DRACO OFF CACHE BOOL "")
set(ASSIMP_BUILD_SAMPLES OFF CACHE BOOL "")
set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG v5.4.3
)
FetchContent_MakeAvailable(assimp)

# ── Source files ─────────────────────────────────────────────────
set(SOURCES
    main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/glad.c
    # ── core ────────────────────────────────────────────────────
    src/core/Window.cpp
    src/core/Input.cpp
    src/core/ResourceManager.cpp
    # ── render ──────────────────────────────────────────────────
    src/render/Shader.cpp
    src/render/VAO.cpp
    src/render/VBO.cpp
    src/render/EBO.cpp
    src/render/Texture.cpp
    src/render/Mesh.cpp
    src/render/ShadowMap.cpp
    src/render/PostProcessor.cpp
    src/render/PBRMaterial.cpp
    src/render/PBRTextureMaterial.cpp
    src/render/Renderer.cpp
    # ── scene ───────────────────────────────────────────────────
    src/scene/Scene.cpp
    src/scene/Camera.cpp
    src/scene/Drawable.cpp
    src/scene/Light.cpp
    src/scene/Grid.cpp
    src/scene/Skybox.cpp
    src/scene/Cube.cpp
    src/scene/LitCube.cpp
    src/scene/PBRCube.cpp
    src/scene/LampCube.cpp
    src/scene/PBRSphere.cpp
    src/scene/Model.cpp
    src/scene/ModelInstance.cpp
    src/scene/PBRModelInstance.cpp
    src/scene/SkinnedModel.cpp
    # ── ui ──────────────────────────────────────────────────────
    src/ui/DebugUI.cpp
    # ── ImGui (vendored) ────────────────────────────────────────
    ${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/include/imgui/imgui.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/include/imgui/imgui_draw.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/include/imgui/imgui_tables.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/include/imgui/imgui_widgets.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/include/imgui/imgui_impl_glfw.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/include/imgui/imgui_impl_opengl3.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/include/imgui/ImGuizmo.cpp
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
    "${CMAKE_CURRENT_SOURCE_DIR}/Dependencies/include/imgui"
)

# Silence macOS OpenGL deprecation warnings; prevent GLFW from including system GL.
# Tell the ImGui OpenGL3 backend to use our existing glad loader.
target_compile_definitions(TinyGameEngine PRIVATE
    GL_SILENCE_DEPRECATION
    GLFW_INCLUDE_NONE
    IMGUI_IMPL_OPENGL_LOADER_GLAD
)

target_link_libraries(TinyGameEngine
    glfw
    assimp::assimp
    "-framework OpenGL"
    "-framework Cocoa"
    "-framework IOKit"
    "-framework CoreVideo"
    "-framework CoreFoundation"
)

# ── Copy shaders to build directory (post-build so new files are picked up) ──
add_custom_command(TARGET TinyGameEngine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
        "$<TARGET_FILE_DIR:TinyGameEngine>/shaders"
)

# ── Copy assets to build directory (post-build so models can be found) ──
add_custom_command(TARGET TinyGameEngine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "$<TARGET_FILE_DIR:TinyGameEngine>/assets"
)
