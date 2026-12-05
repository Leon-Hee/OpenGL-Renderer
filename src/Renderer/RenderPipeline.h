#pragma once
#include <OpenGL/gl3.h>
#include "../Passes/ShadowPass.h"
#include "../Passes/MainPass.h"
#include "../Passes/PostProcessPass.h"
#include "RenderQueue.h"
#include "../Core/Camera.h"
#include <glm/glm.hpp>
#include "DrawContext.h"
#include "../Graphics/Framebuffer.h"
#include "Renderer.h"
#include "RenderBatch.h"
#include <vector>
#include <memory>
#include "RenderBatchType.h"
#include "../Passes/TransparentPass.h"
#include "../Passes/SSAOPass.h"
#include "../Debug/GPUTimer.h"





class RenderPipeline
{
private:
    std::vector<std::unique_ptr<RenderBatch>> m_Batches;
    Renderer& m_Renderer;
    Framebuffer m_Framebuffer;
    Framebuffer m_PostProcessFramebufferA;
    Framebuffer m_PostProcessFramebufferB;
    GPUTimer m_SSAOTimer;
    GPUTimer m_ShadowTimer;
    GPUTimer m_MainTimer;
    GPUTimer m_TransparentTimer;
    GPUTimer m_PostProcessTimer;
    double m_ShadowGpuTime = 0.0;
    double m_MainGpuTime = 0.0;
    double m_TransparentGpuTime = 0.0;
    double m_SSAOGpuTime = 0.0;
    double m_PostProcessGpuTime = 0.0;
    double m_TotalGpuTime = 0.0;
    bool m_EnableShadow = true;
    bool m_EnableSSAO = true;
    bool m_EnableTransparent = true;
    bool m_EnablePostProcess = true;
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
        const DrawContext& context
    );

    void Resize(
        int width,
        int height
    );

    RenderBatch& AddBatch(const std::string& name, RenderBatchType type);
    RenderBatch& GetBatch(size_t index);
    size_t GetBatchCount() const;

    double GetShadowGpuTime() const;
    double GetMainGpuTime() const;
    double GetTransparentGpuTime() const;
    double GetSSAOGpuTime() const;
    double GetPostProcessGpuTime() const;
    double GetTotalGpuTime() const;

    void SetShadowEnabled(bool enabled);
    void SetSSAOEnabled(bool enabled);
    void SetTransparentEnabled(bool enabled);
    void SetPostProcessEnabled(bool enabled);

    bool IsShadowEnabled() const;
    bool IsSSAOEnabled() const;
    bool IsTransparentEnabled() const;
    bool IsPostProcessEnabled() const;
};


