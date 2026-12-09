
cmake_minimum_required(VERSION 3.20)

project(LeonsRenderer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_definitions(GL_SILENCE_DEPRECATION)

# ==================================================
# Platform Configuration
# ==================================================

if(APPLE)

    message(STATUS "Platform: macOS")

    find_library(OPENGL_FRAMEWORK OpenGL REQUIRED)

    set(GLFW_INCLUDE_DIR
        ${CMAKE_SOURCE_DIR}/library/glfw-3.5.1.bin.MACOS/include
    )

    set(GLFW_LIBRARY
        ${CMAKE_SOURCE_DIR}/library/glfw-3.5.1.bin.MACOS/lib-universal/libglfw.3.dylib
    )

elseif(WIN32)

    message(STATUS "Platform: Windows")

    set(GLFW_INCLUDE_DIR
        ${CMAKE_SOURCE_DIR}/library/glfw-3.5.1.bin.WIN64/include
    )

    set(GLFW_LIBRARY
        ${CMAKE_SOURCE_DIR}/library/glfw-3.5.1.bin.WIN64/lib-vc2022/glfw3.lib
    )


endif()

# ==================================================
# Third Party
# ==================================================

set(GLM_INCLUDE_DIR
    ${CMAKE_SOURCE_DIR}/library/glm
)

set(GLAD_INCLUDE_DIR
    ${CMAKE_SOURCE_DIR}/library/glad/include
)

set(IMGUI_DIR
    ${CMAKE_SOURCE_DIR}/third_party/imgui
)

# ==================================================
# Executable
# ==================================================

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
    src/Passes/TonemapPass.cpp

    # Scene
    src/Scene/Scene.cpp
    src/Scene/Entity.cpp
    src/Scene/Light.cpp
    src/Scene/Transform.cpp

    # Debug
    src/Debug/GPUTimer.cpp

    # Editor
    src/Editor/Editor.cpp

    # Windows GLAD
    $<$<PLATFORM_ID:Windows>:library/glad/src/gl.c>
)

# ==================================================
# Include Directories
# ==================================================

target_include_directories(LeonsRenderer PRIVATE

    ${GLFW_INCLUDE_DIR}
    ${GLM_INCLUDE_DIR}
    ${GLAD_INCLUDE_DIR}

    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

# ==================================================
# Link Libraries
# ==================================================

if(APPLE)

    target_link_libraries(LeonsRenderer PRIVATE
        ${GLFW_LIBRARY}
        ${OPENGL_FRAMEWORK}
    )

elseif(WIN32)

    target_link_libraries(LeonsRenderer PRIVATE
        ${GLFW_LIBRARY}
        opengl32
    )

endif()

if(WIN32)
    add_custom_command(TARGET LeonsRenderer POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/library/glfw-3.5.1.bin.WIN64/lib-vc2022/glfw3.dll"
        "$<TARGET_FILE_DIR:LeonsRenderer>"
    )
endif()