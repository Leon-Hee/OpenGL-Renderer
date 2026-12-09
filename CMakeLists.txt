cmake_minimum_required(VERSION 3.20)

project(LeonsRenderer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 3.5 REQUIRED)
find_library(OPENGL_FRAMEWORK OpenGL REQUIRED)

add_compile_definitions(GL_SILENCE_DEPRECATION)

add_executable(
    LeonsRenderer

    # ImGui
    third_party/imgui/imgui.cpp
    third_party/imgui/imgui_draw.cpp
    third_party/imgui/imgui_tables.cpp
    third_party/imgui/imgui_widgets.cpp
    third_party/imgui/backends/imgui_impl_glfw.cpp
    third_party/imgui/backends/imgui_impl_opengl3.cpp

    # Core
    src/main.cpp
    src/Core/Application.cpp
    src/Core/Window.cpp
    src/Core/Camera.cpp

    # Renderer
    src/Renderer/Renderer.cpp
    src/Renderer/RenderQueue.cpp
    src/Renderer/RenderBatch.cpp
    src/Renderer/RenderPipeline.cpp

    # Resources
    src/Resources/VertexBuffer.cpp
    src/Resources/VertexArray.cpp
    src/Resources/VertexBufferLayout.cpp
    src/Resources/IndexBuffer.cpp
    src/Resources/Shader.cpp
    src/Resources/Texture.cpp
    src/Resources/Material.cpp
    src/Resources/Mesh.cpp

    # Graphics
    src/Graphics/Framebuffer.cpp
    src/Graphics/ScreenQuad.cpp
    src/Graphics/ShadowMap.cpp

    # Passes
    src/Passes/MainPass.cpp
    src/Passes/ShadowPass.cpp
    src/Passes/PostProcessPass.cpp
    src/Passes/TransparentPass.cpp
    src/Passes/SSAOPass.cpp
    src/Passes/FrameContext.h

    # Scene
    src/Scene/Scene.cpp
    src/Scene/Entity.cpp
    src/Scene/Light.cpp
    src/Scene/Transform.cpp

    # Debug
    src/Debug/GPUTimer.cpp

    # Editor
    src/Editor/Editor.cpp
    src/Passes/TonemapPass.cpp
    src/Core/GLInclude.h
    
)

target_include_directories(LeonsRenderer PRIVATE
    third_party/imgui
    third_party/imgui/backends
    /opt/homebrew/opt/glm/include
)

target_link_libraries(LeonsRenderer PRIVATE
    glfw
    ${OPENGL_FRAMEWORK}
)