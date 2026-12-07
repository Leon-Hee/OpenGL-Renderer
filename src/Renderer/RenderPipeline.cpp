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

    m_ShadowGpuTime = 0.0;
    m_MainGpuTime = 0.0;
    m_TransparentGpuTime = 0.0;
    m_SSAOGpuTime = 0.0;
    m_PostProcessGpuTime = 0.0;

    bool shadowActive = m_EnableShadow && context.light.GetType() != LightType::Point;

    DrawContext drawContext = context;
    drawContext.shadowEnabled = shadowActive;

   m_Renderer.BeginFrame();

    for (size_t i = 0; i < m_Batches.size(); ++i)
    {
        RenderBatch& batch = *m_Batches[i];

        if (batch.GetType() == RenderBatchType::Shadow)
        {
            if (!shadowActive) continue;

            for (RenderPass* pass : batch.GetPasses())
            {
                if (auto* shadowPass = dynamic_cast<ShadowPass*>(pass))
                {
                    m_ShadowTimer.Begin();

                    shadowPass->Render(queue, lightSpaceMatrix);

                    m_ShadowTimer.End();

                    m_ShadowGpuTime = m_ShadowTimer.GetElapsedMilliseconds();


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
                if (auto* mainPass = dynamic_cast<MainPass*>(pass))
                {
                    m_MainTimer.Begin();
                    mainPass->Render(queue, camera, drawContext);

                    m_MainTimer.End();
                    m_MainGpuTime = m_MainTimer.GetElapsedMilliseconds();

                    
                }
                else if (auto* transparentPass = dynamic_cast<TransparentPass*>(pass))
                {
                    if (!m_EnableTransparent) continue;

                    m_TransparentTimer.Begin();
                    transparentPass->Render(queue, camera, drawContext);

                    m_TransparentTimer.End();
                    m_TransparentGpuTime = m_TransparentTimer.GetElapsedMilliseconds();

                    
                }
            }
            framebuffer.Unbind();
        }
        else if (batch.GetType() == RenderBatchType::PostProcess)
        {
            
            const auto& passes = batch.GetPasses();

            unsigned int inputTexture = framebuffer.GetColorAttachment();
            unsigned int inputFramebuffer = framebuffer.GetFramebuffer();
            bool wroteToScreen = false;


            size_t postProcessIndex = 0;
            size_t postProcessCount = 0;

            for (RenderPass* pass : passes)
            {
                if (m_EnablePostProcess && dynamic_cast<PostProcessPass*>(pass))
                {
                    ++postProcessCount;
                }
            }

            for (RenderPass* pass : passes)
            {
                if (auto* ssaoPass = dynamic_cast<SSAOPass*>(pass))
                {

                    if(!m_EnableSSAO) continue;
                    
                    m_Renderer.SetBlend(false);
                    m_SSAOTimer.Begin();

                    ssaoPass->Render(
                        framebuffer.GetColorAttachment(),
                        framebuffer.GetDepthAttachment(),
                        framebuffer.GetNormalAttachment(),
                        camera.GetProjectionMatrix(),
                        framebuffer.GetWidth(),
                        framebuffer.GetHeight()
                    );

                    m_SSAOTimer.End();

                    m_SSAOGpuTime = m_SSAOTimer.GetElapsedMilliseconds();

                    

                    inputTexture = ssaoPass->GetOutputTexture();
                    inputFramebuffer = ssaoPass->GetOutputFramebuffer();
                }
                else if (auto* postPass = dynamic_cast<PostProcessPass*>(pass))
                {
                    if(!m_EnablePostProcess) continue;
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
                    m_PostProcessTimer.Begin();
                    postPass->Render(
                        inputTexture,
                        targetFramebuffer,
                        framebuffer.GetWidth(),
                        framebuffer.GetHeight()
                    );
                    m_PostProcessTimer.End();
                    m_PostProcessGpuTime = m_PostProcessTimer.GetElapsedMilliseconds();
                    
                    if(targetFramebuffer == 0){
                        wroteToScreen = true;
                    }

                    if (targetFramebuffer == m_PostProcessFramebufferA.GetFramebuffer())
                    {
                        inputTexture = m_PostProcessFramebufferA.GetColorAttachment();
                        inputFramebuffer = m_PostProcessFramebufferA.GetFramebuffer();
                    }
                    else if (targetFramebuffer == m_PostProcessFramebufferB.GetFramebuffer())
                    {
                        inputTexture = m_PostProcessFramebufferB.GetColorAttachment();
                        inputFramebuffer = m_PostProcessFramebufferB.GetFramebuffer();
                    }

                    ++postProcessIndex;
                }
            }
            if (!wroteToScreen)
            {
                glBindFramebuffer(GL_READ_FRAMEBUFFER, inputFramebuffer);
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

    m_TotalGpuTime = m_ShadowGpuTime + m_MainGpuTime + m_TransparentGpuTime + m_SSAOGpuTime + m_PostProcessGpuTime;
    
    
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
    return m_ShadowGpuTime;
}

double RenderPipeline::GetMainGpuTime() const
{
    return m_MainGpuTime;
}

double RenderPipeline::GetTransparentGpuTime() const
{
    return m_TransparentGpuTime;
}

double RenderPipeline::GetSSAOGpuTime() const
{
    return m_SSAOGpuTime;
}

double RenderPipeline::GetPostProcessGpuTime() const
{
    return m_PostProcessGpuTime;
}

double RenderPipeline::GetTotalGpuTime() const
{
    return m_TotalGpuTime;
}

void RenderPipeline::SetShadowEnabled(bool enabled)
{
    m_EnableShadow = enabled;
}

void RenderPipeline::SetSSAOEnabled(bool enabled)
{
    m_EnableSSAO = enabled;
}

void RenderPipeline::SetTransparentEnabled(bool enabled)
{
    m_EnableTransparent = enabled;
}

void RenderPipeline::SetPostProcessEnabled(bool enabled)
{
    m_EnablePostProcess = enabled;
}

bool RenderPipeline::IsShadowEnabled() const
{
    return m_EnableShadow;
}

bool RenderPipeline::IsSSAOEnabled() const
{
    return m_EnableSSAO;
}

bool RenderPipeline::IsTransparentEnabled() const
{
    return m_EnableTransparent;
}

bool RenderPipeline::IsPostProcessEnabled() const
{
    return m_EnablePostProcess;
}