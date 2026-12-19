#include "DepthPrepass.h"

DepthPrepass::DepthPrepass(
    Renderer& renderer, 
    Shader& depthPreShader)
    : 
    m_Renderer(renderer),
    m_DepthPreShader(depthPreShader)
{
}

DepthPrepass::~DepthPrepass()
{
}

void DepthPrepass::Draw(RenderQueue& queue, const glm::mat4& view, const glm::mat4& projection)
{
    m_Renderer.SetDepthTest(true);
    m_Renderer.SetDepthWrite(true);
    m_Renderer.SetDepthTestFunc(GL_LESS);
    m_Renderer.SetBlend(false);
    glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE);

    m_DepthPreShader.Bind();

    m_DepthPreShader.SetMat4("u_View", view);
    m_DepthPreShader.SetMat4("u_Projection", projection);

    for(auto& item : queue.GetOpaqueItems()) {
        m_DepthPreShader.SetMat4("u_Model", item.m_Transform->GetMatrix());
        item.m_Mesh->Draw();
    }

    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    
}

void DepthPrepass::Execute(FrameContext& frameContext)
{
    Draw(*frameContext.queue, frameContext.drawContext->view, frameContext.drawContext->projection);
}