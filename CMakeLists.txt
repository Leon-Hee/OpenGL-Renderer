cmake_minimum_required(VERSION 3.20)

project(LeonsRenderer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 3.5 REQUIRED)
find_library(OPENGL_FRAMEWORK OpenGL REQUIRED)

add_compile_definitions(GL_SILENCE_DEPRECATION)

add_executable(
    LeonsRenderer
    third_party/imgui/imgui.cpp
    third_party/imgui/imgui_draw.cpp
    third_party/imgui/imgui_tables.cpp
    third_party/imgui/imgui_widgets.cpp
    third_party/imgui/backends/imgui_impl_glfw.cpp
    third_party/imgui/backends/imgui_impl_opengl3.cpp
    
    src/main.cpp
    src/Core/Application.cpp
    src/Core/Window.cpp
    src/Renderer/Renderer.cpp
    src/Renderer/Resources/VertexBuffer.cpp
    src/Renderer/Resources/VertexArray.cpp
    src/Editor/Editor.cpp
    src/Scene/Scene.cpp
    src/Scene/Entity.cpp
    src/Renderer/Resources/Shader.cpp
    src/Renderer/Resources/Texture.cpp
    src/Renderer/Resources/Material.cpp
    src/Renderer/Resources/Mesh.cpp
    src/Renderer/Resources/VertexBufferLayout.cpp
    src/Renderer/Camera.cpp
    src/Renderer/Transform.cpp
    src/Renderer/Resources/IndexBuffer.cpp
    src/Renderer/RenderType.h
    src/Renderer/RenderQueue.cpp
    src/Renderer/Light.cpp
    src/Renderer/ShadowMap.cpp
    src/Renderer/ShadowPass.cpp
    src/Renderer/MainPass.cpp
    src/Renderer/DrawContext.h
    src/Renderer/Framebuffer.cpp
    src/Renderer/ScreenQuad.cpp
    src/Renderer/Passes/PostProcessPass.cpp
    src/Renderer/Passes/RenderPass.h
    src/Renderer/RenderPipeline.cpp
    src/Renderer/RenderBatch.cpp
    src/Renderer/RenderBatchType.h
    src/Renderer/Passes/TransparentPass.cpp
    src/Renderer/Passes/SSAOPass.cpp
    src/Debug/GPUTimer.cpp
    
    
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

