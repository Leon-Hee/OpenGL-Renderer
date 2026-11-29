#include "PostProcessPass.h"

PostProcessPass::PostProcessPass(Framebuffer& framebuffer, ScreenQuad& screenquad, Shader& shader)
    : 
    m_Framebuffer(framebuffer),
    m_ScreenQuad(screenquad),
    m_Shader(shader)
{
}

PostProcessPass::~PostProcessPass()
{
}

void PostProcessPass::Render(unsigned int targetFramebuffer)
{
    glBindFramebuffer(GL_FRAMEBUFFER, targetFramebuffer);
    glDisable(GL_DEPTH_TEST);

    m_Shader.Bind();

    m_Shader.SetInt("screenTexture", 0);

    glActiveTexture(GL_TEXTURE0);

    glBindTexture(

        GL_TEXTURE_2D,

        m_Framebuffer.GetColorAttachment()

    );

    m_ScreenQuad.Draw();

    glEnable(GL_DEPTH_TEST);
}