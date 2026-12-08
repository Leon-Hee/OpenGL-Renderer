#include "ShadowPass.h"

ShadowPass::ShadowPass(
    ShadowMap& shadowMap, 
    Shader& shadowDepthShader, 
    Renderer& renderer
)
    :
    m_ShadowMap(shadowMap),
    m_ShadowDepthShader(shadowDepthShader),
    m_Renderer(renderer)
{
    
}

ShadowPass::~ShadowPass()
{
}

void ShadowPass::Render(const RenderQueue& queue, const glm::mat4& lightSpaceMatrix)
{
    m_Renderer.SetDepthTest(true);
    m_Renderer.SetDepthWrite(true);
    m_Renderer.SetDepthTestFunc(GL_LESS);
    m_ShadowMap.Bind();
    m_Renderer.SetViewPort(0, 0, m_ShadowMap.GetWidth(), m_ShadowMap.GetHeight());
    m_Renderer.ClearDepth();
    m_ShadowDepthShader.Bind();
    m_ShadowDepthShader.SetMat4("u_LightSpaceMatrix", lightSpaceMatrix);
    for(const RenderItem& item : queue.GetOpaqueItems()) {
        m_ShadowDepthShader.SetMat4("u_Model", item.m_Transform->GetMatrix());
        item.m_Mesh->Draw();
    }
    m_ShadowMap.Unbind();
}

void ShadowPass::Execute(FrameContext& frameContext) 
{
    Render(*frameContext.queue, *frameContext.lightSpaceMatrix);
}