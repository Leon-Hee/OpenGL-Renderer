#pragma once
#include <OpenGL/gl3.h>
#include "ShadowPass.h"
#include "MainPass.h"
#include "Passes/PostProcessPass.h"
#include "RenderQueue.h"
#include "Camera.h"
#include <glm/glm.hpp>
#include "DrawContext.h"
#include "Framebuffer.h"
#include "Renderer.h"
#include "Framebuffer.h"


class RenderPipeline
{
private:
    ShadowPass& m_ShadowPass;
    MainPass& m_MainPass;
    Renderer& m_Renderer;
    Framebuffer m_Framebuffer;
    PostProcessPass m_PostProcessPass;
public:
    RenderPipeline(
        ShadowPass& shadowPass,
        MainPass& mainPass,
        Renderer& renderer,
        ScreenQuad& screenQuad,
        Shader& screenShader,
        int framebufferWidth,
        int framebufferHeight
    );
    ~RenderPipeline();

    void Render(
        RenderQueue& queue, 
        Camera& camera, 
        const glm::mat4& lightSpaceMatrix, 
        const DrawContext& context,  
        int viewportWidth, 
        int viewportHeight
    );

    void Resize(
        int width,
        int height
    );
};


