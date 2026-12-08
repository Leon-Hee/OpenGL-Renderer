#include "RenderPipeline.h"
RenderPipeline::RenderPipeline(
    Renderer& renderer,
    int framebufferWidth,
    int framebufferHeight
)
    :
    m_Renderer(renderer),
    m_Framebuffer(framebufferWidth, framebufferHeight),
    m_PostProcessFramebufferA(framebufferWidth, framebufferHeight, false),
    m_PostProcessFramebufferB(framebufferWidth, framebufferHeight, false)
{

}

RenderPipeline::~RenderPipeline()
{
}


void RenderPipeline::Render(
    RenderQueue& queue,
    Camera& camera,
    const glm::mat4& lightSpaceMatrix,
    const DrawContext& context
)
{
    Framebuffer& framebuffer = m_Framebuffer;

    

    bool shadowSupport = context.light.GetType() != LightType::Point;

    DrawContext drawContext = context;
    drawContext.shadowEnabled = shadowSupport && IsShadowEnabled();

    FrameContext frameContext;
    frameContext.drawContext = &drawContext;
    frameContext.camera = &camera;
    frameContext.queue = &queue;
    frameContext.lightSpaceMatrix = &lightSpaceMatrix;
    frameContext.SceneFramebuffer = &framebuffer;

    m_Renderer.BeginFrame();

    for (size_t i = 0; i < m_Batches.size(); ++i)
    {
        RenderBatch& batch = *m_Batches[i];

        if (batch.GetType() == RenderBatchType::Shadow)
        {

            for (RenderPass* pass : batch.GetPasses())
            {
                if(shadowSupport) {
                    pass->Run(frameContext);
                }else {
                    pass->ResetTime();
                }

            }
        
        }
        else if (batch.GetType() == RenderBatchType::Scene)
        {
            framebuffer.Bind();

            m_Renderer.SetViewPort(
                0,
                0,
                framebuffer.GetWidth(),
                framebuffer.GetHeight()
            );

            m_Renderer.BeginFrame();
            m_Renderer.Clear();
            for (RenderPass* pass : batch.GetPasses())
            {
                
                pass->Run(frameContext); 
                
            }  
            framebuffer.Unbind();
        }
        else if (batch.GetType() == RenderBatchType::PostProcess)
        {
            
            const auto& passes = batch.GetPasses();

            frameContext.currentTexture = framebuffer.GetColorAttachment();
            frameContext.currentFramebuffer = framebuffer.GetFramebuffer();
            bool wroteToScreen = false;


            size_t postProcessIndex = 0;
            size_t postProcessCount = 0;

            for (RenderPass* pass : passes)
            {
                if (pass->IsEnabled() && dynamic_cast<PostProcessPass*>(pass))
                {
                    ++postProcessCount;
                }
            }

            for (RenderPass* pass : passes)
            {
                m_Renderer.SetBlend(false);
                if (dynamic_cast<PostProcessPass*>(pass) && pass->IsEnabled())
                {
                    
                    unsigned int targetFramebuffer;

                    m_Renderer.SetBlend(false);

                    if (postProcessIndex == postProcessCount - 1)
                    {
                        targetFramebuffer = 0;
                    }
                    else if (postProcessIndex % 2 == 0)
                    {
                        targetFramebuffer = m_PostProcessFramebufferA.GetFramebuffer();
                    }
                    else
                    {
                        targetFramebuffer = m_PostProcessFramebufferB.GetFramebuffer();
                    }

                    frameContext.targetFramebuffer = targetFramebuffer;
                    
                    pass->Run(frameContext);
                    
                    if(targetFramebuffer == 0){
                        wroteToScreen = true;
                    }

                    if (targetFramebuffer == m_PostProcessFramebufferA.GetFramebuffer())
                    {
                        frameContext.currentTexture = m_PostProcessFramebufferA.GetColorAttachment();
                        frameContext.currentFramebuffer = m_PostProcessFramebufferA.GetFramebuffer();
                    }
                    else if (targetFramebuffer == m_PostProcessFramebufferB.GetFramebuffer())
                    {
                        frameContext.currentTexture = m_PostProcessFramebufferB.GetColorAttachment();
                        frameContext.currentFramebuffer = m_PostProcessFramebufferB.GetFramebuffer();
                    }

                    ++postProcessIndex;
                }
                else
                {
                    pass->Run(frameContext);
                }
            }
            if (!wroteToScreen)
            {
                glBindFramebuffer(GL_READ_FRAMEBUFFER, frameContext.currentFramebuffer);
                glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
                glBlitFramebuffer(
                    0, 0, framebuffer.GetWidth(), framebuffer.GetHeight(),
                    0, 0, framebuffer.GetWidth(), framebuffer.GetHeight(),
                    GL_COLOR_BUFFER_BIT, GL_NEAREST
                );
                glBindFramebuffer(GL_FRAMEBUFFER, 0);
            }
        }
    }

    m_TotalGpuTime = GetShadowGpuTime() + GetMainGpuTime() + GetTransparentGpuTime() + GetSSAOGpuTime() + GetPostProcessGpuTime();
    
    
}

