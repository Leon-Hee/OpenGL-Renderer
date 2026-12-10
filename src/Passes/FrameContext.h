#pragma once
#include "../Core/GLInclude.h"
#include "../Renderer/RenderQueue.h"
#include "../Core/Camera.h"
#include "../Renderer/DrawContext.h"
#include "../Graphics/Framebuffer.h"
#include "../Resources/Shader.h"
#include "../Resources/CubeMesh.h"
#include "../Graphics/EnvironmentMap.h"

struct FrameContext
{
    RenderQueue* queue = nullptr;
    Camera* camera = nullptr;
    const glm::mat4* lightSpaceMatrix = nullptr;
    const DrawContext* drawContext = nullptr;

    Framebuffer* SceneFramebuffer = nullptr; // 主场景framebuffer
    unsigned int currentTexture = 0; // 当前纹理
    unsigned int currentFramebuffer = 0; // 最新画面所在frambuffer
    unsigned int targetFramebuffer = 0; // 本次后处理要写入的buffer

    Shader* skyShader;
    CubeMesh* cube;
    EnvironmentMap* envMap;
};
