cmake_minimum_required(VERSION 3.20)

project(LeonsRenderer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ==================================================
# Build Type
# ==================================================
# 没指定时默认 RelWithDebInfo：带优化，同时保留调试符号（lldb 能看到行号）
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

# ==================================================
# Global Definitions
# ==================================================
add_compile_definitions(
    GL_SILENCE_DEPRECATION      # macOS: 屏蔽 OpenGL 弃用警告
    GLFW_INCLUDE_NONE           # GLFW 不再自己包含 GL 头文件，统一由 GLInclude.h 负责
    GLM_ENABLE_EXPERIMENTAL     # 启用 glm/gtx 扩展
)

# ==================================================
# Platform Configuration
# ==================================================
if(APPLE)

    message(STATUS "Platform: macOS")
    add_compile_definitions(PLATFORM_MACOS)

    find_library(OPENGL_FRAMEWORK OpenGL REQUIRED)

    set(GLFW_INCLUDE_DIR
        ${CMAKE_SOURCE_DIR}/library/glfw-3.5.1.bin.MACOS/include
    )

    set(GLFW_LIBRARY
        ${CMAKE_SOURCE_DIR}/library/glfw-3.5.1.bin.MACOS/lib-universal/libglfw.3.dylib
    )

elseif(WIN32)

    message(STATUS "Platform: Windows")
    add_compile_definitions(PLATFORM_WINDOWS)

    set(GLFW_INCLUDE_DIR
        ${CMAKE_SOURCE_DIR}/library/glfw-3.5.1.bin.WIN64/include
    )

    set(GLFW_LIBRARY
        ${CMAKE_SOURCE_DIR}/library/glfw-3.5.1.bin.WIN64/lib-vc2022/glfw3.lib
    )

    set(GLAD_INCLUDE_DIR
        ${CMAKE_SOURCE_DIR}/library/glad/include
    )

else()
    message(FATAL_ERROR "Unsupported platform")
endif()

# ==================================================
# Third Party
# ==================================================
set(GLM_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/library/glm)
set(IMGUI_DIR       ${CMAKE_SOURCE_DIR}/third_party/imgui)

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
    src/Resources/CubeMesh.cpp

    # Graphics
    src/Graphics/Framebuffer.cpp
    src/Graphics/ScreenQuad.cpp
    src/Graphics/ShadowMap.cpp
    src/Graphics/EnvironmentMap.cpp
    src/Graphics/HDRTexture.cpp

    # Passes
    src/Passes/MainPass.cpp
    src/Passes/ShadowPass.cpp
    src/Passes/PostProcessPass.cpp
    src/Passes/TransparentPass.cpp
    src/Passes/SSAOPass.cpp
    src/Passes/TonemapPass.cpp
    src/Passes/SkyPass.cpp

    # Scene
    src/Scene/Scene.cpp
    src/Scene/Entity.cpp
    src/Scene/Light.cpp
    src/Scene/Transform.cpp

    # Debug
    src/Debug/GPUTimer.cpp

    # Editor
    src/Editor/Editor.cpp
    src/Resources/ShaderLibrary.h
    third_party/tinyobjloader.h
    src/Resources/Model.cpp
    src/Scene/SceneState.h
    
    
    
    
)

# Windows 才需要编译 glad 的源文件
if(WIN32)
    target_sources(LeonsRenderer PRIVATE library/glad/src/gl.c)
endif()

# ==================================================
# Include Directories
# ==================================================
target_include_directories(LeonsRenderer PRIVATE
    ${GLFW_INCLUDE_DIR}
    ${GLM_INCLUDE_DIR}
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

if(WIN32)
    target_include_directories(LeonsRenderer PRIVATE ${GLAD_INCLUDE_DIR})
endif()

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

    add_custom_command(TARGET LeonsRenderer POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_SOURCE_DIR}/library/glfw-3.5.1.bin.WIN64/lib-vc2022/glfw3.dll"
            "$<TARGET_FILE_DIR:LeonsRenderer>"
    )

endif()