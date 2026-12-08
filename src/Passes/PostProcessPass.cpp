#include "PostProcessPass.h"

PostProcessPass::PostProcessPass(ScreenQuad& screenquad, Shader& shader, Renderer& renderer)
    : 
    m_ScreenQuad(screenquad),
    m_Shader(shader),
    m_Renderer(renderer)
{
}

PostProcessPass::~PostProcessPass()
{
}

void PostProcessPass::Render(
    unsigned int inputTexture, 
    unsigned int targetFramebuffer, 
    int width, 
    int height)
{
    glBindFramebuffer(GL_FRAMEBUFFER, targetFramebuffer);
    m_Renderer.SetViewPort(0, 0, width, height);
    m_Renderer.SetDepthTest(false);
    m_Renderer.SetDepthWrite(false);

    m_Shader.Bind();

    m_Shader.SetInt("screenTexture", 0);

    glActiveTexture(GL_TEXTURE0);

    glBindTexture(
        GL_TEXTURE_2D,
        inputTexture
    );

    m_ScreenQuad.Draw();

    glBindTexture(GL_TEXTURE_2D, 0);
}

void PostProcessPass::Execute(FrameContext& frameContext)
{
    Framebuffer& scene = *frameContext.SceneFramebuffer;
    Render(frameContext.currentTexture, frameContext.targetFramebuffer, scene.GetWidth(), scene.GetHeight());
}