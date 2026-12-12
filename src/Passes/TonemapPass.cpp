#include "TonemapPass.h"
#include <iostream>

TonemapPass::TonemapPass(ScreenQuad& screenquad, Shader& shader, Renderer& renderer)
    : m_ScreenQuad(screenquad), m_Shader(shader), m_Renderer(renderer)
{
}

void TonemapPass::Execute(FrameContext& frame)
{
    glBindFramebuffer(GL_FRAMEBUFFER, frame.targetFramebuffer);
    m_Renderer.SetViewPort(
        0, 0,
        frame.SceneFramebuffer->GetWidth(),
        frame.SceneFramebuffer->GetHeight()
    );
    m_Renderer.SetDepthTest(false);
    m_Renderer.SetDepthWrite(false);

    m_Shader.Bind();
    m_Shader.SetInt("screenTexture", 0);


    m_Shader.SetFloat("u_Exposure", m_Exposure);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, frame.currentTexture);


    m_ScreenQuad.Draw();

    glBindTexture(GL_TEXTURE_2D, 0);
}