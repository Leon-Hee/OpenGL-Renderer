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


class RenderPipeline
{
private:
    ShadowPass& m_ShadowPass;
    MainPass& m_MainPass;
    PostProcessPass& m_PostProcessPass;
    Renderer& m_Renderer;
public:
    RenderPipeline(ShadowPass& shadowPass, MainPass& mainPass, PostProcessPass& postProcessPass, Renderer& renderer);
    ~RenderPipeline();

    void Render(RenderQueue& queue, Camera& camera, const glm::mat4& lightSpaceMatrix, const DrawContext& context, Framebuffer& framebuffer);
};


