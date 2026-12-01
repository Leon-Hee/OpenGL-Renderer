#include "RenderPipeline.h"
RenderPipeline::RenderPipeline(
    Renderer& renderer,
    int framebufferWidth,
    int framebufferHeight
)
    :
    m_Renderer(renderer),
    m_Framebuffer(framebufferWidth, framebufferHeight),
    m_PostProcessFramebufferA(framebufferWidth, framebufferHeight),
    m_PostProcessFramebufferB(framebufferWidth, framebufferHeight)
{

}

RenderPipeline::~RenderPipeline()
{
}


void RenderPipeline::Render(
    RenderQueue& queue,
    Camera& camera,
    const glm::mat4& lightSpaceMatrix,
    const DrawContext& context,
    Framebuffer& framebuffer
)
{
    for (size_t i = 0; i < m_Batches.size(); ++i)
    {
        RenderBatch& batch = *m_Batches[i];

        if (batch.GetType() == RenderBatchType::Shadow)
        {
            for (RenderPass* pass : batch.GetPasses())
            {
                if (auto* shadowPass = dynamic_cast<ShadowPass*>(pass))
                {
                    m_ShadowTimer.Begin();
                    shadowPass->Render(queue, lightSpaceMatrix);

                    m_ShadowTimer.End();

                    double ms = m_ShadowTimer.GetElapsedMilliseconds();

                    std::cout << "Shadow GPU Time: " << ms << " ms" <<  std::endl;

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
                    mainPass->Render(queue, camera, context);

                    m_MainTimer.End();
                    double ms = m_MainTimer.GetElapsedMilliseconds();

                    std::cout << "Main GPU Time: " << ms << " ms" << std::endl;
                }
                else if (auto* transparentPass = dynamic_cast<TransparentPass*>(pass))
                {
                    m_TransparentTimer.Begin();
                    transparentPass->Render(queue, camera, context);

                    m_TransparentTimer.End();
                    double ms = m_TransparentTimer.GetElapsedMilliseconds();

                    std::cout << "Transparent GPU Time: " << ms << " ms" << std::endl;
                }
            }
            framebuffer.Unbind();
        }
        else if (batch.GetType() == RenderBatchType::PostProcess)
        {
            const auto& passes = batch.GetPasses();

            unsigned int inputTexture = framebuffer.GetColorAttachment();


            size_t postProcessIndex = 0;
            size_t postProcessCount = 0;

            for (RenderPass* pass : passes)
            {
                if (dynamic_cast<PostProcessPass*>(pass))
                {
                    ++postProcessCount;
                }
            }

            for (RenderPass* pass : passes)
            {
                if (auto* ssaoPass = dynamic_cast<SSAOPass*>(pass))
                {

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

                    double ms = m_SSAOTimer.GetElapsedMilliseconds();

                    std::cout << "SSAO GPU Time: " << ms << " ms\n";

                    inputTexture = ssaoPass->GetOutputTexture();
                }
                else if (auto* postPass = dynamic_cast<PostProcessPass*>(pass))
                {
                    
                    unsigned int targetFramebuffer;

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
                    double ms = m_PostProcessTimer.GetElapsedMilliseconds();
                    std::cout << "PostProcess GPU Time: " << ms << " ms" << std::endl;

                    if (targetFramebuffer == m_PostProcessFramebufferA.GetFramebuffer())
                    {
                        inputTexture = m_PostProcessFramebufferA.GetColorAttachment();
                    }
                    else if (targetFramebuffer == m_PostProcessFramebufferB.GetFramebuffer())
                    {
                        inputTexture = m_PostProcessFramebufferB.GetColorAttachment();
                    }

                    ++postProcessIndex;
                }
            }
        }
    }
}

void RenderPipeline::Resize(int width, int height)
{
    m_Framebuffer.Resize(width, height);
    m_PostProcessFramebufferA.Resize(width, height);
    m_PostProcessFramebufferB.Resize(width, height);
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