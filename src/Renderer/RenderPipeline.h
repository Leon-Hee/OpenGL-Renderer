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
#include "RenderBatch.h"
#include <vector>
#include <memory>
#include "RenderBatchType.h"
#include "Passes/TransparentPass.h"
#include "Passes/SSAOPass.h"



class RenderPipeline
{
private:
    std::vector<std::unique_ptr<RenderBatch>> m_Batches;
    Renderer& m_Renderer;
    Framebuffer m_Framebuffer;
    Framebuffer m_PostProcessFramebufferA;
    Framebuffer m_PostProcessFramebufferB;
public:
    RenderPipeline(
        Renderer& renderer,
        int framebufferWidth,
        int framebufferHeight
    );
    ~RenderPipeline();

    void Render(
        RenderQueue& queue, 
    Camera& camera, 
    const glm::mat4& lightSpaceMatrix, 
    const DrawContext& context, 
    Framebuffer& framebuffer
    );

    void Resize(
        int width,
        int height
    );

    RenderBatch& AddBatch(const std::string& name, RenderBatchType type);
    RenderBatch& GetBatch(size_t index);
    size_t GetBatchCount() const;
};