void RenderPipeline::Resize(int width, int height)
{
    m_Framebuffer.Resize(width, height);
    m_PostProcessFramebufferA.Resize(width, height);
    m_PostProcessFramebufferB.Resize(width, height);
    for (auto& batch : m_Batches)
        for (RenderPass* pass : batch->GetPasses())
            if (auto* ssao = dynamic_cast<SSAOPass*>(pass))
                ssao->Resize(width, height);
}

RenderBatch& RenderPipeline::AddBatch(const std::string& name, RenderBatchType type)
{
    m_Batches.push_back(std::make_unique<RenderBatch>(name, type));
    return *m_Batches.back();
}

RenderBatch& RenderPipeline::GetBatch(size_t index)
{
    return *m_Batches.at(index);
}

size_t RenderPipeline::GetBatchCount() const
{
    return m_Batches.size();
}

double RenderPipeline::GetShadowGpuTime() const
{
    auto* p = FindPass<ShadowPass>();
    return p ? p->GetTime() : 0.0;
}

double RenderPipeline::GetMainGpuTime() const
{
    auto* p = FindPass<MainPass>();
    return p ? p->GetTime() : 0.0;
}

double RenderPipeline::GetTransparentGpuTime() const
{
    auto* p = FindPass<TransparentPass>();
    return p ? p->GetTime() : 0.0;
}

double RenderPipeline::GetSSAOGpuTime() const
{
    auto* p = FindPass<SSAOPass>();
    return p ? p->GetTime() : 0.0;
}

double RenderPipeline::GetPostProcessGpuTime() const
{
    auto* p = FindPass<PostProcessPass>();
    return p ? p->GetTime() : 0.0;
}

double RenderPipeline::GetTotalGpuTime() const
{
    return m_TotalGpuTime;
}

void RenderPipeline::SetShadowEnabled(bool enabled)
{
    SetPassEnabled<ShadowPass>(enabled);
}

void RenderPipeline::SetSSAOEnabled(bool enabled)
{
    SetPassEnabled<SSAOPass>(enabled);
}

void RenderPipeline::SetTransparentEnabled(bool enabled)
{
    SetPassEnabled<TransparentPass>(enabled);
}

void RenderPipeline::SetPostProcessEnabled(bool enabled)
{
    SetPassEnabled<PostProcessPass>(enabled);
}

bool RenderPipeline::IsShadowEnabled() const
{
    return IsEnabled<ShadowPass>();
}

bool RenderPipeline::IsSSAOEnabled() const
{
    return IsEnabled<SSAOPass>();
}

bool RenderPipeline::IsTransparentEnabled() const
{
    return IsEnabled<TransparentPass>();
}

bool RenderPipeline::IsPostProcessEnabled() const
{
    return IsEnabled<PostProcessPass>();
}