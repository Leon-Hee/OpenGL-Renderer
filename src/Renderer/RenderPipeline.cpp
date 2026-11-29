#include "RenderPipeline.h"
RenderPipeline::RenderPipeline(
    ShadowPass& shadowPass, 
    MainPass& mainPass, 
    PostProcessPass& postProcessPass,
    Renderer& renderer
)   :
    m_ShadowPass(shadowPass),
    m_MainPass(mainPass),
    m_PostProcessPass(postProcessPass),
    m_Renderer(renderer)
{
}

RenderPipeline::~RenderPipeline()
{
}

void RenderPipeline::Render(RenderQueue& queue, Camera& camera, const glm::mat4& lightSpaceMatrix, const DrawContext& context, Framebuffer& framebuffer)
{
    m_ShadowPass.Render(queue, lightSpaceMatrix);
    framebuffer.Bind();

    m_Renderer.SetViewPort(
        0,
        0,
        framebuffer.GetWidth(),
        framebuffer.GetHeight()
    );

    m_Renderer.BeginFrame();

    m_Renderer.Clear();

    m_Renderer.SetWireFrame(false);

    m_MainPass.Render(queue, camera, context);

    framebuffer.Unbind();

    m_PostProcessPass.Render(0);
}