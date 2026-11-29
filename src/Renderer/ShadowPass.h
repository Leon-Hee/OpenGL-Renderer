#pragma once
#include "ShadowMap.h"
#include "Resources/Shader.h"
#include "RenderQueue.h"
#include "../Renderer/Passes/RenderPass.h"


class ShadowPass : public RenderPass
{
private:
    ShadowMap& m_ShadowMap;
    Shader& m_ShadowDepthShader;
public:
    ShadowPass(ShadowMap& shadowMap, Shader& shadowDepthShader);
    ~ShadowPass();

    void Render(const RenderQueue& queue, const glm::mat4& lightSpaceMatrix);
};


