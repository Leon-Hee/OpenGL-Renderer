#pragma once
#include "../Core/GLInclude.h"
#include "../Passes/ShadowPass.h"
#include "../Passes/MainPass.h"
#include "../Passes/PostProcessPass.h"
#include "../Passes/DepthPrepass.h"
#include "RenderQueue.h"
#include "../Core/Camera.h"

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
    double m_TotalGpuTime = 0.0;
    template<typename T>
    T* FindPass() const {
        for(const auto& batches : m_Batches) {
            for(RenderPass* pass : batches->GetPasses()) {
                if(T* p = dynamic_cast<T*>(pass)) {
                    return p;
                }
            }
        }
        return nullptr;
    }

    template<typename T>
    bool IsEnabled() const
    {
        T* p = FindPass<T>();
        return p && p->IsEnabled();
    }

    template<typename T>
    void SetPassEnabled(bool enabled) 
    {
        if(T* p = FindPass<T>()) {
            p->SetPassEnabled(enabled);
        }
    }
    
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
    double GetDepthGPUTime() const;
    double GetMainGpuTime() const;
    double GetTransparentGpuTime() const;
    double GetSSAOGpuTime() const;
    double GetPostProcessGpuTime() const;
    double GetTotalGpuTime() const;

    void SetShadowEnabled(bool enabled);
    void SetSSAOEnabled(bool enabled);
    void SetTransparentEnabled(bool enabled);
    void SetPostProcessEnabled(bool enabled);
    void SetDepthPreEnabled(bool enabled);

    bool IsShadowEnabled() const;
    bool IsSSAOEnabled() const;
    bool IsTransparentEnabled() const;
    bool IsPostProcessEnabled() const;
    bool IsDepthPreEnabled() const;
};


