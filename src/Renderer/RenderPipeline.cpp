#include "RenderPipeline.h"
RenderPipeline::RenderPipeline(
    ShadowPass& shadowPass,
    MainPass& mainPass,
    Renderer& renderer,
    ScreenQuad& screenQuad,
    Shader& screenShader,
    int framebufferWidth,
    int framebufferHeight
)
    :
    m_ShadowPass(shadowPass),
    m_MainPass(mainPass),
    m_Renderer(renderer),
    m_Framebuffer(framebufferWidth, framebufferHeight),
    m_PostProcessPass(
        m_Framebuffer,
        screenQuad,
        screenShader,
        renderer
    )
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
    int viewportWidth, 
    int viewportHeight)
{
    

    m_ShadowPass.Render(queue, lightSpaceMatrix);
    m_Framebuffer.Bind();

    m_Renderer.SetViewPort(
        0,
        0,
        m_Framebuffer.GetWidth(),
        m_Framebuffer.GetHeight()
    );

    m_Renderer.BeginFrame();
    m_Renderer.Clear();


    m_MainPass.Render(queue, camera, context);

    m_Framebuffer.Unbind();

    m_PostProcessPass.Render(0, viewportWidth, viewportHeight);
}

void RenderPipeline::Resize(int width, int height)
{
    m_Framebuffer.Resize(width, height);
}