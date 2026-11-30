#include "PostProcessPass.h"

PostProcessPass::PostProcessPass(Framebuffer& framebuffer, ScreenQuad& screenquad, Shader& shader, Renderer& renderer)
    : 
    m_Framebuffer(framebuffer),
    m_ScreenQuad(screenquad),
    m_Shader(shader),
    m_Renderer(renderer)
{
}

PostProcessPass::~PostProcessPass()
{
}

void PostProcessPass::Render(unsigned int targetFramebuffer, int width, int height)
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
        m_Framebuffer.GetColorAttachment()
    );

    m_ScreenQuad.Draw();

    
}