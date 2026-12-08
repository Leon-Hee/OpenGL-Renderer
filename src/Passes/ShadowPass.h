#pragma once
#include "../Graphics/ShadowMap.h"
#include "../Resources/Shader.h"
#include "../Renderer/RenderQueue.h"
#include "RenderPass.h"
#include "../Renderer/Renderer.h"




class ShadowPass : public RenderPass
{
private:
    ShadowMap& m_ShadowMap;
    Shader& m_ShadowDepthShader;
    Renderer& m_Renderer;
    
public:
    ShadowPass(ShadowMap& shadowMap, Shader& shadowDepthShader, Renderer& renderer);
    ~ShadowPass();

    void Render(const RenderQueue& queue, const glm::mat4& lightSpaceMatrix);
    void Execute(FrameContext& frameContext) override;
};


