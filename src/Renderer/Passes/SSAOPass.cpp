#include "SSAOPass.h"

SSAOPass::SSAOPass(
    ScreenQuad& screenquad,
    Shader& shader,
    Renderer& renderer,
    int width,
    int height
)
    :
    m_ScreenQuad(screenquad),
    m_Shader(shader),
    m_Renderer(renderer),
    m_Framebuffer(width, height)
{
}

SSAOPass::~SSAOPass()
{
}


void SSAOPass::Render(
    unsigned int colorTexture,
    unsigned int depthTexture,
    unsigned int normalTexture,
    const glm::mat4& projection,
    int width,
    int height
)
{
    glBindFramebuffer(GL_FRAMEBUFFER, m_Framebuffer.GetFramebuffer());

    m_Renderer.SetViewPort(
        0,
        0,
        width,
        height
    );

    m_Renderer.SetDepthTest(false);
    m_Renderer.SetDepthWrite(false);

    m_Shader.Bind();

    m_Shader.SetInt("colorTexture", 0);
    m_Shader.SetInt("depthTexture", 1);
    m_Shader.SetInt("normalTexture", 2);

    m_Shader.SetMat4("projection", projection);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(
        GL_TEXTURE_2D,
        colorTexture
    );

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(
        GL_TEXTURE_2D,
        depthTexture
    );

    glActiveTexture(GL_TEXTURE2);
    glBindTexture(
        GL_TEXTURE_2D,
        normalTexture
    );

    m_ScreenQuad.Draw();
}

unsigned int SSAOPass::GetOutputTexture()
{
    return m_Framebuffer.GetColorAttachment();
}